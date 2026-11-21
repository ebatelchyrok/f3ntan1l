/**
 * fenv-schema - manual-map injector (implementation)
 *
 * This is the dezlock-dump manual map ported to fenv-schema: PE parsing,
 * `VirtualAllocEx` mapping, a position-independent mapping stub, SEH
 * registration through `RtlAddFunctionTable` and an optional release stub.
 *
 * Safety model:
 *   - the worker DLL is treated as untrusted input; `ParseImage` validates
 * every header/section/directory offset against the file buffer;
 *   - the shellcode re-checks every engine pointer against `SizeOfImage` before
 *     dereferencing it, so a corrupted relocation/import directory cannot walk
 *     outside the mapped image;
 *   - the shellcode lives in its own `fenvshl` code section, so exactly the
 *     mapped bytes are copied (no "copy 0xF00 bytes starting at a function"
 *     over-read);
 *   - `SystemModuleBasesMatch` verifies the cross-process function-pointer
 *     precondition instead of assuming it.
 *
 * No C++ exceptions, no RTTI and no CRT calls inside the shellcode.
 */
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

// TlHelp32.h depends on the Windows types above. The blank line keeps it in a
// separate include block so include sorting cannot move it in front of
// Windows.h (which makes the header fail with C3646/C4430).
#include <TlHelp32.h>

#include "injector.hpp"

#include "pe_exports.hpp" // fenv::LoadFile

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <limits>
#include <string>
#include <vector>

#if !defined(_M_X64)
#error "fenv-schema injector targets x64 only (_M_X64 is not defined)"
#endif

namespace fenv::inject {
namespace {

constexpr std::uint32_t kMaxImageSize = 512u * 1024u * 1024u;
constexpr std::uint16_t kMaxSections = 96;
constexpr std::size_t kShellPageSize = 0x1000;
constexpr std::size_t kMaxRelocBlocks = 1u << 16;
constexpr std::size_t kMaxRelocEntries = 4u * 1024u * 1024u;

void LogTo(std::vector<std::string> *log, const char *format, ...) {
  if (log == nullptr)
    return;
  char buffer[512];
  va_list args;
  va_start(args, format);
  std::vsnprintf(buffer, sizeof(buffer), format, args);
  va_end(args);
  log->emplace_back(buffer);
}

std::string Utf8FromWide(const std::wstring &text) {
  if (text.empty())
    return {};
  const int needed = ::WideCharToMultiByte(CP_UTF8, 0, text.data(),
                                           static_cast<int>(text.size()),
                                           nullptr, 0, nullptr, nullptr);
  if (needed <= 0)
    return {};
  std::string out(static_cast<std::size_t>(needed), '\0');
  ::WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        out.data(), needed, nullptr, nullptr);
  return out;
}

std::wstring WideFromUtf8(const std::string &text) {
  if (text.empty())
    return {};
  const int needed = ::MultiByteToWideChar(
      CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
  if (needed <= 0)
    return {};
  std::wstring out(static_cast<std::size_t>(needed), L'\0');
  ::MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        out.data(), needed);
  return out;
}

std::string Hex(std::uint64_t value) {
  char buffer[32];
  std::snprintf(buffer, sizeof(buffer), "0x%llX",
                static_cast<unsigned long long>(value));
  return buffer;
}

std::string WindowsError(DWORD code) {
  char buffer[64];
  std::snprintf(buffer, sizeof(buffer), "error %lu",
                static_cast<unsigned long>(code));
  return buffer;
}

template <typename T>
bool ReadAt(const std::vector<std::byte> &bytes, std::uint64_t offset, T &out) {
  if (offset > bytes.size())
    return false;
  if (sizeof(T) > bytes.size() - static_cast<std::size_t>(offset))
    return false;
  std::memcpy(&out, bytes.data() + static_cast<std::size_t>(offset), sizeof(T));
  return true;
}

// Maps an RVA to a file offset, requiring [rva, rva+length) to be backed by raw
// file bytes inside one section.
bool RvaToFileOffset(const PeImage &image, std::uint32_t rva,
                     std::uint64_t length, std::uint64_t &out_offset) {
  if (length > image.bytes.size())
    return false;
  for (const PeSection &section : image.sections) {
    if (rva < section.virtual_address)
      continue;
    const std::uint64_t delta =
        static_cast<std::uint64_t>(rva) - section.virtual_address;
    if (delta >= section.raw_size)
      continue;
    if (length > static_cast<std::uint64_t>(section.raw_size) - delta)
      return false;
    const std::uint64_t offset =
        static_cast<std::uint64_t>(section.raw_offset) + delta;
    if (offset > image.bytes.size() || length > image.bytes.size() - offset) {
      return false;
    }
    out_offset = offset;
    return true;
  }
  return false;
}

// ---------------------------------------------------------------- PE parsing

bool ParseImage(std::vector<std::byte> bytes, PeImage &out,
                std::string &error) {
  out = PeImage{};
  out.bytes = std::move(bytes);

  const auto fail = [&](const char *what) {
    error = what;
    return false;
  };

  IMAGE_DOS_HEADER dos{};
  if (!ReadAt(out.bytes, 0, dos))
    return fail("file is smaller than the DOS header");
  if (dos.e_magic != IMAGE_DOS_SIGNATURE)
    return fail("missing 'MZ' signature");
  if (dos.e_lfanew < 0)
    return fail("negative e_lfanew");
  out.nt_offset = static_cast<std::uint32_t>(dos.e_lfanew);

  std::uint32_t signature = 0;
  if (!ReadAt(out.bytes, out.nt_offset, signature))
    return fail("e_lfanew points outside the file");
  if (signature != IMAGE_NT_SIGNATURE)
    return fail("missing 'PE\\0\\0' signature");

  IMAGE_FILE_HEADER file_header{};
  if (!ReadAt(out.bytes, static_cast<std::uint64_t>(out.nt_offset) + 4,
              file_header)) {
    return fail("truncated COFF file header");
  }
  out.machine = file_header.Machine;
  out.characteristics = file_header.Characteristics;
  out.timestamp = file_header.TimeDateStamp;

  out.optional_offset = out.nt_offset + 4 + sizeof(IMAGE_FILE_HEADER);
  std::uint16_t magic = 0;
  if (!ReadAt(out.bytes, out.optional_offset, magic))
    return fail("truncated optional header");
  if (magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
    return fail("image is not PE32+ (x64)");

  const std::uint64_t optional_end =
      static_cast<std::uint64_t>(out.optional_offset) +
      file_header.SizeOfOptionalHeader;
  if (optional_end > out.bytes.size())
    return fail("optional header exceeds the file");

  const auto read_optional = [&](std::size_t field_offset, auto &field) {
    return ReadAt(
        out.bytes,
        static_cast<std::uint64_t>(out.optional_offset) + field_offset, field);
  };
  if (!read_optional(offsetof(IMAGE_OPTIONAL_HEADER64, SizeOfImage),
                     out.size_of_image)) {
    return fail("cannot read SizeOfImage");
  }
  if (!read_optional(offsetof(IMAGE_OPTIONAL_HEADER64, SizeOfHeaders),
                     out.size_of_headers)) {
    return fail("cannot read SizeOfHeaders");
  }
  if (!read_optional(offsetof(IMAGE_OPTIONAL_HEADER64, AddressOfEntryPoint),
                     out.entry_point_rva)) {
    return fail("cannot read AddressOfEntryPoint");
  }
  if (!read_optional(offsetof(IMAGE_OPTIONAL_HEADER64, ImageBase),
                     out.preferred_base)) {
    return fail("cannot read ImageBase");
  }

  std::uint32_t rva_count = 0;
  if (!read_optional(offsetof(IMAGE_OPTIONAL_HEADER64, NumberOfRvaAndSizes),
                     rva_count)) {
    return fail("cannot read NumberOfRvaAndSizes");
  }

  out.data_dir_offset = out.optional_offset +
                        static_cast<std::uint32_t>(
                            offsetof(IMAGE_OPTIONAL_HEADER64, DataDirectory));
  out.data_dir_count = std::min<std::uint32_t>(rva_count, 16);
  const std::uint64_t dir_bytes =
      static_cast<std::uint64_t>(out.data_dir_count) *
      sizeof(IMAGE_DATA_DIRECTORY);
  if (static_cast<std::uint64_t>(out.data_dir_offset) + dir_bytes >
      optional_end) {
    return fail("data directory array exceeds the optional header");
  }

  const auto read_directory = [&](std::size_t index, PeDataDirectory &dir) {
    IMAGE_DATA_DIRECTORY raw{};
    if (index >= out.data_dir_count)
      return;
    if (!ReadAt(out.bytes,
                static_cast<std::uint64_t>(out.data_dir_offset) +
                    index * sizeof(IMAGE_DATA_DIRECTORY),
                raw)) {
      return;
    }
    dir.rva = raw.VirtualAddress;
    dir.size = raw.Size;
  };
  read_directory(IMAGE_DIRECTORY_ENTRY_BASERELOC, out.relocations);
  read_directory(IMAGE_DIRECTORY_ENTRY_IMPORT, out.imports);
  read_directory(IMAGE_DIRECTORY_ENTRY_EXCEPTION, out.exceptions);
  read_directory(IMAGE_DIRECTORY_ENTRY_TLS, out.tls);

  if (file_header.NumberOfSections == 0 ||
      file_header.NumberOfSections > kMaxSections) {
    return fail("unreasonable section count");
  }
  out.section_table_offset = static_cast<std::uint32_t>(optional_end);
  const std::uint64_t section_bytes =
      static_cast<std::uint64_t>(file_header.NumberOfSections) *
      sizeof(IMAGE_SECTION_HEADER);
  if (static_cast<std::uint64_t>(out.section_table_offset) + section_bytes >
      out.bytes.size()) {
    return fail("section table exceeds the file");
  }

  out.sections.reserve(file_header.NumberOfSections);
  for (std::uint16_t i = 0; i < file_header.NumberOfSections; ++i) {
    IMAGE_SECTION_HEADER raw{};
    if (!ReadAt(out.bytes,
                static_cast<std::uint64_t>(out.section_table_offset) +
                    static_cast<std::uint64_t>(i) * sizeof(raw),
                raw)) {
      return fail("truncated section table");
    }
    PeSection section;
    char name[sizeof(raw.Name) + 1] = {};
    std::memcpy(name, raw.Name, sizeof(raw.Name));
    section.name = name;
    section.virtual_address = raw.VirtualAddress;
    section.virtual_size = raw.Misc.VirtualSize;
    section.raw_offset = raw.PointerToRawData;
    section.raw_size = raw.SizeOfRawData;
    section.characteristics = raw.Characteristics;
    out.sections.push_back(std::move(section));
  }

  error.clear();
  return true;
}

bool ValidateRelocationBlocks(const PeImage &image, std::string &error) {
  if (image.relocations.rva == 0 || image.relocations.size == 0) {
    error =
        "no base relocations; the image cannot be mapped at another address";
    return false;
  }
  if (image.relocations.size < sizeof(IMAGE_BASE_RELOCATION)) {
    error = "relocation directory is smaller than one block header";
    return false;
  }
  if (image.relocations.rva >= image.size_of_image ||
      image.relocations.size > image.size_of_image - image.relocations.rva) {
    error = "relocation directory lies outside SizeOfImage";
    return false;
  }

  std::uint64_t cursor = 0;
  if (!RvaToFileOffset(image, image.relocations.rva, image.relocations.size,
                       cursor)) {
    error = "relocation directory is not backed by file bytes";
    return false;
  }
  const std::uint64_t end = cursor + image.relocations.size;
  std::size_t blocks = 0;
  std::size_t entries = 0;

  while (cursor + sizeof(IMAGE_BASE_RELOCATION) <= end) {
    IMAGE_BASE_RELOCATION block{};
    if (!ReadAt(image.bytes, cursor, block)) {
      error = "truncated relocation block header";
      return false;
    }
    if (block.SizeOfBlock == 0)
      break; // trailing padding
    if (block.SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION) ||
        (block.SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) % sizeof(WORD) !=
            0) {
      error = "relocation block has an invalid size";
      return false;
    }
    if (block.SizeOfBlock > end - cursor) {
      error = "relocation block exceeds the relocation directory";
      return false;
    }
    if (block.VirtualAddress >= image.size_of_image) {
      error = "relocation block page lies outside SizeOfImage";
      return false;
    }

    const std::uint32_t count =
        (block.SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
    for (std::uint32_t i = 0; i < count; ++i) {
      std::uint16_t entry = 0;
      if (!ReadAt(image.bytes,
                  cursor + sizeof(IMAGE_BASE_RELOCATION) +
                      static_cast<std::uint64_t>(i) * sizeof(entry),
                  entry)) {
        error = "truncated relocation entry";
        return false;
      }
      const std::uint16_t type = static_cast<std::uint16_t>(entry >> 12);
      if (type == IMAGE_REL_BASED_ABSOLUTE)
        continue;
      if (type != IMAGE_REL_BASED_DIR64) {
        error = "unsupported relocation type " + std::to_string(type) +
                " (x64 images use DIR64 only)";
        return false;
      }
      const std::uint32_t target =
          block.VirtualAddress + static_cast<std::uint32_t>(entry & 0x0FFF);
      if (target > image.size_of_image - sizeof(std::uint64_t)) {
        error = "relocation target lies outside SizeOfImage";
        return false;
      }
    }

    cursor += block.SizeOfBlock;
    ++blocks;
    entries += count;
    if (blocks > kMaxRelocBlocks || entries > kMaxRelocEntries) {
      error = "relocation table is implausibly large";
      return false;
    }
  }

  if (blocks == 0) {
    error = "relocation directory contains no usable block";
    return false;
  }
  return true;
}

// ------------------------------------------------------- shellcode contexts

struct MappingContext {
  void *base;
  HMODULE(WINAPI *load_library)(LPCSTR);
  FARPROC(WINAPI *get_proc_address)(HMODULE, LPCSTR);
  BOOLEAN(NTAPI *add_function_table)(PRUNTIME_FUNCTION, DWORD, DWORD64);
  HMODULE module;
  DWORD reason;
  void *reserved;
  std::uint32_t image_size;
  BOOL register_seh;
  BOOL seh_registered;
};

struct UnmapContext {
  void *image_base;
  void(WINAPI *sleep_ms)(DWORD);
  BOOLEAN(NTAPI *delete_function_table)(PRUNTIME_FUNCTION);
  BOOL(WINAPI *virtual_free)(LPVOID, SIZE_T, DWORD);
  PRUNTIME_FUNCTION function_table;
  DWORD delay_ms;
};

static_assert(sizeof(MappingContext) < kShellPageSize,
              "mapping context must fit one page");
static_assert(sizeof(UnmapContext) < kShellPageSize,
              "unmap context must fit one page");

// Every pointer the stub dereferences is checked against [base,
// base+image_size) before the access. `image_size` is the local name the macro
// expects.
#define FENV_SHELL_HAS_RANGE(offset_, length_)                                 \
  (static_cast<std::uintptr_t>(offset_) <= image_size &&                       \
   static_cast<std::uintptr_t>(length_) <=                                     \
       image_size - static_cast<std::uintptr_t>(offset_))

// The shellcode is copied verbatim into the target, so it may only contain
// self-contained code: no CRT calls, no globals, no relative jumps outside this
// section. `SelfTest` verifies that property on the built binary.
#pragma code_seg(push, "fenvshl")
#pragma runtime_checks("", off)
#pragma optimize("", off)
#pragma strict_gs_check(push, off)
#pragma check_stack(off)

__declspec(noinline,
           safebuffers) static DWORD WINAPI MapShell(LPVOID parameter) {
  MappingContext *context = static_cast<MappingContext *>(parameter);
  if (context == nullptr || context->base == nullptr)
    return 1;

  BYTE *base = static_cast<BYTE *>(context->base);
  const std::uintptr_t image_size = context->image_size;
  // Constant expression instead of numeric_limits::max(): the shellcode is
  // compiled with optimisations off, so a constexpr call would emit an
  // out-of-line helper outside the copied section.
  const std::uintptr_t pointer_max = ~static_cast<std::uintptr_t>(0);
  if (image_size < sizeof(IMAGE_DOS_HEADER) ||
      image_size > pointer_max - reinterpret_cast<std::uintptr_t>(base)) {
    return 2;
  }
  const std::uintptr_t image_begin = reinterpret_cast<std::uintptr_t>(base);

  const IMAGE_DOS_HEADER *dos =
      reinterpret_cast<const IMAGE_DOS_HEADER *>(base);
  if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 0)
    return 2;
  const std::uint32_t nt_offset = static_cast<std::uint32_t>(dos->e_lfanew);
  if (!FENV_SHELL_HAS_RANGE(nt_offset, sizeof(IMAGE_NT_HEADERS)))
    return 2;
  const IMAGE_NT_HEADERS *nt =
      reinterpret_cast<const IMAGE_NT_HEADERS *>(base + nt_offset);
  if (nt->Signature != IMAGE_NT_SIGNATURE)
    return 2;
  const IMAGE_OPTIONAL_HEADER64 &optional = nt->OptionalHeader;

  // ---- base relocations --------------------------------------------------
  const IMAGE_DATA_DIRECTORY &reloc_dir =
      optional.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
  if (reloc_dir.Size != 0) {
    if (!FENV_SHELL_HAS_RANGE(reloc_dir.VirtualAddress, reloc_dir.Size))
      return 3;

    const std::uintptr_t delta =
        image_begin - static_cast<std::uintptr_t>(optional.ImageBase);
    if (delta != 0) {
      BYTE *cursor = base + reloc_dir.VirtualAddress;
      BYTE *reloc_end = cursor + reloc_dir.Size;
      std::size_t blocks = 0;
      while (cursor + sizeof(IMAGE_BASE_RELOCATION) <= reloc_end) {
        const IMAGE_BASE_RELOCATION *block =
            reinterpret_cast<const IMAGE_BASE_RELOCATION *>(cursor);
        if (block->SizeOfBlock == 0)
          break; // trailing padding, same rule as ValidatePeImage
        if (block->SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION))
          return 3;
        if (block->SizeOfBlock > static_cast<DWORD>(reloc_end - cursor))
          return 3;
        const DWORD count =
            (block->SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
        const WORD *entries = reinterpret_cast<const WORD *>(
            cursor + sizeof(IMAGE_BASE_RELOCATION));
        for (DWORD i = 0; i < count; ++i) {
          const WORD type = static_cast<WORD>(entries[i] >> 12);
          const WORD offset = static_cast<WORD>(entries[i] & 0x0FFF);
          if (type == IMAGE_REL_BASED_ABSOLUTE)
            continue;
          if (type != IMAGE_REL_BASED_DIR64)
            return 3;
          const std::uintptr_t target =
              static_cast<std::uintptr_t>(block->VirtualAddress) + offset;
          if (!FENV_SHELL_HAS_RANGE(target, sizeof(std::uintptr_t)))
            return 3;
          *reinterpret_cast<std::uintptr_t *>(base + target) += delta;
        }
        cursor += block->SizeOfBlock;
        if (++blocks > 65536)
          return 3;
      }
    }
  }

  // ---- imports -----------------------------------------------------------
  const IMAGE_DATA_DIRECTORY &import_dir =
      optional.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
  if (import_dir.Size != 0) {
    if (!FENV_SHELL_HAS_RANGE(import_dir.VirtualAddress, import_dir.Size))
      return 4;
    if (context->load_library == nullptr ||
        context->get_proc_address == nullptr)
      return 4;

    for (std::size_t descriptor_index = 0; descriptor_index < 512;
         ++descriptor_index) {
      const std::uintptr_t descriptor_offset =
          static_cast<std::uintptr_t>(import_dir.VirtualAddress) +
          descriptor_index * sizeof(IMAGE_IMPORT_DESCRIPTOR);
      if (!FENV_SHELL_HAS_RANGE(descriptor_offset,
                                sizeof(IMAGE_IMPORT_DESCRIPTOR)))
        return 4;
      const IMAGE_IMPORT_DESCRIPTOR *descriptor =
          reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR *>(base +
                                                            descriptor_offset);
      if (descriptor->Name == 0)
        break; // terminator
      if (!FENV_SHELL_HAS_RANGE(descriptor->Name, 1))
        return 4;

      // The DLL name must be NUL-terminated inside the image: LoadLibraryA
      // would otherwise read past the allocation.
      bool dll_name_terminated = false;
      for (std::uint32_t c = 0; c < 512; ++c) {
        const std::uintptr_t at =
            static_cast<std::uintptr_t>(descriptor->Name) + c;
        if (!FENV_SHELL_HAS_RANGE(at, 1))
          break;
        if (*(base + at) == 0) {
          dll_name_terminated = true;
          break;
        }
      }
      if (!dll_name_terminated)
        return 4;

      HMODULE module = context->load_library(
          reinterpret_cast<const char *>(base + descriptor->Name));
      if (module == nullptr)
        return 4;

      const std::uint32_t lookup_rva = descriptor->OriginalFirstThunk != 0
                                           ? descriptor->OriginalFirstThunk
                                           : descriptor->FirstThunk;
      const std::uint32_t function_rva = descriptor->FirstThunk;
      if (lookup_rva == 0 || function_rva == 0)
        continue;

      for (std::size_t thunk_index = 0; thunk_index < 65536; ++thunk_index) {
        const std::uintptr_t lookup_offset =
            static_cast<std::uintptr_t>(lookup_rva) +
            thunk_index * sizeof(std::uintptr_t);
        const std::uintptr_t slot_offset =
            static_cast<std::uintptr_t>(function_rva) +
            thunk_index * sizeof(std::uintptr_t);
        if (!FENV_SHELL_HAS_RANGE(lookup_offset, sizeof(std::uintptr_t)) ||
            !FENV_SHELL_HAS_RANGE(slot_offset, sizeof(std::uintptr_t)))
          return 4;

        const std::uintptr_t thunk =
            *reinterpret_cast<const std::uintptr_t *>(base + lookup_offset);
        if (thunk == 0)
          break;

        FARPROC address = nullptr;
        if (IMAGE_SNAP_BY_ORDINAL(thunk)) {
          address = context->get_proc_address(
              module, reinterpret_cast<LPCSTR>(thunk & 0xFFFF));
        } else {
          if (!FENV_SHELL_HAS_RANGE(thunk, sizeof(IMAGE_IMPORT_BY_NAME)))
            return 4;
          const IMAGE_IMPORT_BY_NAME *by_name =
              reinterpret_cast<const IMAGE_IMPORT_BY_NAME *>(base + thunk);
          bool function_name_terminated = false;
          for (std::uint32_t c = 0; c < 512; ++c) {
            const std::uintptr_t at =
                thunk + offsetof(IMAGE_IMPORT_BY_NAME, Name) + c;
            if (!FENV_SHELL_HAS_RANGE(at, 1))
              break;
            if (*(base + at) == 0) {
              function_name_terminated = true;
              break;
            }
          }
          if (!function_name_terminated)
            return 4;
          address = context->get_proc_address(module, by_name->Name);
        }
        if (address == nullptr)
          return 4;
        *reinterpret_cast<std::uintptr_t *>(base + slot_offset) =
            reinterpret_cast<std::uintptr_t>(address);
      }
    }
  }

  // ---- TLS callbacks -----------------------------------------------------
  const IMAGE_DATA_DIRECTORY &tls_dir =
      optional.DataDirectory[IMAGE_DIRECTORY_ENTRY_TLS];
  if (tls_dir.Size != 0) {
    if (!FENV_SHELL_HAS_RANGE(tls_dir.VirtualAddress,
                              sizeof(IMAGE_TLS_DIRECTORY)))
      return 5;
    const IMAGE_TLS_DIRECTORY *tls =
        reinterpret_cast<const IMAGE_TLS_DIRECTORY *>(base +
                                                      tls_dir.VirtualAddress);
    if (tls->AddressOfCallBacks != 0) {
      for (std::size_t i = 0; i < 64; ++i) {
        const std::uintptr_t slot =
            static_cast<std::uintptr_t>(tls->AddressOfCallBacks) +
            i * sizeof(std::uintptr_t);
        if (slot < image_begin ||
            slot > image_begin + image_size - sizeof(std::uintptr_t))
          return 5;
        const PIMAGE_TLS_CALLBACK callback =
            *reinterpret_cast<const PIMAGE_TLS_CALLBACK *>(slot);
        if (callback == nullptr)
          break;
        callback(base, DLL_PROCESS_ATTACH, nullptr);
      }
    }
  }

  // ---- SEH (.pdata) ------------------------------------------------------
  if (context->register_seh) {
    const IMAGE_DATA_DIRECTORY &exception_dir =
        optional.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
    if (exception_dir.Size != 0) {
      if (!FENV_SHELL_HAS_RANGE(exception_dir.VirtualAddress,
                                exception_dir.Size))
        return 6;
      if (context->add_function_table == nullptr)
        return 6;
      const DWORD count =
          exception_dir.Size / sizeof(IMAGE_RUNTIME_FUNCTION_ENTRY);
      if (count == 0)
        return 6;
      if (!context->add_function_table(reinterpret_cast<PRUNTIME_FUNCTION>(
                                           base + exception_dir.VirtualAddress),
                                       count,
                                       static_cast<DWORD64>(image_begin))) {
        // The worker reads game memory inside __try/__except; without a
        // registered table an access violation would take the game down.
        return 6;
      }
      context->seh_registered = TRUE;
    }
  }

  // ---- DllMain -----------------------------------------------------------
  if (optional.AddressOfEntryPoint == 0)
    return 7;
  if (optional.AddressOfEntryPoint >= image_size)
    return 7;
  const auto dll_main = reinterpret_cast<BOOL(WINAPI *)(void *, DWORD, void *)>(
      base + optional.AddressOfEntryPoint);
  dll_main(base, context->reason, context->reserved);

  context->module = reinterpret_cast<HMODULE>(base);
  return 0;
}

__declspec(noinline, safebuffers) static DWORD WINAPI
UnmapShell(LPVOID parameter) {
  UnmapContext *context = static_cast<UnmapContext *>(parameter);
  if (context == nullptr || context->image_base == nullptr)
    return 1;
  if (context->delay_ms != 0 && context->sleep_ms != nullptr)
    context->sleep_ms(context->delay_ms);
  if (context->function_table != nullptr &&
      context->delete_function_table != nullptr) {
    context->delete_function_table(context->function_table);
  }
  if (context->virtual_free == nullptr)
    return 2;
  return context->virtual_free(context->image_base, 0, MEM_RELEASE) ? 0 : 3;
}

#pragma check_stack
#pragma strict_gs_check(pop)
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma code_seg(pop)

#undef FENV_SHELL_HAS_RANGE

// ------------------------------------------------------------- shell section

struct ShellSectionView {
  const std::byte *code = nullptr;
  std::size_t size = 0;
  std::size_t map_entry = 0;
  std::size_t unmap_entry = 0;
  std::uintptr_t module_base = 0;
  std::size_t module_size = 0;
};

bool LocateShellSection(ShellSectionView &out, std::string &error) {
  out = ShellSectionView{};
  HMODULE module = nullptr;
  if (!::GetModuleHandleExW(
          GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
              GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
          reinterpret_cast<LPCWSTR>(reinterpret_cast<const void *>(&MapShell)),
          &module) ||
      module == nullptr) {
    error = "cannot locate the fenv-schema module that owns the shellcode";
    return false;
  }

  const auto *base = reinterpret_cast<const std::byte *>(module);
  IMAGE_DOS_HEADER dos{};
  std::memcpy(&dos, base, sizeof(dos));
  if (dos.e_magic != IMAGE_DOS_SIGNATURE) {
    error = "fenv-schema image has no DOS header";
    return false;
  }
  const auto *nt =
      reinterpret_cast<const IMAGE_NT_HEADERS *>(base + dos.e_lfanew);
  if (nt->Signature != IMAGE_NT_SIGNATURE) {
    error = "fenv-schema image has no NT header";
    return false;
  }

  out.module_base = reinterpret_cast<std::uintptr_t>(module);
  out.module_size = nt->OptionalHeader.SizeOfImage;

  const IMAGE_SECTION_HEADER *sections = IMAGE_FIRST_SECTION(nt);
  const IMAGE_SECTION_HEADER *shell = nullptr;
  for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
    if (std::memcmp(sections[i].Name, "fenvshl", 8) == 0) {
      shell = &sections[i];
      break;
    }
  }
  if (shell == nullptr) {
    error = "the fenvshl shellcode section is missing (check #pragma "
            "code_seg in injector.cpp)";
    return false;
  }

  const std::uint64_t section_start =
      static_cast<std::uint64_t>(out.module_base) + shell->VirtualAddress;
  std::uint64_t section_size = shell->Misc.VirtualSize;
  if (section_size == 0)
    section_size = shell->SizeOfRawData;
  if (section_size == 0 || section_size > kShellPageSize) {
    error = "the fenvshl section has an unexpected size";
    return false;
  }
  if (shell->VirtualAddress > out.module_size ||
      section_size > out.module_size - shell->VirtualAddress) {
    error = "the fenvshl section lies outside the module image";
    return false;
  }

  const auto map_address = reinterpret_cast<std::uintptr_t>(&MapShell);
  const auto unmap_address = reinterpret_cast<std::uintptr_t>(&UnmapShell);
  if (map_address < section_start ||
      map_address - section_start >= section_size ||
      unmap_address < section_start ||
      unmap_address - section_start >= section_size) {
    error = "the shellcode functions are not inside the fenvshl section";
    return false;
  }

  out.code = base + shell->VirtualAddress;
  out.size = static_cast<std::size_t>(section_size);
  out.map_entry = static_cast<std::size_t>(map_address - section_start);
  out.unmap_entry = static_cast<std::size_t>(unmap_address - section_start);
  return true;
}

// Counts direct control transfers and RIP-relative memory references whose
// target lands inside fenv-schema but outside the copied section. Such a
// reference would break once the section is executed at another address.
std::size_t CountOutOfSectionReferences(const ShellSectionView &view,
                                        std::string &sample) {
  const std::uintptr_t section_start =
      reinterpret_cast<std::uintptr_t>(view.code);
  const std::uintptr_t section_end = section_start + view.size;
  const std::uintptr_t module_end = view.module_base + view.module_size;
  std::size_t outside = 0;
  char detail[128] = {};

  const auto check_target = [&](std::uintptr_t target, std::size_t offset) {
    if (target >= view.module_base && target < module_end &&
        !(target >= section_start && target < section_end)) {
      if (outside == 0) {
        std::snprintf(
            detail, sizeof(detail),
            "first out-of-section reference at +0x%X -> module+0x%llX",
            static_cast<unsigned>(offset),
            static_cast<unsigned long long>(target - view.module_base));
      }
      ++outside;
    }
  };

  const std::byte *code = view.code;
  for (std::size_t i = 0; i + 5 <= view.size; ++i) {
    const auto b0 = static_cast<unsigned char>(code[i]);
    const auto b1 =
        (i + 1 < view.size) ? static_cast<unsigned char>(code[i + 1]) : 0u;
    const auto b2 =
        (i + 2 < view.size) ? static_cast<unsigned char>(code[i + 2]) : 0u;

    if (b0 == 0xE8 || b0 == 0xE9) { // call/jmp rel32
      std::int32_t displacement = 0;
      std::memcpy(&displacement, code + i + 1, sizeof(displacement));
      check_target(reinterpret_cast<std::uintptr_t>(code + i + 5) +
                       static_cast<std::intptr_t>(displacement),
                   i);
      continue;
    }

    // REX (0x40..0x4F) + mov/lea + modrm(00,101) => [rip+disp32]
    std::size_t length = 0;
    if (b0 >= 0x40 && b0 <= 0x4F && (b1 == 0x8B || b1 == 0x8D) &&
        (b2 & 0xC7) == 0x05) {
      length = 7;
    } else if ((b0 == 0x8B || b0 == 0x8D) && (b1 & 0xC7) == 0x05) {
      length = 6;
    }
    if (length != 0 && i + length <= view.size) {
      std::int32_t displacement = 0;
      std::memcpy(&displacement, code + i + length - 4, sizeof(displacement));
      check_target(reinterpret_cast<std::uintptr_t>(code + i + length) +
                       static_cast<std::intptr_t>(displacement),
                   i);
    }
  }

  sample = outside == 0 ? std::string() : std::string(detail);
  return outside;
}

bool QueryProcessModuleBase(DWORD pid, const wchar_t *module_name,
                            std::uint64_t &base) {
  base = 0;
  HANDLE snapshot =
      ::CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
  if (snapshot == INVALID_HANDLE_VALUE)
    return false;
  MODULEENTRY32W entry{};
  entry.dwSize = sizeof(entry);
  bool found = false;
  if (::Module32FirstW(snapshot, &entry)) {
    do {
      if (_wcsicmp(entry.szModule, module_name) == 0) {
        base = reinterpret_cast<std::uint64_t>(entry.modBaseAddr);
        found = true;
        break;
      }
    } while (::Module32NextW(snapshot, &entry));
  }
  ::CloseHandle(snapshot);
  return found;
}

} // namespace

// ------------------------------------------------------------- public API

bool LoadPeImage(const std::filesystem::path &path, PeImage &out,
                 std::string &error) {
  std::vector<std::byte> bytes;
  if (!LoadFile(path, bytes, error)) {
    error = Utf8FromWide(path.wstring()) + ": " + error;
    return false;
  }
  if (!ParseImage(std::move(bytes), out, error)) {
    error = Utf8FromWide(path.wstring()) + ": " + error;
    return false;
  }
  out.path = path;
  return true;
}

bool ValidatePeImage(const PeImage &image, std::string &error) {
  error.clear();
  if (image.bytes.empty()) {
    error = "image buffer is empty";
    return false;
  }
  if (image.machine != IMAGE_FILE_MACHINE_AMD64) {
    error = "image machine is not IMAGE_FILE_MACHINE_AMD64";
    return false;
  }
  if ((image.characteristics & IMAGE_FILE_DLL) == 0) {
    error = "image is not a DLL (IMAGE_FILE_DLL is clear)";
    return false;
  }
  if (image.size_of_image == 0 || image.size_of_image > kMaxImageSize ||
      (image.size_of_image & 0xFFF) != 0) {
    error = "SizeOfImage is zero, too large or not page aligned";
    return false;
  }
  if (image.size_of_headers == 0 ||
      image.size_of_headers > image.bytes.size() ||
      image.size_of_headers > image.size_of_image) {
    error = "SizeOfHeaders is empty or larger than the file/image";
    return false;
  }
  if (image.preferred_base == 0 || (image.preferred_base & 0xFFFF) != 0) {
    error = "ImageBase is zero or not 64K aligned";
    return false;
  }
  if (image.entry_point_rva == 0 ||
      image.entry_point_rva >= image.size_of_image) {
    error = "no usable DllMain entry point";
    return false;
  }
  if (image.sections.empty() || image.sections.size() > kMaxSections) {
    error = "unreasonable section count";
    return false;
  }

  bool entry_in_section = false;
  for (const PeSection &section : image.sections) {
    if (section.virtual_address >= image.size_of_image) {
      error = "section " + section.name + " starts outside SizeOfImage";
      return false;
    }
    const std::uint64_t extent =
        std::max<std::uint64_t>(section.virtual_size, section.raw_size);
    if (extent == 0) {
      error = "section " + section.name + " is empty";
      return false;
    }
    if (extent > image.size_of_image - section.virtual_address) {
      error = "section " + section.name + " extends past SizeOfImage";
      return false;
    }
    if (section.raw_size != 0 &&
        static_cast<std::uint64_t>(section.raw_offset) + section.raw_size >
            image.bytes.size()) {
      error = "section " + section.name + " raw data extends past EOF";
      return false;
    }
    if (image.entry_point_rva >= section.virtual_address &&
        static_cast<std::uint64_t>(image.entry_point_rva) <
            static_cast<std::uint64_t>(section.virtual_address) + extent) {
      entry_in_section = true;
    }
  }
  if (!entry_in_section) {
    error = "entry point does not fall inside any section";
    return false;
  }

  if (image.imports.rva == 0 || image.imports.size == 0) {
    error = "image has no import directory";
    return false;
  }
  if (image.imports.size < sizeof(IMAGE_IMPORT_DESCRIPTOR) ||
      image.imports.rva >= image.size_of_image ||
      image.imports.size > image.size_of_image - image.imports.rva) {
    error = "import directory is outside SizeOfImage";
    return false;
  }
  std::uint64_t import_offset = 0;
  if (!RvaToFileOffset(image, image.imports.rva,
                       sizeof(IMAGE_IMPORT_DESCRIPTOR), import_offset)) {
    error = "import directory is not backed by file bytes";
    return false;
  }

  if (image.exceptions.rva == 0 || image.exceptions.size == 0) {
    error = "image has no .pdata exception directory; SEH cannot be registered";
    return false;
  }
  if (image.exceptions.rva >= image.size_of_image ||
      image.exceptions.size > image.size_of_image - image.exceptions.rva ||
      image.exceptions.size % sizeof(IMAGE_RUNTIME_FUNCTION_ENTRY) != 0) {
    error = "exception directory is outside SizeOfImage or misaligned";
    return false;
  }

  if (image.tls.rva != 0 || image.tls.size != 0) {
    if (image.tls.rva == 0 || image.tls.size == 0 ||
        image.tls.rva >= image.size_of_image ||
        image.tls.size > image.size_of_image - image.tls.rva) {
      error = "TLS directory is inconsistent or outside SizeOfImage";
      return false;
    }
  }

  if (!ValidateRelocationBlocks(image, error))
    return false;
  return true;
}

std::vector<SelfTestCheck> SelfTest(const std::filesystem::path &worker_path) {
  std::vector<SelfTestCheck> checks;
  const auto add = [&](std::string name, bool ok, std::string detail = {}) {
    checks.push_back(SelfTestCheck{std::move(name), ok, std::move(detail)});
  };

  add("worker DLL path is provided", !worker_path.empty(),
      Utf8FromWide(worker_path.wstring()));

  PeImage image;
  std::string error;
  const bool loaded =
      !worker_path.empty() && LoadPeImage(worker_path, image, error);
  add("worker DLL parses as a PE image", loaded,
      loaded ? std::to_string(image.bytes.size()) + " bytes" : error);
  if (!loaded)
    return checks;

  const bool valid = ValidatePeImage(image, error);
  add("worker DLL passes manual-map validation", valid, valid ? "" : error);

  add("worker DLL is PE32+ x64", image.machine == IMAGE_FILE_MACHINE_AMD64,
      Hex(image.machine));
  add("worker DLL has base relocations",
      image.relocations.rva != 0 && image.relocations.size != 0,
      Hex(image.relocations.rva) + " / " +
          std::to_string(image.relocations.size) + " bytes");
  add("worker .pdata is present for SEH registration",
      image.exceptions.size != 0,
      std::to_string(image.exceptions.size) + " bytes");
  add("worker entry point is inside a section",
      image.entry_point_rva != 0 && image.entry_point_rva < image.size_of_image,
      Hex(image.entry_point_rva));
  add("worker SizeOfImage is page aligned and bounded",
      image.size_of_image != 0 && image.size_of_image <= kMaxImageSize &&
          (image.size_of_image & 0xFFF) == 0,
      Hex(image.size_of_image));

  // ---- malformed variants must be rejected ------------------------------
  const auto rejects = [&](const char *label,
                           const std::vector<std::byte> &bytes) {
    PeImage mutated;
    std::string why;
    const bool parsed = ParseImage(bytes, mutated, why);
    const bool accepted = parsed && ValidatePeImage(mutated, why);
    add(label, !accepted, accepted ? "malformed image was accepted" : why);
  };
  const auto write_u16 = [](std::vector<std::byte> &bytes, std::size_t offset,
                            std::uint16_t value) {
    if (offset + sizeof(value) > bytes.size())
      return false;
    std::memcpy(bytes.data() + offset, &value, sizeof(value));
    return true;
  };
  const auto write_u32 = [](std::vector<std::byte> &bytes, std::size_t offset,
                            std::uint32_t value) {
    if (offset + sizeof(value) > bytes.size())
      return false;
    std::memcpy(bytes.data() + offset, &value, sizeof(value));
    return true;
  };

  {
    std::vector<std::byte> bytes = image.bytes;
    if (!bytes.empty())
      bytes[0] = static_cast<std::byte>('X');
    rejects("rejects a bad MZ signature", bytes);
  }
  {
    std::vector<std::byte> bytes = image.bytes;
    write_u32(bytes, image.nt_offset, 0xDEADBEEFu);
    rejects("rejects a bad NT signature", bytes);
  }
  {
    std::vector<std::byte> bytes = image.bytes;
    write_u16(bytes, image.nt_offset + 4,
              static_cast<std::uint16_t>(IMAGE_FILE_MACHINE_I386));
    rejects("rejects a non-x64 machine", bytes);
  }
  {
    std::vector<std::byte> bytes = image.bytes;
    write_u16(
        bytes,
        image.nt_offset + 4 + offsetof(IMAGE_FILE_HEADER, Characteristics),
        static_cast<std::uint16_t>(image.characteristics & ~IMAGE_FILE_DLL));
    rejects("rejects a non-DLL image", bytes);
  }
  {
    std::vector<std::byte> bytes = image.bytes;
    write_u32(bytes,
              image.optional_offset +
                  offsetof(IMAGE_OPTIONAL_HEADER64, SizeOfImage),
              0);
    rejects("rejects a zero SizeOfImage", bytes);
  }
  {
    std::vector<std::byte> bytes = image.bytes;
    write_u32(bytes,
              image.section_table_offset +
                  offsetof(IMAGE_SECTION_HEADER, PointerToRawData),
              0x7FFFFFF0u);
    rejects("rejects a section pointing past EOF", bytes);
  }
  {
    std::vector<std::byte> bytes = image.bytes;
    const std::size_t reloc_entry =
        image.data_dir_offset +
        IMAGE_DIRECTORY_ENTRY_BASERELOC * sizeof(IMAGE_DATA_DIRECTORY);
    write_u32(bytes, reloc_entry, 0xFFFFFF00u);
    rejects("rejects a relocation directory outside the image", bytes);
  }
  {
    std::vector<std::byte> bytes = image.bytes;
    std::uint64_t offset = 0;
    const bool mapped = RvaToFileOffset(image, image.relocations.rva,
                                        sizeof(IMAGE_BASE_RELOCATION), offset);
    if (mapped) {
      write_u16(bytes,
                static_cast<std::size_t>(offset) +
                    offsetof(IMAGE_BASE_RELOCATION, SizeOfBlock),
                0);
    }
    add("relocation block mutation is testable", mapped,
        mapped ? "first block header patched"
               : "relocation block not file-backed");
    if (mapped)
      rejects("rejects an empty relocation block", bytes);
  }

  // ---- shellcode section -------------------------------------------------
  ShellSectionView shell;
  std::string shell_error;
  const bool shell_ok = LocateShellSection(shell, shell_error);
  add("shellcode lives in the fenvshl section", shell_ok, shell_error);
  if (shell_ok) {
    add("shellcode section fits the remote page", shell.size <= kShellPageSize,
        std::to_string(shell.size) + " bytes");
    char entries[96];
    std::snprintf(entries, sizeof(entries), "map=+0x%X unmap=+0x%X",
                  static_cast<unsigned>(shell.map_entry),
                  static_cast<unsigned>(shell.unmap_entry));
    add("shellcode entries are inside the section",
        shell.map_entry < shell.size && shell.unmap_entry < shell.size,
        entries);

    std::string sample;
    const std::size_t outside = CountOutOfSectionReferences(shell, sample);
    add("shellcode is position independent", outside == 0,
        outside == 0 ? "no out-of-section code/data references" : sample);
  }

  add("mapping context fits the context page",
      sizeof(MappingContext) <= kShellPageSize,
      std::to_string(sizeof(MappingContext)) + " bytes");
  return checks;
}

std::filesystem::path TempPath(const wchar_t *file_name) {
  if (file_name == nullptr)
    return {};
  std::wstring buffer(32768, L'\0');
  const DWORD length =
      ::GetTempPathW(static_cast<DWORD>(buffer.size()), buffer.data());
  if (length == 0 || length >= buffer.size())
    return {};
  buffer.resize(length);
  std::filesystem::path path(buffer);
  path /= file_name;
  return path;
}

WorkerLocation ResolveWorkerDll(const std::filesystem::path &explicit_path) {
  WorkerLocation location;
  const auto consider = [&](const std::filesystem::path &candidate,
                            const char *origin) {
    if (candidate.empty())
      return false;
    std::error_code ec;
    const bool exists = std::filesystem::is_regular_file(candidate, ec) && !ec;
    location.tried.push_back(std::string(origin) + ": " +
                             Utf8FromWide(candidate.wstring()) +
                             (exists ? "" : " (missing)"));
    if (!exists)
      return false;
    location.path = candidate;
    return true;
  };

  // An explicit --worker path is authoritative: a typo must fail instead of
  // silently falling back to a stale build output.
  if (!explicit_path.empty()) {
    consider(explicit_path, "--worker");
    return location;
  }

  std::wstring environment(32768, L'\0');
  const DWORD length =
      ::GetEnvironmentVariableW(L"FENV_SCHEMA_WORKER", environment.data(),
                                static_cast<DWORD>(environment.size()));
  if (length > 0 && length < environment.size()) {
    environment.resize(length);
    if (consider(std::filesystem::path(environment), "$FENV_SCHEMA_WORKER"))
      return location;
  }

  std::wstring module_path(32768, L'\0');
  const DWORD module_length = ::GetModuleFileNameW(
      nullptr, module_path.data(), static_cast<DWORD>(module_path.size()));
  if (module_length > 0 && module_length < module_path.size()) {
    module_path.resize(module_length);
    const std::filesystem::path exe_dir =
        std::filesystem::path(module_path).parent_path();
    if (consider(exe_dir / L"fenv-schema-worker.dll",
                 "next to fenv-schema.exe"))
      return location;
  }

#if defined(FENV_SCHEMA_WORKER_DIR)
  {
    const std::filesystem::path build_dir(
        WideFromUtf8(std::string(FENV_SCHEMA_WORKER_DIR)));
    if (consider(build_dir / L"fenv-schema-worker.dll", "CMake build output"))
      return location;
  }
#endif

  return location;
}

DWORD FindProcess(const std::wstring &image_name) {
  if (image_name.empty())
    return 0;
  HANDLE snapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  if (snapshot == INVALID_HANDLE_VALUE)
    return 0;
  PROCESSENTRY32W entry{};
  entry.dwSize = sizeof(entry);
  DWORD pid = 0;
  if (::Process32FirstW(snapshot, &entry)) {
    do {
      if (_wcsicmp(entry.szExeFile, image_name.c_str()) == 0) {
        pid = entry.th32ProcessID;
        break;
      }
    } while (::Process32NextW(snapshot, &entry));
  }
  ::CloseHandle(snapshot);
  return pid;
}

bool IsProcessElevated() {
  HANDLE token = nullptr;
  if (!::OpenProcessToken(::GetCurrentProcess(), TOKEN_QUERY, &token))
    return false;
  TOKEN_ELEVATION elevation{};
  DWORD size = 0;
  const bool ok = ::GetTokenInformation(token, TokenElevation, &elevation,
                                        sizeof(elevation), &size) != FALSE;
  ::CloseHandle(token);
  return ok && elevation.TokenIsElevated != 0;
}

bool SystemModuleBasesMatch(DWORD pid, std::string &detail) {
  detail.clear();
  if (pid == 0) {
    detail = "no target process id";
    return false;
  }

  struct ModulePair {
    const wchar_t *name;
    HMODULE local;
  };
  const ModulePair pairs[] = {
      {L"kernel32.dll", ::GetModuleHandleW(L"kernel32.dll")},
      {L"ntdll.dll", ::GetModuleHandleW(L"ntdll.dll")},
  };

  for (const ModulePair &pair : pairs) {
    if (pair.local == nullptr) {
      detail =
          std::string("fenv-schema has no local ") + Utf8FromWide(pair.name);
      return false;
    }
    std::uint64_t remote = 0;
    if (!QueryProcessModuleBase(pid, pair.name, remote)) {
      detail = std::string("cannot read the target module list to locate ") +
               Utf8FromWide(pair.name);
      return false;
    }
    if (remote != reinterpret_cast<std::uint64_t>(pair.local)) {
      detail =
          std::string("SYSTEM_DLL_BASE_MISMATCH: ") + Utf8FromWide(pair.name) +
          " is " + Hex(remote) + " in the target and " +
          Hex(reinterpret_cast<std::uint64_t>(pair.local)) + " in fenv-schema";
      return false;
    }
  }
  return true;
}

InjectResult Inject(DWORD pid, const PeImage &image,
                    const InjectOptions &options) {
  InjectResult result;
  std::vector<std::string> *log = options.log;

  std::string error;
  if (!ValidatePeImage(image, error)) {
    result.error = error;
    return result;
  }
  if (pid == 0) {
    result.error = "no target process id";
    return result;
  }
  if (!SystemModuleBasesMatch(pid, error)) {
    result.error = error;
    return result;
  }

  HANDLE process =
      ::OpenProcess(PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ |
                        PROCESS_QUERY_INFORMATION | PROCESS_CREATE_THREAD,
                    FALSE, pid);
  if (process == nullptr) {
    result.error = "OpenProcess failed (" + WindowsError(::GetLastError()) +
                   "); the game may need to run elevated";
    return result;
  }

  void *remote_image = nullptr;
  void *code_page = nullptr;
  void *context_page = nullptr;
  bool thread_started = false;
  bool thread_exited = false;
  std::string failure;

  do {
    remote_image =
        ::VirtualAllocEx(process, nullptr, image.size_of_image,
                         MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (remote_image == nullptr) {
      failure = "VirtualAllocEx failed for the image (" +
                WindowsError(::GetLastError()) + ")";
      break;
    }
    LogTo(log, "image: %u bytes at %s", image.size_of_image,
          Hex(reinterpret_cast<std::uint64_t>(remote_image)).c_str());

    SIZE_T written = 0;
    if (!::WriteProcessMemory(process, remote_image, image.bytes.data(),
                              image.size_of_headers, &written) ||
        written != image.size_of_headers) {
      failure = "WriteProcessMemory failed for the PE headers (" +
                WindowsError(::GetLastError()) + ")";
      break;
    }

    for (const PeSection &section : image.sections) {
      if (section.raw_size == 0)
        continue;
      std::uint64_t copy_size = section.raw_size;
      if (section.virtual_size != 0)
        copy_size =
            (std::min)(copy_size,
                       static_cast<std::uint64_t>(section.virtual_size));
      if (copy_size == 0)
        continue;
      void *destination =
          static_cast<BYTE *>(remote_image) + section.virtual_address;
      if (!::WriteProcessMemory(process, destination,
                                image.bytes.data() + section.raw_offset,
                                static_cast<SIZE_T>(copy_size), &written) ||
          written != copy_size) {
        failure = "WriteProcessMemory failed for section " + section.name +
                  " (" + WindowsError(::GetLastError()) + ")";
        break;
      }
    }
    if (!failure.empty())
      break;

    ShellSectionView shell;
    if (!LocateShellSection(shell, error)) {
      failure = error;
      break;
    }
    LogTo(log, "shellcode: %u bytes, map=+0x%X unmap=+0x%X",
          static_cast<unsigned>(shell.size),
          static_cast<unsigned>(shell.map_entry),
          static_cast<unsigned>(shell.unmap_entry));

    code_page =
        ::VirtualAllocEx(process, nullptr, kShellPageSize,
                         MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (code_page == nullptr) {
      failure = "VirtualAllocEx failed for the shellcode (" +
                WindowsError(::GetLastError()) + ")";
      break;
    }
    if (!::WriteProcessMemory(process, code_page, shell.code, shell.size,
                              &written) ||
        written != shell.size) {
      failure = "WriteProcessMemory failed for the shellcode (" +
                WindowsError(::GetLastError()) + ")";
      break;
    }

    context_page = ::VirtualAllocEx(process, nullptr, kShellPageSize,
                                    MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (context_page == nullptr) {
      failure = "VirtualAllocEx failed for the mapping context (" +
                WindowsError(::GetLastError()) + ")";
      break;
    }

    MappingContext context{};
    context.base = remote_image;
    context.load_library = ::LoadLibraryA;
    context.get_proc_address = ::GetProcAddress;
    context.add_function_table = ::RtlAddFunctionTable;
    context.module = nullptr;
    context.reason = DLL_PROCESS_ATTACH;
    context.reserved = nullptr;
    context.image_size = image.size_of_image;
    context.register_seh = options.register_seh ? TRUE : FALSE;
    context.seh_registered = FALSE;
    if (!::WriteProcessMemory(process, context_page, &context, sizeof(context),
                              &written) ||
        written != sizeof(context)) {
      failure = "WriteProcessMemory failed for the mapping context (" +
                WindowsError(::GetLastError()) + ")";
      break;
    }

    void *entry = static_cast<BYTE *>(code_page) + shell.map_entry;
    HANDLE thread = ::CreateRemoteThread(
        process, nullptr, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(entry),
        context_page, 0, nullptr);
    if (thread == nullptr) {
      failure =
          "CreateRemoteThread failed (" + WindowsError(::GetLastError()) + ")";
      break;
    }
    thread_started = true;

    const DWORD wait = ::WaitForSingleObject(thread, options.thread_timeout_ms);
    thread_exited = (wait == WAIT_OBJECT_0);
    DWORD exit_code = 0;
    ::GetExitCodeThread(thread, &exit_code);
    ::CloseHandle(thread);

    MappingContext mapped{};
    const bool read_back =
        ::ReadProcessMemory(process, context_page, &mapped, sizeof(mapped),
                            nullptr) != FALSE;

    if (wait == WAIT_TIMEOUT) {
      failure = "mapping thread timed out; the image and the stub pages are "
                "left mapped because the shellcode may still be running";
      break;
    }
    if (wait != WAIT_OBJECT_0) {
      failure =
          "WaitForSingleObject failed (" + WindowsError(::GetLastError()) + ")";
      break;
    }
    if (exit_code >= 0xC0000000u) {
      failure = "mapping thread crashed with exception " + Hex(exit_code);
      break;
    }
    if (exit_code != 0) {
      static const char *kExplanations[] = {
          "ok",
          "null parameter",
          "invalid PE headers",
          "relocation failure",
          "import resolution failure",
          "TLS callback failure",
          "SEH registration failure",
          "entry point failure",
      };
      std::string explanation =
          exit_code < (sizeof(kExplanations) / sizeof(kExplanations[0]))
              ? kExplanations[exit_code]
              : "unknown shellcode status";
      failure = "mapping shellcode returned " + std::to_string(exit_code) +
                " (" + explanation + ")";
      break;
    }
    if (!read_back) {
      failure = "cannot read back the mapping context (" +
                WindowsError(::GetLastError()) + ")";
      break;
    }

    result.ok = true;
    result.image_base = reinterpret_cast<std::uint64_t>(remote_image);
    result.shellcode_exit = exit_code;
    result.seh_registered = mapped.seh_registered != FALSE;
    LogTo(log, "DllMain returned; image base %s, SEH %s",
          Hex(result.image_base).c_str(),
          result.seh_registered ? "registered" : "not registered");
  } while (false);

  // Free the stub pages only when the remote thread is known to have exited.
  // On a timeout the shellcode may still be executing there, so the pages (and
  // the image) are deliberately leaked instead of turning a stall into a crash.
  const bool can_release = thread_exited || !thread_started;
  if (can_release) {
    if (code_page != nullptr)
      ::VirtualFreeEx(process, code_page, 0, MEM_RELEASE);
    if (context_page != nullptr)
      ::VirtualFreeEx(process, context_page, 0, MEM_RELEASE);
  } else {
    LogTo(log, "warning: mapping thread did not exit; remote allocations are "
               "left mapped");
  }
  if (!result.ok) {
    if (remote_image != nullptr && can_release)
      ::VirtualFreeEx(process, remote_image, 0, MEM_RELEASE);
    result.error = failure;
  }
  ::CloseHandle(process);
  return result;
}

bool ReleaseRemoteImage(DWORD pid, std::uint64_t image_base,
                        const PeImage &image, bool seh_registered,
                        std::uint32_t delay_ms, std::string &error) {
  error.clear();
  if (pid == 0 || image_base == 0) {
    error = "no target process id or image base";
    return false;
  }
  if (!SystemModuleBasesMatch(pid, error))
    return false;

  HANDLE process = ::OpenProcess(PROCESS_VM_OPERATION | PROCESS_VM_WRITE |
                                     PROCESS_VM_READ | PROCESS_CREATE_THREAD,
                                 FALSE, pid);
  if (process == nullptr) {
    error = "OpenProcess failed (" + WindowsError(::GetLastError()) + ")";
    return false;
  }

  ShellSectionView shell;
  if (!LocateShellSection(shell, error)) {
    ::CloseHandle(process);
    return false;
  }

  void *code_page =
      ::VirtualAllocEx(process, nullptr, kShellPageSize,
                       MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
  void *context_page =
      ::VirtualAllocEx(process, nullptr, kShellPageSize,
                       MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
  bool ok = false;
  bool thread_started = false;
  bool thread_exited = false;
  do {
    if (code_page == nullptr || context_page == nullptr) {
      error = "VirtualAllocEx failed for the release stub (" +
              WindowsError(::GetLastError()) + ")";
      break;
    }
    SIZE_T written = 0;
    if (!::WriteProcessMemory(process, code_page, shell.code, shell.size,
                              &written) ||
        written != shell.size) {
      error = "WriteProcessMemory failed for the release stub (" +
              WindowsError(::GetLastError()) + ")";
      break;
    }

    UnmapContext context{};
    context.image_base = reinterpret_cast<void *>(image_base);
    context.sleep_ms = ::Sleep;
    context.delete_function_table = ::RtlDeleteFunctionTable;
    context.virtual_free = ::VirtualFree;
    context.function_table = seh_registered && image.exceptions.rva != 0
                                 ? reinterpret_cast<PRUNTIME_FUNCTION>(
                                       image_base + image.exceptions.rva)
                                 : nullptr;
    context.delay_ms = delay_ms;
    if (!::WriteProcessMemory(process, context_page, &context, sizeof(context),
                              &written) ||
        written != sizeof(context)) {
      error = "WriteProcessMemory failed for the release context (" +
              WindowsError(::GetLastError()) + ")";
      break;
    }

    void *entry = static_cast<BYTE *>(code_page) + shell.unmap_entry;
    HANDLE thread = ::CreateRemoteThread(
        process, nullptr, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(entry),
        context_page, 0, nullptr);
    if (thread == nullptr) {
      error = "CreateRemoteThread failed for the release stub (" +
              WindowsError(::GetLastError()) + ")";
      break;
    }
    thread_started = true;
    const DWORD wait = ::WaitForSingleObject(thread, delay_ms + 10000);
    thread_exited = (wait == WAIT_OBJECT_0);
    DWORD exit_code = 0;
    ::GetExitCodeThread(thread, &exit_code);
    ::CloseHandle(thread);
    if (wait != WAIT_OBJECT_0) {
      error = "release stub did not finish; the image stays mapped and the "
              "stub pages are left allocated";
      break;
    }
    if (exit_code != 0) {
      error = "release stub returned " + std::to_string(exit_code) +
              "; the image may still be mapped";
      break;
    }
    ok = true;
  } while (false);

  const bool can_release = thread_exited || !thread_started;
  if (can_release) {
    if (code_page != nullptr)
      ::VirtualFreeEx(process, code_page, 0, MEM_RELEASE);
    if (context_page != nullptr)
      ::VirtualFreeEx(process, context_page, 0, MEM_RELEASE);
  }
  ::CloseHandle(process);
  return ok;
}

} // namespace fenv::inject
