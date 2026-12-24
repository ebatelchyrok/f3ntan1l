// Host-only manual-map PE loader. See manual_map.hpp for the contract.
// Uses only Windows API + PE structures (no hardcoded RVAs); every numeric
// bound below is a validation limit, not an engine address.

#include "manual_map.hpp"

#include "dota/order_pipeline.hpp"
#include "host_core.hpp"

#include <delayimp.h>

#include <cstring>
#include <string>
#include <vector>

namespace host {
namespace {

constexpr size_t kMaxSections = 96;
constexpr size_t kMaxImportDescriptors = 64;
constexpr size_t kMaxImportedFunctions = 1024;
constexpr size_t kMaxDelayDescriptors = 64;
constexpr size_t kMaxRelocEntries = 1000000;
constexpr size_t kMaxImageSize = 256u * 1024u * 1024u;
constexpr size_t kMaxFileSize = 256u * 1024u * 1024u;
constexpr size_t kMaxTlsCallbacks = 64;
constexpr size_t kMaxTlsTemplate = 1024u * 1024u;
constexpr size_t kMaxTlsZeroFill = 16u * 1024u * 1024u;
constexpr size_t kMaxDllName = 256;
constexpr size_t kMaxExportName = 512;
constexpr uint32_t kPluginExportNameMaxScan = 4096;

// --- SEH wrappers (same policy as the LoadLibrary path) --------------------

using LocalOnLoadFn = bool (*)(void *instance);
using LocalOnUnloadFn = void (*)(void *instance);

bool CallEntrySEH(EntryFn fn, const dota::detail::CoreApiTable *api,
                  dota::PluginCallbacks *cb) noexcept {
  bool ok = false;
  __try {
    ok = fn(api, cb);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    ok = false;
  }
  return ok;
}

bool CallOnLoadSEH(LocalOnLoadFn fn, void *instance) noexcept {
  bool ok = true;
  __try {
    ok = fn(instance) != 0;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    ok = false;
  }
  return ok;
}

void CallOnUnloadSEH(LocalOnUnloadFn fn, void *instance) noexcept {
  __try {
    fn(instance);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

// SAM-178 fix: service attribution for manual-map loads (same policy as the
// LoadLibrary path's DllServiceOwnerScope in coff_loader.cpp, duplicated
// here like the SEH wrappers above). Manual-map dispatch sets no
// CoffEnvironment, so without this override every Service_Register from
// entry/OnLoad landed in owner 0 — immortal by design, surviving UnloadAll
// and blocking (or shadowing with a dangling pointer) every later
// legitimate registration of the same id. The override lives only for the
// entry/OnLoad of this load; Commit hands the owner to the module record
// (revoked in UnloadManualLocked), otherwise the destructor rolls the
// failed load's registrations back.
struct ManualServiceOwnerScope {
  uint64_t owner = 0;
  bool committed = false;
  explicit ManualServiceOwnerScope(uint64_t o) : owner(o) {
    host::SetDllServiceOwner(o);
  }
  void Commit() noexcept {
    committed = true;
    host::SetDllServiceOwner(0);
  }
  ~ManualServiceOwnerScope() {
    host::SetDllServiceOwner(0);
    if (!committed && owner != 0) {
      try {
        host::KernelObjects().RevokeOwner(owner);
        host::Service_UnregisterByOwner(owner);
      } catch (...) {
        // Best-effort rollback: the load already failed.
      }
    }
  }
};

// Per-load unique service owner: the path alone is not enough, the same
// image can be mapped twice without an unload in between.
uint64_t NextManualServiceOwner(const std::wstring &path) {
  static std::atomic<uint64_t> seq{1};
  return host::ModuleIdForPath(
      L"manual-svc-owner:" + path + L"#" +
      std::to_wstring(seq.fetch_add(1, std::memory_order_relaxed)));
}

using TlsCallbackFn = void(NTAPI *)(void *base, DWORD reason, void *reserved);

bool CallTlsCallbackSEH(void *cb, void *base, DWORD reason) noexcept {
  __try {
    reinterpret_cast<TlsCallbackFn>(cb)(base, reason, nullptr);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
  return true;
}

bool CallDllMainSEH(DllMainFn fn, HMODULE hmod, DWORD reason, LPVOID reserved,
                    BOOL &result) noexcept {
  __try {
    result = fn(hmod, reason, reserved);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return false;
  }
  return true;
}

// --- Bounds helpers (overflow-safe) -----------------------------------------

bool InImage(size_t image_size, uint64_t rva, uint64_t len) noexcept {
  if (rva >= image_size)
    return false;
  if (len > image_size)
    return false;
  if (rva + len < rva)
    return false;
  return rva + len <= image_size;
}

bool InFile(size_t file_size, uint64_t off, uint64_t len) noexcept {
  if (off >= file_size && len != 0) {
    if (off > file_size)
      return false;
  }
  if (len > file_size)
    return false;
  if (off + len < off)
    return false;
  return off + len <= file_size;
}

// NUL-terminated string length bounded by the image; SIZE_MAX when
// unterminated.
size_t BoundedStrlen(const uint8_t *base, size_t image_size, uint64_t rva,
                     size_t max_len) noexcept {
  if (!InImage(image_size, rva, 1))
    return SIZE_MAX;
  size_t n = 0;
  while (n < max_len) {
    if (!InImage(image_size, rva + n, 1))
      return SIZE_MAX;
    if (base[rva + n] == 0)
      return n;
    ++n;
  }
  return SIZE_MAX;
}

void SetError(std::wstring *error, const wchar_t *msg) {
  if (error)
    *error = msg;
}

DWORD SectionProtect(uint32_t chars) noexcept {
  const bool exec = (chars & IMAGE_SCN_MEM_EXECUTE) != 0;
  const bool read = (chars & IMAGE_SCN_MEM_READ) != 0;
  const bool write = (chars & IMAGE_SCN_MEM_WRITE) != 0;
  if (exec)
    return write ? PAGE_EXECUTE_READWRITE : PAGE_EXECUTE_READ;
  if (write)
    return PAGE_READWRITE;
  if (read)
    return PAGE_READONLY;
  return PAGE_NOACCESS;
}

struct ParsedHeaders {
  const IMAGE_NT_HEADERS64 *nt = nullptr;
  const IMAGE_SECTION_HEADER *sections = nullptr;
  uint32_t section_count = 0;
  uint64_t image_base = 0;
  uint32_t entry_rva = 0;
  size_t image_size = 0;
  size_t headers_size = 0;
  uint32_t dir_count = 0;
  const IMAGE_DATA_DIRECTORY *dirs = nullptr;
};

bool ParseHeaders(const std::vector<uint8_t> &file, ParsedHeaders &out,
                  std::wstring *error) {
  if (file.size() < sizeof(IMAGE_DOS_HEADER)) {
    SetError(error, L"manualmap: file smaller than DOS header");
    return false;
  }
  IMAGE_DOS_HEADER dos{};
  std::memcpy(&dos, file.data(), sizeof(dos));
  if (dos.e_magic != IMAGE_DOS_SIGNATURE) {
    SetError(error, L"manualmap: bad DOS signature");
    return false;
  }
  if (dos.e_lfanew < 0 ||
      !InFile(file.size(), static_cast<uint64_t>(dos.e_lfanew),
              sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER))) {
    SetError(error, L"manualmap: e_lfanew out of file bounds");
    return false;
  }
  const uint8_t *nt_ptr = file.data() + dos.e_lfanew;
  DWORD sig = 0;
  std::memcpy(&sig, nt_ptr, sizeof(sig));
  if (sig != IMAGE_NT_SIGNATURE) {
    SetError(error, L"manualmap: bad NT signature");
    return false;
  }
  IMAGE_FILE_HEADER fh{};
  std::memcpy(&fh, nt_ptr + sizeof(sig), sizeof(fh));
  if (fh.Machine != IMAGE_FILE_MACHINE_AMD64) {
    SetError(error, L"manualmap: not AMD64");
    return false;
  }
  if (fh.NumberOfSections == 0 || fh.NumberOfSections > kMaxSections) {
    SetError(error, L"manualmap: bad section count");
    return false;
  }
  if (fh.SizeOfOptionalHeader != sizeof(IMAGE_OPTIONAL_HEADER64)) {
    SetError(error, L"manualmap: unexpected optional header size");
    return false;
  }
  const size_t opt_off =
      static_cast<size_t>(dos.e_lfanew) + sizeof(DWORD) + sizeof(fh);
  if (!InFile(file.size(), opt_off, sizeof(IMAGE_OPTIONAL_HEADER64)) ||
      !InFile(file.size(), opt_off + sizeof(IMAGE_OPTIONAL_HEADER64),
              static_cast<uint64_t>(fh.NumberOfSections) *
                  sizeof(IMAGE_SECTION_HEADER))) {
    SetError(error, L"manualmap: headers truncated");
    return false;
  }
  IMAGE_OPTIONAL_HEADER64 opt{};
  std::memcpy(&opt, file.data() + opt_off, sizeof(opt));
  if (opt.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
    SetError(error, L"manualmap: not PE32+");
    return false;
  }
  if (opt.SizeOfImage == 0 || opt.SizeOfImage > kMaxImageSize ||
      opt.SizeOfHeaders == 0 || opt.SizeOfHeaders > opt.SizeOfImage) {
    SetError(error, L"manualmap: bad SizeOfImage/SizeOfHeaders");
    return false;
  }
  if (opt.AddressOfEntryPoint != 0 &&
      opt.AddressOfEntryPoint >= opt.SizeOfImage) {
    SetError(error, L"manualmap: entry point outside image");
    return false;
  }
  if (opt.SizeOfHeaders > file.size()) {
    SetError(error, L"manualmap: headers larger than file");
    return false;
  }
  if (opt.NumberOfRvaAndSizes > IMAGE_NUMBEROF_DIRECTORY_ENTRIES) {
    SetError(error, L"manualmap: too many data directories");
    return false;
  }

  const auto *secs = reinterpret_cast<const IMAGE_SECTION_HEADER *>(
      file.data() + opt_off + sizeof(IMAGE_OPTIONAL_HEADER64));
  for (uint32_t i = 0; i < fh.NumberOfSections; ++i) {
    IMAGE_SECTION_HEADER sec{};
    std::memcpy(&sec, &secs[i], sizeof(sec));
    if (!InFile(file.size(), sec.PointerToRawData, sec.SizeOfRawData)) {
      SetError(error, L"manualmap: section raw data out of file bounds");
      return false;
    }
    const uint64_t commit = sec.Misc.VirtualSize > sec.SizeOfRawData
                                ? sec.Misc.VirtualSize
                                : sec.SizeOfRawData;
    if (!InImage(opt.SizeOfImage, sec.VirtualAddress, commit)) {
      SetError(error, L"manualmap: section virtual range out of image");
      return false;
    }
  }

  out.nt = reinterpret_cast<const IMAGE_NT_HEADERS64 *>(nt_ptr);
  out.sections = secs;
  out.section_count = fh.NumberOfSections;
  out.image_base = opt.ImageBase;
  out.entry_rva = opt.AddressOfEntryPoint;
  out.image_size = opt.SizeOfImage;
  out.headers_size = opt.SizeOfHeaders;
  out.dir_count = opt.NumberOfRvaAndSizes;
  // NOTE: point into the file buffer (owned by the caller), NOT into the
  // local `opt` copy whose DataDirectory array would dangle on return.
  out.dirs = reinterpret_cast<const IMAGE_DATA_DIRECTORY *>(
      file.data() + opt_off + offsetof(IMAGE_OPTIONAL_HEADER64, DataDirectory));
  return true;
}

bool GetDir(const ParsedHeaders &h, int idx, uint32_t &rva,
            uint32_t &size) noexcept {
  rva = 0;
  size = 0;
  if (idx < 0 || static_cast<uint32_t>(idx) >= h.dir_count)
    return false;
  IMAGE_DATA_DIRECTORY dir{};
  std::memcpy(&dir, &h.dirs[idx], sizeof(dir));
  if (dir.VirtualAddress == 0 || dir.Size == 0)
    return false;
  if (!InImage(h.image_size, dir.VirtualAddress, dir.Size))
    return false;
  rva = dir.VirtualAddress;
  size = dir.Size;
  return true;
}

} // namespace

bool ManualMapLoad(const std::wstring &path,
                   const dota::detail::CoreApiTable *api, ManualMapModule &out,
                   std::wstring *error) {
  (void)api;
  out = ManualMapModule{};

  HANDLE hfile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                             nullptr, OPEN_EXISTING, 0, nullptr);
  if (hfile == INVALID_HANDLE_VALUE) {
    SetError(error, L"manualmap: cannot open file");
    return false;
  }
  LARGE_INTEGER fsz{};
  BOOL size_ok = GetFileSizeEx(hfile, &fsz);
  std::vector<uint8_t> file;
  if (size_ok && fsz.QuadPart > 0 &&
      static_cast<uint64_t>(fsz.QuadPart) <= kMaxFileSize) {
    file.resize(static_cast<size_t>(fsz.QuadPart));
    size_t got = 0;
    BOOL read_ok = TRUE;
    while (got < file.size()) {
      DWORD chunk = 0;
      DWORD want = file.size() - got > 0x40000000
                       ? 0x40000000
                       : static_cast<DWORD>(file.size() - got);
      if (!ReadFile(hfile, file.data() + got, want, &chunk, nullptr) ||
          chunk == 0) {
        read_ok = FALSE;
        break;
      }
      got += chunk;
    }
    if (!read_ok || got != file.size())
      file.clear();
  }
  CloseHandle(hfile);
  if (file.empty()) {
    SetError(error, L"manualmap: cannot read file");
    return false;
  }

  ParsedHeaders h{};
  if (!ParseHeaders(file, h, error))
    return false;

  auto *image = static_cast<uint8_t *>(VirtualAlloc(
      nullptr, h.image_size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
  if (!image) {
    SetError(error, L"manualmap: VirtualAlloc failed");
    return false;
  }

  ManualMapModule mod{};
  mod.image_size = h.image_size;
  auto fail = [&](const wchar_t *msg) -> bool {
    SetError(error, msg);
    mod.base = image;
    ManualMapUnload(mod);
    image = nullptr;
    out = ManualMapModule{};
    return false;
  };

  // Copy headers + sections (image is zero-initialized: gaps stay zero).
  std::memcpy(image, file.data(), h.headers_size);
  for (uint32_t i = 0; i < h.section_count; ++i) {
    IMAGE_SECTION_HEADER sec{};
    std::memcpy(&sec, &h.sections[i], sizeof(sec));
    if (sec.SizeOfRawData == 0)
      continue;
    if (sec.PointerToRawData == 0)
      continue; // BSS-style: already zero
    std::memcpy(image + sec.VirtualAddress, file.data() + sec.PointerToRawData,
                sec.SizeOfRawData);
  }
  // NOTE: `file` must stay alive while parsed headers (h.dirs, h.sections)
  // are in use; it is released right before section protections below.
  mod.base = image;
  const uint64_t preferred = h.image_base;
  const int64_t delta =
      static_cast<int64_t>(reinterpret_cast<uintptr_t>(image)) -
      static_cast<int64_t>(preferred);

  // --- Base relocations (before any code can run) ---------------------------
  {
    uint32_t reloc_rva = 0, reloc_size = 0;
    if (GetDir(h, IMAGE_DIRECTORY_ENTRY_BASERELOC, reloc_rva, reloc_size)) {
      size_t off = reloc_rva;
      const size_t end = static_cast<size_t>(reloc_rva) + reloc_size;
      size_t total_entries = 0;
      while (off < end) {
        if (!InImage(h.image_size, off, sizeof(IMAGE_BASE_RELOCATION)))
          return fail(L"manualmap: bad reloc block header");
        IMAGE_BASE_RELOCATION blk{};
        std::memcpy(&blk, image + off, sizeof(blk));
        if (blk.SizeOfBlock < sizeof(blk) ||
            (blk.SizeOfBlock % sizeof(WORD)) != 0)
          return fail(L"manualmap: bad reloc block size");
        if (!InImage(h.image_size, off, blk.SizeOfBlock))
          return fail(L"manualmap: reloc block out of image");
        const size_t count = (blk.SizeOfBlock - sizeof(blk)) / sizeof(WORD);
        total_entries += count;
        if (total_entries > kMaxRelocEntries)
          return fail(L"manualmap: too many reloc entries");
        if (blk.VirtualAddress != 0) {
          for (size_t k = 0; k < count; ++k) {
            WORD entry = 0;
            std::memcpy(&entry, image + off + sizeof(blk) + k * sizeof(WORD),
                        sizeof(entry));
            const WORD type = static_cast<WORD>(entry >> 12);
            const WORD item_off = static_cast<WORD>(entry & 0x0FFF);
            const uint64_t target =
                static_cast<uint64_t>(blk.VirtualAddress) + item_off;
            switch (type) {
            case IMAGE_REL_BASED_ABSOLUTE:
              break;
            case IMAGE_REL_BASED_HIGHLOW: {
              if (!InImage(h.image_size, target, sizeof(DWORD)))
                return fail(L"manualmap: HIGHLOW reloc out of image");
              int32_t val = 0;
              std::memcpy(&val, image + target, sizeof(val));
              val += static_cast<int32_t>(delta);
              std::memcpy(image + target, &val, sizeof(val));
              break;
            }
            case IMAGE_REL_BASED_DIR64: {
              if (!InImage(h.image_size, target, sizeof(ULONGLONG)))
                return fail(L"manualmap: DIR64 reloc out of image");
              uint64_t val = 0;
              std::memcpy(&val, image + target, sizeof(val));
              val += static_cast<uint64_t>(delta);
              std::memcpy(image + target, &val, sizeof(val));
              break;
            }
            default:
              return fail(L"manualmap: unsupported reloc type");
            }
          }
        }
        if (blk.SizeOfBlock == 0)
          break;
        off += blk.SizeOfBlock;
      }
    }
  }

  // --- Imports -------------------------------------------------------------
  size_t imported_functions = 0;
  auto resolve_thunks = [&](uint32_t int_rva, uint32_t iat_rva,
                            HMODULE dep) -> bool {
    for (uint32_t idx = 0;; ++idx) {
      if (!InImage(h.image_size,
                   static_cast<uint64_t>(int_rva) +
                       static_cast<uint64_t>(idx) * 8,
                   8) ||
          !InImage(h.image_size,
                   static_cast<uint64_t>(iat_rva) +
                       static_cast<uint64_t>(idx) * 8,
                   8)) {
        SetError(error, L"manualmap: thunk out of image");
        return false;
      }
      uint64_t raw_int = 0, raw_iat_slot = 0;
      std::memcpy(&raw_int, image + int_rva + idx * 8, 8);
      std::memcpy(&raw_iat_slot, image + iat_rva + idx * 8, 8);
      (void)raw_iat_slot;
      if (raw_int == 0)
        break;
      if (++imported_functions > kMaxImportedFunctions) {
        SetError(error, L"manualmap: too many imports");
        return false;
      }
      FARPROC proc = nullptr;
      if ((raw_int & IMAGE_ORDINAL_FLAG64) != 0) {
        const WORD ord = static_cast<WORD>(raw_int & 0xFFFFu);
        proc = GetProcAddress(
            dep, reinterpret_cast<LPCSTR>(static_cast<uintptr_t>(ord)));
      } else {
        const uint32_t name_rva = static_cast<uint32_t>(raw_int);
        if (!InImage(h.image_size, name_rva, sizeof(WORD) + 1)) {
          SetError(error, L"manualmap: import name out of image");
          return false;
        }
        const size_t namelen = BoundedStrlen(
            image, h.image_size, name_rva + sizeof(WORD), kMaxExportName);
        if (namelen == SIZE_MAX) {
          SetError(error, L"manualmap: unterminated import name");
          return false;
        }
        proc = GetProcAddress(
            dep, reinterpret_cast<LPCSTR>(image + name_rva + sizeof(WORD)));
      }
      if (!proc) {
        SetError(error, L"manualmap: GetProcAddress failed");
        return false;
      }
      const uint64_t addr = reinterpret_cast<uint64_t>(proc);
      std::memcpy(image + iat_rva + idx * 8, &addr, 8);
    }
    return true;
  };

  {
    uint32_t import_rva = 0, import_size = 0;
    if (GetDir(h, IMAGE_DIRECTORY_ENTRY_IMPORT, import_rva, import_size)) {
      for (uint32_t d = 0;; ++d) {
        if (d >= kMaxImportDescriptors)
          return fail(L"manualmap: too many import descriptors");
        const uint64_t desc_off =
            static_cast<uint64_t>(import_rva) +
            static_cast<uint64_t>(d) * sizeof(IMAGE_IMPORT_DESCRIPTOR);
        if (!InImage(h.image_size, desc_off, sizeof(IMAGE_IMPORT_DESCRIPTOR)))
          return fail(L"manualmap: import descriptor out of image");
        IMAGE_IMPORT_DESCRIPTOR desc{};
        std::memcpy(&desc, image + desc_off, sizeof(desc));
        if (desc.OriginalFirstThunk == 0 && desc.FirstThunk == 0 &&
            desc.Name == 0 && desc.TimeDateStamp == 0 &&
            desc.ForwarderChain == 0)
          break; // terminator
        if (desc.Name == 0)
          return fail(L"manualmap: import without name");
        const size_t dll_len =
            BoundedStrlen(image, h.image_size, desc.Name, kMaxDllName);
        if (dll_len == SIZE_MAX || dll_len == 0)
          return fail(L"manualmap: bad import dll name");
        char dll_name[kMaxDllName + 1]{};
        std::memcpy(dll_name, image + desc.Name, dll_len);
        HMODULE dep = LoadLibraryA(dll_name); // resolves API sets + forwarders
        if (!dep)
          return fail(L"manualmap: LoadLibraryA dependency failed");
        mod.dependencies.push_back(dep);
        const uint32_t int_rva = desc.OriginalFirstThunk != 0
                                     ? desc.OriginalFirstThunk
                                     : desc.FirstThunk;
        if (desc.FirstThunk == 0 || int_rva == 0)
          return fail(L"manualmap: import without thunks");
        if (!resolve_thunks(int_rva, desc.FirstThunk, dep)) {
          mod.base = image;
          ManualMapUnload(mod);
          image = nullptr;
          out = ManualMapModule{};
          return false; // error already set
        }
      }
    }
  }

  // --- Delay imports (optional directory; same resolution policy) ----------
  {
    uint32_t delay_rva = 0, delay_size = 0;
    if (GetDir(h, IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT, delay_rva, delay_size)) {
      for (uint32_t d = 0;; ++d) {
        if (d >= kMaxDelayDescriptors)
          return fail(L"manualmap: too many delay descriptors");
        const uint64_t desc_off =
            static_cast<uint64_t>(delay_rva) +
            static_cast<uint64_t>(d) * sizeof(ImgDelayDescr);
        if (!InImage(h.image_size, desc_off, sizeof(ImgDelayDescr)))
          return fail(L"manualmap: delay descriptor out of image");
        ImgDelayDescr dd{};
        std::memcpy(&dd, image + desc_off, sizeof(dd));
        if (dd.rvaDLLName == 0 && dd.rvaHmod == 0 && dd.rvaIAT == 0 &&
            dd.rvaINT == 0 && dd.rvaBoundIAT == 0 && dd.rvaUnloadIAT == 0 &&
            dd.dwTimeStamp == 0)
          break; // terminator
        const bool is_rva = (dd.grAttrs & dlattrRva) != 0;
        // VA-form fields were fixed up by the reloc pass above, so they
        // are actual-based (like in a loader-mapped image), not
        // preferred-based.
        const uint64_t mapped = reinterpret_cast<uint64_t>(image);
        auto to_rva = [&](uint32_t v) -> uint32_t {
          if (is_rva)
            return v;
          const uint64_t vv = v;
          if (vv < mapped)
            return 0;
          return static_cast<uint32_t>(vv - mapped);
        };
        const uint32_t name_rva = to_rva(dd.rvaDLLName);
        const uint32_t iat_rva = to_rva(dd.rvaIAT);
        const uint32_t int_rva = to_rva(dd.rvaINT);
        if (name_rva == 0 || iat_rva == 0 || int_rva == 0)
          return fail(L"manualmap: bad delay descriptor");
        const size_t dll_len =
            BoundedStrlen(image, h.image_size, name_rva, kMaxDllName);
        if (dll_len == SIZE_MAX || dll_len == 0)
          return fail(L"manualmap: bad delay dll name");
        char dll_name[kMaxDllName + 1]{};
        std::memcpy(dll_name, image + name_rva, dll_len);
        HMODULE dep = LoadLibraryA(dll_name);
        if (!dep)
          return fail(L"manualmap: delay LoadLibraryA failed");
        mod.dependencies.push_back(dep);
        if (!resolve_thunks(int_rva, iat_rva, dep)) {
          mod.base = image;
          ManualMapUnload(mod);
          image = nullptr;
          out = ManualMapModule{};
          return false;
        }
      }
    }
  }

  // --- Implicit TLS setup (index + template block for this thread) ---------
  // Callbacks run later, after code pages are executable (loader order).
  {
    uint32_t tls_rva = 0, tls_size = 0;
    if (GetDir(h, IMAGE_DIRECTORY_ENTRY_TLS, tls_rva, tls_size)) {
      if (tls_size < sizeof(IMAGE_TLS_DIRECTORY64))
        return fail(L"manualmap: truncated TLS directory");
      if (!InImage(h.image_size, tls_rva, sizeof(IMAGE_TLS_DIRECTORY64)))
        return fail(L"manualmap: TLS directory out of image");
      IMAGE_TLS_DIRECTORY64 tls{};
      std::memcpy(&tls, image + tls_rva, sizeof(tls));
      // Relocs above already fixed these VAs up to the mapped base.
      const uint64_t mapped = reinterpret_cast<uint64_t>(image);
      auto va_to_rva = [&](ULONGLONG va) -> uint64_t {
        if (va < mapped)
          return UINT64_MAX;
        return va - mapped;
      };
      // Template data [Start, End) + zero fill.
      const uint64_t start_rva = va_to_rva(tls.StartAddressOfRawData);
      const uint64_t end_rva = va_to_rva(tls.EndAddressOfRawData);
      if (start_rva == UINT64_MAX || end_rva == UINT64_MAX ||
          end_rva < start_rva)
        return fail(L"manualmap: bad TLS template range");
      const uint64_t raw_len = end_rva - start_rva;
      if (raw_len > kMaxTlsTemplate ||
          static_cast<uint64_t>(tls.SizeOfZeroFill) > kMaxTlsZeroFill)
        return fail(L"manualmap: TLS block too large");
      if (raw_len > 0 && !InImage(h.image_size, start_rva, raw_len))
        return fail(L"manualmap: TLS template out of image");
      if (tls.AddressOfIndex == 0)
        return fail(L"manualmap: TLS without index slot");
      const uint64_t index_rva = va_to_rva(tls.AddressOfIndex);
      if (index_rva == UINT64_MAX ||
          !InImage(h.image_size, index_rva, sizeof(DWORD)))
        return fail(L"manualmap: TLS index slot out of image");

      const uint64_t total =
          raw_len + static_cast<uint64_t>(tls.SizeOfZeroFill);
      if (total > 0) {
        DWORD index = TlsAlloc();
        if (index == TLS_OUT_OF_INDEXES)
          return fail(L"manualmap: TlsAlloc failed");
        mod.tls_index = index;
        mod.tls_index_allocated = true;
        mod.tls_index_rva = static_cast<uint32_t>(index_rva);
        void *block = VirtualAlloc(nullptr, static_cast<SIZE_T>(total),
                                   MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        if (!block)
          return fail(L"manualmap: TLS block alloc failed");
        mod.tls_block = block;
        if (raw_len > 0)
          std::memcpy(block, image + start_rva, static_cast<size_t>(raw_len));
        if (!TlsSetValue(index, block))
          return fail(L"manualmap: TlsSetValue failed");
        std::memcpy(image + index_rva, &index, sizeof(index));
      }
      // Snapshot callback RVAs (validate now, call after protect).
      if (tls.AddressOfCallBacks != 0) {
        const uint64_t cb_rva = va_to_rva(tls.AddressOfCallBacks);
        if (cb_rva == UINT64_MAX)
          return fail(L"manualmap: bad TLS callback table");
        for (uint32_t i = 0; i < kMaxTlsCallbacks; ++i) {
          const uint64_t slot = cb_rva + static_cast<uint64_t>(i) * 8;
          if (!InImage(h.image_size, slot, 8))
            return fail(L"manualmap: TLS callback table out of image");
          uint64_t cb_va = 0;
          std::memcpy(&cb_va, image + slot, 8);
          if (cb_va == 0)
            break;
          if (cb_va < mapped)
            return fail(L"manualmap: bad TLS callback");
          const uint64_t fn_rva = cb_va - mapped;
          if (!InImage(h.image_size, fn_rva, 1))
            return fail(L"manualmap: TLS callback out of image");
          if (i + 1 >= kMaxTlsCallbacks && cb_va != 0)
            return fail(L"manualmap: too many TLS callbacks");
          mod.tls_callbacks.push_back(image + fn_rva);
        }
      }
    }
  }

  // --- Final section protections, then executable --------------------------
  // NOTE: `file` stays alive until the export lookup below: GetDir reads
  // the directory array from the file buffer. Snapshot section headers now
  // (used by the protection loop); the file is released before the wipe.
  std::vector<IMAGE_SECTION_HEADER> sections(h.section_count);
  for (uint32_t i = 0; i < h.section_count; ++i)
    std::memcpy(&sections[i], &h.sections[i], sizeof(sections[i]));
  for (uint32_t i = 0; i < h.section_count; ++i) {
    const IMAGE_SECTION_HEADER &sec = sections[i];
    const uint64_t commit = sec.Misc.VirtualSize > sec.SizeOfRawData
                                ? sec.Misc.VirtualSize
                                : sec.SizeOfRawData;
    if (commit == 0)
      continue;
    SYSTEM_INFO si{};
    GetSystemInfo(&si);
    const size_t page = si.dwPageSize ? si.dwPageSize : 4096;
    uint64_t prot_len = (commit + page - 1) & ~(uint64_t)(page - 1);
    if (sec.VirtualAddress + prot_len < sec.VirtualAddress ||
        sec.VirtualAddress + prot_len > h.image_size)
      prot_len = h.image_size - sec.VirtualAddress;
    if (prot_len == 0)
      continue;
    DWORD old = 0;
    VirtualProtect(image + sec.VirtualAddress, static_cast<SIZE_T>(prot_len),
                   SectionProtect(sec.Characteristics), &old);
  }
  FlushInstructionCache(GetCurrentProcess(), image, h.image_size);

  // --- Exception table (before any mapped code runs) ------------------------
  {
    uint32_t ex_rva = 0, ex_size = 0;
    if (GetDir(h, IMAGE_DIRECTORY_ENTRY_EXCEPTION, ex_rva, ex_size)) {
      if (ex_size == 0 || ex_size % sizeof(RUNTIME_FUNCTION) != 0)
        return fail(L"manualmap: bad exception table size");
      if (!InImage(h.image_size, ex_rva, ex_size))
        return fail(L"manualmap: exception table out of image");
      const DWORD count =
          static_cast<DWORD>(ex_size / sizeof(RUNTIME_FUNCTION));
      if (!RtlAddFunctionTable(
              reinterpret_cast<PRUNTIME_FUNCTION>(image + ex_rva), count,
              reinterpret_cast<DWORD64>(image)))
        return fail(L"manualmap: RtlAddFunctionTable failed");
      mod.func_table = image + ex_rva;
    }
  }

  // --- TLS callbacks (DLL_PROCESS_ATTACH), loader order ---------------------
  for (void *cb : mod.tls_callbacks) {
    if (!CallTlsCallbackSEH(cb, image, DLL_PROCESS_ATTACH))
      return fail(L"manualmap: TLS callback failed");
  }
  if (!mod.tls_callbacks.empty())
    mod.tls_attached = true;

  // --- DllMain (CRT `_DllMainCRTStartup` for /MD DLLs) ----------------------
  if (h.entry_rva != 0) {
    mod.dll_main = reinterpret_cast<DllMainFn>(image + h.entry_rva);
    BOOL result = FALSE;
    if (!CallDllMainSEH(mod.dll_main, reinterpret_cast<HMODULE>(image),
                        DLL_PROCESS_ATTACH, nullptr, result))
      return fail(L"manualmap: DllMain raised");
    if (!result)
      return fail(L"manualmap: DllMain returned FALSE");
    mod.dllmain_attached = true;
  }

  // --- Export lookup for DotaPluginEntry (no GetProcAddress) ----------------
  {
    uint32_t exp_rva = 0, exp_size = 0;
    if (!GetDir(h, IMAGE_DIRECTORY_ENTRY_EXPORT, exp_rva, exp_size))
      return fail(L"manualmap: no export table");
    if (exp_size < sizeof(IMAGE_EXPORT_DIRECTORY))
      return fail(L"manualmap: truncated export table");
    IMAGE_EXPORT_DIRECTORY exp{};
    std::memcpy(&exp, image + exp_rva, sizeof(exp));
    if (exp.NumberOfNames == 0 || exp.NumberOfNames > kPluginExportNameMaxScan)
      return fail(L"manualmap: bad export name count");
    if (exp.NumberOfFunctions == 0 ||
        exp.NumberOfFunctions > kPluginExportNameMaxScan)
      return fail(L"manualmap: bad export function count");
    if (!InImage(h.image_size, exp.AddressOfFunctions,
                 static_cast<uint64_t>(exp.NumberOfFunctions) * 4) ||
        !InImage(h.image_size, exp.AddressOfNames,
                 static_cast<uint64_t>(exp.NumberOfNames) * 4) ||
        !InImage(h.image_size, exp.AddressOfNameOrdinals,
                 static_cast<uint64_t>(exp.NumberOfNames) * 2))
      return fail(L"manualmap: export arrays out of image");

    constexpr char kEntryName[] = "DotaPluginEntry";
    // SAM-160: the optional group manifest (data export, never called).
    constexpr char kRequiresName[] = "DotaPluginAbiRequires";
    // SAM-178 (plan_v3 K-15): optional mode/name manifest (data exports,
    // never called; same contract as the LoadLibrary path).
    constexpr char kModesName[] = "DotaPluginModes";
    constexpr char kPluginName[] = "DotaPluginName";
    EntryFn found = nullptr;
    const char *abi_requires = nullptr;
    uint32_t modes_val = ::fn::kModeAny;
    bool modes_done = false;
    const char *plugin_name = nullptr;
    bool name_done = false;
    // SAM-204: звенья конвейера (опциональный экспорт DotaPluginOrderLinks,
    // data export, never called; тот же контракт, что у LoadLibrary-пути).
    // Каноническое имя — из dota::coff, без локального дубликата.
    const char *order_links = nullptr;
    bool links_done = false;
    // SAM-230: издание API (опциональный экспорт DotaPluginEdition, uint32
    // LE data export, never called; тот же контракт). Каноническое имя —
    // из dota::coff, без локального дубликата.
    uint32_t edition_val = 0;
    bool edition_done = false;
    for (DWORD i = 0; i < exp.NumberOfNames; ++i) {
      DWORD name_rva = 0;
      std::memcpy(&name_rva, image + exp.AddressOfNames + i * 4, 4);
      // Each name gets its own NUL bound: the manifest name is longer than
      // the entry name and would fail the entry bound (no NUL in it).
      const size_t entry_len =
          BoundedStrlen(image, h.image_size, name_rva, sizeof(kEntryName));
      const size_t req_len = BoundedStrlen(image, h.image_size, name_rva,
                                           sizeof(kRequiresName));
      const size_t modes_len = BoundedStrlen(image, h.image_size, name_rva,
                                             sizeof(kModesName));
      const size_t pname_len = BoundedStrlen(image, h.image_size, name_rva,
                                             sizeof(kPluginName));
      const size_t links_len = BoundedStrlen(
          image, h.image_size, name_rva,
          sizeof(dota::coff::kManifestOrderLinksSymbol));
      const size_t edition_len = BoundedStrlen(
          image, h.image_size, name_rva,
          sizeof(dota::coff::kManifestEditionSymbol));
      if (entry_len == SIZE_MAX && req_len == SIZE_MAX &&
          modes_len == SIZE_MAX && pname_len == SIZE_MAX &&
          links_len == SIZE_MAX && edition_len == SIZE_MAX)
        continue;
      const bool is_entry =
          entry_len != SIZE_MAX &&
          std::memcmp(image + name_rva, kEntryName, sizeof(kEntryName)) == 0;
      const bool is_requires =
          !is_entry && req_len != SIZE_MAX &&
          std::memcmp(image + name_rva, kRequiresName,
                      sizeof(kRequiresName)) == 0;
      const bool is_modes =
          !is_entry && !is_requires && modes_len != SIZE_MAX &&
          std::memcmp(image + name_rva, kModesName, sizeof(kModesName)) == 0;
      const bool is_pname =
          !is_entry && !is_requires && !is_modes && pname_len != SIZE_MAX &&
          std::memcmp(image + name_rva, kPluginName, sizeof(kPluginName)) == 0;
      const bool is_links =
          !is_entry && !is_requires && !is_modes && !is_pname &&
          links_len != SIZE_MAX &&
          std::memcmp(image + name_rva, dota::coff::kManifestOrderLinksSymbol,
                      sizeof(dota::coff::kManifestOrderLinksSymbol)) == 0;
      const bool is_edition =
          !is_entry && !is_requires && !is_modes && !is_pname && !is_links &&
          edition_len != SIZE_MAX &&
          std::memcmp(image + name_rva, dota::coff::kManifestEditionSymbol,
                      sizeof(dota::coff::kManifestEditionSymbol)) == 0;
      if (!is_entry && !is_requires && !is_modes && !is_pname && !is_links &&
          !is_edition)
        continue;
      WORD ordinal = 0;
      std::memcpy(&ordinal, image + exp.AddressOfNameOrdinals + i * 2, 2);
      if (ordinal >= exp.NumberOfFunctions) {
        if (!is_entry)
          continue; // corrupt optional manifest entry: treat as absent
        return fail(L"manualmap: export ordinal out of range");
      }
      DWORD func_rva = 0;
      std::memcpy(&func_rva, image + exp.AddressOfFunctions + ordinal * 4, 4);
      if (func_rva == 0) {
        if (!is_entry)
          continue;
        return fail(L"manualmap: empty export entry");
      }
      // Forwarded export (points inside the export dir): unsupported.
      if (func_rva >= exp_rva && func_rva < exp_rva + exp_size) {
        if (!is_entry)
          continue;
        return fail(L"manualmap: forwarded DotaPluginEntry unsupported");
      }
      if (!InImage(h.image_size, func_rva, 1)) {
        if (!is_entry)
          continue;
        return fail(L"manualmap: export target out of image");
      }
      if (is_entry) {
        found = reinterpret_cast<EntryFn>(image + func_rva);
      } else if (is_requires) {
        abi_requires = reinterpret_cast<const char *>(image + func_rva);
      } else if (is_modes) {
        // uint32 LE data export: out-of-image tail reads as absent, not
        // as a truncated mask (a half-present mask must not gate modes).
        if (InImage(h.image_size, func_rva, sizeof(uint32_t))) {
          std::memcpy(&modes_val, image + func_rva, sizeof(modes_val));
          modes_done = true;
        }
      } else if (is_pname) {
        plugin_name = reinterpret_cast<const char *>(image + func_rva);
        name_done = true;
      } else if (is_links) {
        order_links = reinterpret_cast<const char *>(image + func_rva);
        links_done = true;
      } else {
        // uint32 LE data export: out-of-image tail reads as absent, not
        // as a truncated edition (same shape as modes above).
        if (InImage(h.image_size, func_rva, sizeof(uint32_t))) {
          std::memcpy(&edition_val, image + func_rva, sizeof(edition_val));
          edition_done = true;
        }
      }
      if (found && abi_requires && modes_done && name_done && links_done &&
          edition_done)
        break;
    }
    if (!found)
      return fail(L"manualmap: DotaPluginEntry not exported");
    mod.entry = found;
    mod.abi_requires = abi_requires;
    mod.manifest_modes = modes_done ? modes_val : ::fn::kModeAny;
    mod.manifest_edition = edition_done ? edition_val : 0;
    mod.manifest_edition_found = edition_done;
    // Name export is a bounded NUL-terminated string like the LoadLibrary
    // path (AbiRequiresImageView bounds it to the image); garbage names
    // fall back to empty (ps then shows the file stem).
    if (name_done && plugin_name != nullptr) {
      const size_t n = BoundedStrlen(
          reinterpret_cast<const uint8_t *>(plugin_name), h.image_size,
          static_cast<uint64_t>(plugin_name - reinterpret_cast<const char *>(image)),
          256);
      bool ok = n != SIZE_MAX && n != 0;
      for (size_t k = 0; ok && k < n; ++k) {
        const char c = plugin_name[k];
        const bool word = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                          (c >= '0' && c <= '9') || c == '_' || c == '.' ||
                          c == '-' || c == '+';
        if (!word)
          ok = false;
      }
      if (ok)
        mod.manifest_name.assign(plugin_name, n);
    }
    // SAM-204: звенья конвейера — ограниченная NUL-строка, как имя выше.
    // Единый гейт M-18 с COFF/DLL-путями: битый текст, звено без прав или
    // цикл — отказ загрузки до OnLoad. Manual-map получает полную таблицу
    // без фильтрации, поэтому эффективный грант — все известные права
    // (kCapKnownMask); EngineGuard при этом всё равно только хосту.
    if (links_done && order_links != nullptr) {
      const size_t n = BoundedStrlen(
          image, h.image_size,
          static_cast<uint64_t>(order_links -
                                reinterpret_cast<const char *>(image)),
          1024);
      if (n != SIZE_MAX && n != 0) {
        const std::string_view v(order_links, n);
        if (dota::coff::ValidateManifestOrderLinks(v) != nullptr)
          return fail(L"manualmap: bad DotaPluginOrderLinks manifest");
        mod.manifest_order_links.assign(v.data(), v.size());
        const dota::order_pipe::ManifestLinksVerdict gate =
            dota::order_pipe::CheckManifestLinks<dota::order_pipe::OrderCtx>(
                mod.manifest_order_links, dota::coff::kCapKnownMask,
                /*is_host=*/false);
        if (gate.error != nullptr)
          return fail(L"manualmap: bad DotaPluginOrderLinks manifest");
      } else if (n == SIZE_MAX) {
        return fail(L"manualmap: bad DotaPluginOrderLinks manifest");
      }
    }
  }

  // --- Optional header wipe (DOS + NT headers; entry already resolved) -----
  file.clear();
  file.shrink_to_fit();
  // Recomputed from the mapped image: DOS header is intact here.
  {
    IMAGE_DOS_HEADER mapped_dos{};
    std::memcpy(&mapped_dos, image, sizeof(mapped_dos));
    if (mapped_dos.e_magic == IMAGE_DOS_SIGNATURE && mapped_dos.e_lfanew > 0) {
      IMAGE_OPTIONAL_HEADER64 mapped_opt{};
      const size_t opt_off = static_cast<size_t>(mapped_dos.e_lfanew) +
                             sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER);
      if (InImage(h.image_size, opt_off, sizeof(mapped_opt))) {
        std::memcpy(&mapped_opt, image + opt_off, sizeof(mapped_opt));
        if (mapped_opt.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
          const size_t wipe = opt_off + sizeof(mapped_opt);
          if (wipe <= h.image_size && wipe <= h.headers_size) {
            DWORD old = 0;
            if (VirtualProtect(image, wipe, PAGE_READWRITE, &old)) {
              std::memset(image, 0, wipe);
              DWORD tmp = 0;
              VirtualProtect(image, wipe, PAGE_READONLY, &tmp);
            }
          }
        }
      }
    }
  }

  mod.path = path;
  out = std::move(mod);
  image = nullptr; // owned by out now
  return true;
}

void ManualMapUnload(ManualMapModule &mod) {
  if (mod.base) {
    if (mod.tls_attached) {
      for (size_t i = mod.tls_callbacks.size(); i-- > 0;) {
        CallTlsCallbackSEH(mod.tls_callbacks[i], mod.base, DLL_PROCESS_DETACH);
      }
    }
    if (mod.dllmain_attached && mod.dll_main) {
      BOOL result = FALSE;
      CallDllMainSEH(mod.dll_main, reinterpret_cast<HMODULE>(mod.base),
                     DLL_PROCESS_DETACH, nullptr, result);
    }
    if (mod.func_table) {
      RtlDeleteFunctionTable(
          reinterpret_cast<PRUNTIME_FUNCTION>(mod.func_table));
    }
    if (mod.image_size != 0) {
      const auto base = reinterpret_cast<uintptr_t>(mod.base);
      host::GetEventBus().UnsubscribeInRange(base, base + mod.image_size);
    }
  }
  if (mod.tls_index_allocated) {
    // Only release the index while this thread still owns the emulated block.
    // If ntdll handed the same index to a module it loaded, the slot (and the
    // index) belong to that module now: touching them would corrupt its TLS.
    if (TlsGetValue(mod.tls_index) == mod.tls_block) {
      TlsSetValue(mod.tls_index, nullptr);
      TlsFree(mod.tls_index);
    }
  }
  if (mod.tls_block) {
    VirtualFree(mod.tls_block, 0, MEM_RELEASE);
  }
  if (mod.base) {
    VirtualFree(mod.base, 0, MEM_RELEASE);
  }
  for (HMODULE dep : mod.dependencies) {
    if (dep)
      FreeLibrary(dep);
  }
  mod = ManualMapModule{};
}

bool ManualMapEnsureTls(ManualMapModule &mod) noexcept {
  if (!mod.tls_index_allocated || !mod.tls_block || !mod.base ||
      mod.tls_index_rva == 0)
    return true; // module carries no implicit TLS
  if (TlsGetValue(mod.tls_index) == mod.tls_block)
    return true; // this thread still owns the emulated block

  // ntdll handed the very index we took to a module it loaded (its
  // implicit-TLS index space is independent of the TlsAlloc bitmap), so
  // ThreadLocalStoragePointer[index] now holds that module's block. Reusing the
  // index would make every __declspec(thread) access inside the mapped image
  // resolve into foreign TLS and write past it. Leave that slot to its owner
  // and migrate the image to a freshly allocated index.
  DWORD fresh = TlsAlloc();
  if (fresh == TLS_OUT_OF_INDEXES)
    return false;
  if (!TlsSetValue(fresh, mod.tls_block)) {
    TlsFree(fresh);
    return false;
  }
  std::memcpy(static_cast<uint8_t *>(mod.base) + mod.tls_index_rva, &fresh,
              sizeof(fresh));
  mod.tls_index = fresh;
  OutputDebugStringA(
      "[Fentanyl] manualmap: implicit-TLS index reused by the loader; "
      "migrated the mapped image to a fresh slot\n");
  return true;
}

// --- ModuleManager integration -----------------------------------------------

bool ModuleManager::LoadPluginManual(const std::wstring &path) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  ManualMapModule mod{};
  if (!ManualMapLoad(path, host_impl::GetHostApiTable(), mod, nullptr))
    return false;
  dota::PluginCallbacks cb{};
  ManualMapEnsureTls(mod);
  // SAM-178 fix: attribute this load's service registrations to a real
  // per-load owner (see ManualServiceOwnerScope); without Commit the
  // destructor rolls back a failed load like the LoadLibrary path does.
  ManualServiceOwnerScope manual_services(NextManualServiceOwner(path));
  if (!CallEntrySEH(mod.entry, host_impl::GetHostApiTable(), &cb)) {
    ManualMapUnload(mod);
    return false;
  }
  if (!cb.instance) {
    // Same policy as the COFF/DLL paths: never call OnLoad/OnUnload with a
    // null instance and never run mismatched ABI callbacks.
    ManualMapUnload(mod);
    return false;
  }
  {
    // SAM-178 (plan_v3 K-15): режимы manual-map модуля (опциональный экспорт
    // DotaPluginModes, как в LoadLibrary-пути). Проверяются ДО OnLoad: код
    // плагина с битым манифестом не выполняется.
    const char *bad = dota::coff::ValidateManifestModes(mod.manifest_modes);
    if (bad != nullptr) {
      host::SetLastErrorStr(bad);
      ManualMapUnload(mod);
      return false;
    }
    // SAM-230 (plan_v3 V-03): издание manual-map модуля (опциональный
    // экспорт DotaPluginEdition, как в LoadLibrary-пути). Legacy без
    // экспорта грузится как раньше; чужое издание — отказ ДО OnLoad
    // с командой миграции.
    const std::string edition_refuse = host::EditionGateCheck(
        mod.manifest_edition_found, mod.manifest_edition);
    if (!edition_refuse.empty()) {
      host::SetLastErrorStr(edition_refuse);
      ManualMapUnload(mod);
      return false;
    }
  }
  {
    // SAM-160: единый гейт DecideTableLoad; отказ виден и в LastError,
    // а не только в отладчике.
    const std::string_view req_text = host::AbiRequiresImageView(
        mod.abi_requires, mod.base, mod.image_size);
    const std::string refuse =
        host::AbiGateCheck(cb.api_version, cb.api_pin, req_text);
    if (!refuse.empty()) {
      if (cb.OnUnload)
        CallOnUnloadSEH(cb.OnUnload, cb.instance);
      host::SetLastErrorStr(refuse);
      OutputDebugStringA(("[Fentanyl] " + refuse + "\n").c_str());
      ManualMapUnload(mod);
      return false;
    }
  }
  if (cb.OnLoad && !CallOnLoadSEH(cb.OnLoad, cb.instance)) {
    if (cb.OnUnload)
      CallOnUnloadSEH(cb.OnUnload, cb.instance);
    ManualMapUnload(mod);
    return false;
  }
  mod.callbacks = cb;
  mod.path = path;
  mod.service_owner = manual_services.owner;
  manual_services.Commit();
  manual_modules_.push_back(std::move(mod));
  // A mode-mismatched manual module is filtered from birth (Publish gate):
  // the fast-path hint must see it without waiting for a mode switch.
  any_suspended_hint_.store(ComputeAnySuspendedLocked(),
                            std::memory_order_relaxed);
  return true;
}

void ModuleManager::UnloadManualLocked() {
  for (auto &m : manual_modules_) {
    if (m.callbacks.OnUnload) {
      ManualMapEnsureTls(m);
      CallOnUnloadSEH(m.callbacks.OnUnload, m.callbacks.instance);
    }
    // SAM-178 fix: the load's services die with it (same as the LoadLibrary
    // path in UnloadAll); otherwise an owner-0 entry outlives the image and
    // blocks every later registration of the same id (Suite 159f).
    if (m.service_owner != 0) {
      KernelObjects().RevokeOwner(m.service_owner);
      Service_UnregisterByOwner(m.service_owner);
    }
    ManualMapUnload(m);
  }
  manual_modules_.clear();
}

// Re-assert the emulated implicit-TLS block of every manually mapped module for
// the calling thread. Called from the outermost host->plugin dispatch guard,
// i.e. right before mapped code can run, so a loader-assigned index collision
// is repaired before the plugin touches its __declspec(thread) variables.
void ModuleManager::EnsureManualMapTls() noexcept {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (auto &m : manual_modules_)
    (void)ManualMapEnsureTls(m);
}

} // namespace host
