/**
 * fenv-schema worker — MSVC x64 RTTI scanner (implementation)
 *
 * Three discovery passes over the mapped image:
 *   1. TypeDescriptor names (".?AV"/".?AU" prefixes) -> RVA-to-name map;
 *   2. CompleteObjectLocators with a matching self RVA and a known descriptor;
 *   3. ClassHierarchyDescriptor -> base class array -> parent chain.
 * A fourth pass matches COL pointers in .rdata to locate primary vtables.
 */
#include "rtti_scan.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <algorithm>
#include <cstring>
#include <unordered_map>
#include <unordered_set>

#include "seh_memory.hpp"
#include "worker_log.hpp"

namespace fenv::worker {
namespace {

#pragma pack(push, 1)
struct RttiCompleteObjectLocator {
  std::uint32_t signature; // 1 on x64
  std::uint32_t offset;    // offset of this vtable in the class
  std::uint32_t cd_offset;
  std::int32_t type_desc_rva;
  std::int32_t class_hierarchy_rva;
  std::int32_t self_rva;
};

struct RttiClassHierarchyDescriptor {
  std::uint32_t signature;
  std::uint32_t attributes;
  std::uint32_t num_base_classes;
  std::int32_t base_class_array_rva;
};

struct RttiBaseClassDescriptor {
  std::int32_t type_desc_rva;
  std::uint32_t num_contained_bases;
  std::int32_t mdisp;
  std::int32_t pdisp;
  std::int32_t vdisp;
  std::uint32_t attributes;
  std::int32_t class_hierarchy_rva;
};
#pragma pack(pop)

constexpr std::size_t kMaxNameLength = 256;
constexpr std::uint32_t kMaxVtableEntries = 512;

// Bounded ".?AV...@@" scan. Returns the number of characters before "@@" or 0.
std::size_t FindNameTerminator(const char *text, std::size_t limit) {
  for (std::size_t i = 0; i + 1 < limit; ++i) {
    if (text[i] == '@' && text[i + 1] == '@')
      return i;
  }
  return 0;
}

} // namespace

std::string DemangleRttiNameBounded(const char *mangled,
                                    std::size_t available) {
  if (mangled == nullptr || available < 5)
    return {};
  if (mangled[0] != '.' || mangled[1] != '?' || mangled[2] != 'A' ||
      (mangled[3] != 'V' && mangled[3] != 'U')) {
    return {};
  }
  const char *start = mangled + 4;
  const std::size_t limit = std::min(kMaxNameLength, available - 4);
  const std::size_t length = FindNameTerminator(start, limit);
  if (length == 0)
    return {};
  for (std::size_t i = 0; i < length; ++i) {
    const char c = start[i];
    if (c < 0x20 || c > 0x7E)
      return {};
  }
  return std::string(start, length);
}

std::string DemangleRttiName(const char *mangled) {
  // `available` is an upper bound: FindNameTerminator stops at "@@" long before
  // the cap, so a NUL-terminated descriptor is never read past its terminator.
  return DemangleRttiNameBounded(mangled, kMaxNameLength + 4);
}

std::vector<RttiClass> ScanRttiModule(std::uintptr_t base, std::size_t size) {
  std::vector<RttiClass> result;
  if (base < kMinValidAddress || size < 0x1000)
    return result;

  // Validate the PE headers before interpreting any RVA.
  IMAGE_DOS_HEADER dos = {};
  if (!ReadBytes(base, &dos, sizeof(dos)))
    return result;
  if (dos.e_magic != IMAGE_DOS_SIGNATURE)
    return result;
  if (dos.e_lfanew <= 0 ||
      static_cast<std::size_t>(dos.e_lfanew) + sizeof(IMAGE_NT_HEADERS64) >
          size) {
    return result;
  }

  IMAGE_NT_HEADERS64 nt = {};
  if (!ReadBytes(base + static_cast<std::uintptr_t>(dos.e_lfanew), &nt,
                 sizeof(nt))) {
    return result;
  }
  if (nt.Signature != IMAGE_NT_SIGNATURE ||
      nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
    return result;
  }

  const std::uint8_t *image = reinterpret_cast<const std::uint8_t *>(base);

  // -------------------------------------------------------------------------
  // Pass 1: TypeDescriptors.
  //   +0x00 vtable pointer, +0x08 spare, +0x10 name (".?AV..." / ".?AU...")
  // -------------------------------------------------------------------------
  std::unordered_map<std::int32_t, std::string> rva_to_name;

  for (std::size_t i = 0x10; i + 20 < size; ++i) {
    if (image[i] != '.' || image[i + 1] != '?' || image[i + 2] != 'A' ||
        (image[i + 3] != 'V' && image[i + 3] != 'U')) {
      continue;
    }

    const char *name = reinterpret_cast<const char *>(image + i);
    const std::size_t limit = std::min<std::size_t>(kMaxNameLength, size - i);
    std::string clean = DemangleRttiNameBounded(name, limit);
    if (clean.empty())
      continue;

    rva_to_name[static_cast<std::int32_t>(i - 0x10)] = std::move(clean);
  }

  LogLine("rtti: pass 1 found %d type descriptors",
          static_cast<int>(rva_to_name.size()));
  if (rva_to_name.empty())
    return result;

  // -------------------------------------------------------------------------
  // Pass 2: CompleteObjectLocators.
  // -------------------------------------------------------------------------
  struct ColEntry {
    std::string class_name;
    std::int32_t hierarchy_rva = 0;
    std::int32_t self_rva = 0;
  };
  std::vector<ColEntry> cols;

  for (std::size_t i = 0; i + sizeof(RttiCompleteObjectLocator) <= size;
       i += 4) {
    const auto *col =
        reinterpret_cast<const RttiCompleteObjectLocator *>(image + i);
    if (col->signature != 1)
      continue;
    if (col->self_rva != static_cast<std::int32_t>(i))
      continue;

    const auto it = rva_to_name.find(col->type_desc_rva);
    if (it == rva_to_name.end())
      continue;

    cols.push_back(ColEntry{it->second, col->class_hierarchy_rva,
                            static_cast<std::int32_t>(i)});
  }

  LogLine("rtti: pass 2 found %d complete object locators",
          static_cast<int>(cols.size()));
  if (cols.empty())
    return result;

  // -------------------------------------------------------------------------
  // Pass 3: hierarchy chain.
  // -------------------------------------------------------------------------
  std::unordered_map<std::string, RttiClass> classes;
  for (const ColEntry &col : cols) {
    if (classes.count(col.class_name) != 0)
      continue;

    if (col.hierarchy_rva < 0 || static_cast<std::size_t>(col.hierarchy_rva) +
                                         sizeof(RttiClassHierarchyDescriptor) >
                                     size) {
      continue;
    }

    RttiClassHierarchyDescriptor hierarchy = {};
    std::memcpy(&hierarchy, image + col.hierarchy_rva, sizeof(hierarchy));
    if (hierarchy.num_base_classes == 0 || hierarchy.num_base_classes > 64)
      continue;

    const std::int32_t base_array_rva = hierarchy.base_class_array_rva;
    if (base_array_rva < 0 ||
        static_cast<std::size_t>(base_array_rva) +
                hierarchy.num_base_classes * sizeof(std::int32_t) >
            size) {
      continue;
    }

    const std::int32_t *base_array =
        reinterpret_cast<const std::int32_t *>(image + base_array_rva);

    RttiClass info;
    info.name = col.class_name;
    for (std::uint32_t index = 0; index < hierarchy.num_base_classes; ++index) {
      const std::int32_t descriptor_rva = base_array[index];
      if (descriptor_rva < 0 || static_cast<std::size_t>(descriptor_rva) +
                                        sizeof(RttiBaseClassDescriptor) >
                                    size) {
        continue;
      }

      RttiBaseClassDescriptor descriptor = {};
      std::memcpy(&descriptor, image + descriptor_rva, sizeof(descriptor));

      const auto name_it = rva_to_name.find(descriptor.type_desc_rva);
      if (name_it == rva_to_name.end())
        continue;

      info.chain.push_back(name_it->second);
      if (index == 1)
        info.parent = name_it->second;
    }

    classes.emplace(info.name, std::move(info));
  }

  LogLine("rtti: pass 3 built inheritance for %d classes",
          static_cast<int>(classes.size()));
  if (classes.empty())
    return result;

  // -------------------------------------------------------------------------
  // Pass 4: locate primary vtables through COL pointers in .rdata.
  // -------------------------------------------------------------------------
  std::uintptr_t text_start = 0;
  std::uintptr_t text_end = 0;
  std::uintptr_t rdata_start = 0;
  std::uintptr_t rdata_end = 0;

  {
    const std::uintptr_t sections_offset =
        static_cast<std::uintptr_t>(dos.e_lfanew) +
        offsetof(IMAGE_NT_HEADERS64, OptionalHeader) +
        nt.FileHeader.SizeOfOptionalHeader;
    const std::size_t section_bytes =
        static_cast<std::size_t>(nt.FileHeader.NumberOfSections) *
        sizeof(IMAGE_SECTION_HEADER);
    if (sections_offset + section_bytes > size) {
      LogLine("rtti: section table exceeds the image, vtable pass skipped");
    } else {
      for (WORD index = 0; index < nt.FileHeader.NumberOfSections; ++index) {
        IMAGE_SECTION_HEADER section = {};
        const std::uintptr_t section_address =
            sections_offset + index * sizeof(IMAGE_SECTION_HEADER);
        if (!ReadBytes(base + section_address, &section, sizeof(section)))
          break;
        // A section header is attacker-controlled input: clamp its VA/Size to
        // the module so the unguarded .rdata scan below can never leave the
        // image. VirtualSize routinely exceeds SizeOfRawData, so only the
        // module bound is meaningful here.
        const std::uintptr_t section_va = section.VirtualAddress;
        if (section_va >= size) {
          LogLine("rtti: section %u starts past the image, skipped",
                  static_cast<unsigned>(index));
          continue;
        }
        std::uintptr_t section_size = section.Misc.VirtualSize;
        if (section_size == 0) {
          continue;
        }
        if (section_size > size - section_va) {
          section_size = size - section_va;
        }
        const std::uintptr_t section_start = base + section_va;
        if (std::memcmp(section.Name, ".text", 5) == 0) {
          text_start = section_start;
          text_end = section_start + section_size;
        } else if (std::memcmp(section.Name, ".rdata", 6) == 0) {
          rdata_start = section_start;
          rdata_end = section_start + section_size;
        }
      }
    }
  }

  if (text_start == 0 || rdata_start == 0) {
    LogLine("rtti: no .text/.rdata, vtable pass skipped");
    result.reserve(classes.size());
    for (auto &entry : classes)
      result.push_back(std::move(entry.second));
    std::sort(
        result.begin(), result.end(),
        [](const RttiClass &a, const RttiClass &b) { return a.name < b.name; });
    return result;
  }

  struct ColAddressEntry {
    std::string class_name;
    std::uintptr_t address = 0;
  };
  std::vector<ColAddressEntry> col_addresses;
  std::unordered_map<std::uintptr_t, std::size_t> col_lookup;

  for (std::size_t i = 0; i + sizeof(RttiCompleteObjectLocator) <= size;
       i += 4) {
    const auto *col =
        reinterpret_cast<const RttiCompleteObjectLocator *>(image + i);
    if (col->signature != 1)
      continue;
    if (col->self_rva != static_cast<std::int32_t>(i))
      continue;
    if (col->offset != 0)
      continue; // primary vtable only

    const auto it = rva_to_name.find(col->type_desc_rva);
    if (it == rva_to_name.end())
      continue;

    col_lookup[base + i] = col_addresses.size();
    col_addresses.push_back(ColAddressEntry{it->second, base + i});
  }

  int vtables = 0;
  for (std::uintptr_t address = rdata_start; address + 8 <= rdata_end;
       address += 8) {
    const std::uintptr_t value =
        *reinterpret_cast<const std::uintptr_t *>(address);

    const auto it = col_lookup.find(value);
    if (it == col_lookup.end())
      continue;

    const std::string &class_name = col_addresses[it->second].class_name;
    const auto class_it = classes.find(class_name);
    if (class_it == classes.end() || class_it->second.vtable_rva != 0)
      continue;

    const std::uintptr_t vtable_start = address + 8;
    std::uint32_t functions = 0;
    for (std::uint32_t slot = 0; slot < kMaxVtableEntries; ++slot) {
      const std::uintptr_t slot_address = vtable_start + slot * 8;
      if (slot_address + 8 > rdata_end)
        break;
      const std::uintptr_t function =
          *reinterpret_cast<const std::uintptr_t *>(slot_address);
      if (function < text_start || function >= text_end)
        break;
      ++functions;
    }

    if (functions == 0)
      continue;

    class_it->second.vtable_rva =
        static_cast<std::uint32_t>(vtable_start - base);
    class_it->second.function_count = functions;
    ++vtables;
  }

  LogLine("rtti: pass 4 discovered %d vtables", vtables);

  result.reserve(classes.size());
  for (auto &entry : classes)
    result.push_back(std::move(entry.second));
  std::sort(
      result.begin(), result.end(),
      [](const RttiClass &a, const RttiClass &b) { return a.name < b.name; });
  return result;
}

} // namespace fenv::worker
