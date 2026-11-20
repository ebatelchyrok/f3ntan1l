#include "host_core.hpp"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <unordered_map>
#include <vector>

extern "C" void __chkstk();

namespace host {

namespace {

extern "C" int _fltused_stub = 1;

static void __cdecl StdTerminateStub() { std::abort(); }
static void __cdecl StdXErrorStub(const char* msg) {
    if (auto* api = host_impl::GetHostApiTable(); api && api->Crt_Panic) {
        api->Crt_Panic(msg ? msg : "STL bounds error", "stl", 0);
    }
}
static void __cdecl InvalidParamStub() {}
static void __cdecl InvokeWatsonStub(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t) {}
static int __cdecl AtexitStub(void (*)(void)) { return 0; }

using EntryFn = bool (*)(const dota::detail::CoreApiTable*, dota::PluginCallbacks*);
using OnLoadFn = bool (*)(void*);
using OnUnloadFn = void (*)(void*);

bool CallEntrySEH(EntryFn fn, const dota::detail::CoreApiTable* api, dota::PluginCallbacks* cb) noexcept {
    bool ok = false;
    __try {
        ok = fn(api, cb);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ok = false;
    }
    return ok;
}

bool CallOnLoadSEH(OnLoadFn fn, void* instance) noexcept {
    bool ok = true;
    __try {
        ok = fn(instance);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        ok = false;
    }
    return ok;
}

void CallOnUnloadSEH(OnUnloadFn fn, void* instance) noexcept {
    __try {
        fn(instance);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
}

void* LookupSafeCoffExternal(const char* name) noexcept {
    if (!name) return nullptr;
    if (std::strcmp(name, "memcpy") == 0) return reinterpret_cast<void*>(&std::memcpy);
    if (std::strcmp(name, "memset") == 0) return reinterpret_cast<void*>(&std::memset);
    if (std::strcmp(name, "memmove") == 0) return reinterpret_cast<void*>(&std::memmove);
    if (std::strcmp(name, "memcmp") == 0) return reinterpret_cast<void*>(&std::memcmp);
    if (std::strcmp(name, "strlen") == 0) return reinterpret_cast<void*>(&std::strlen);
    if (std::strcmp(name, "snprintf") == 0) return reinterpret_cast<void*>(static_cast<int(*)(char*, size_t, const char*, ...)>(&std::snprintf));
    if (std::strcmp(name, "vsnprintf") == 0) return reinterpret_cast<void*>(static_cast<int(*)(char*, size_t, const char*, va_list)>(&std::vsnprintf));
    if (std::strcmp(name, "_vsnprintf") == 0) return reinterpret_cast<void*>(&_vsnprintf);
    if (std::strcmp(name, "__stdio_common_vsprintf") == 0) return reinterpret_cast<void*>(&::__stdio_common_vsprintf);
    if (std::strcmp(name, "hypotf") == 0 || std::strcmp(name, "_hypotf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float, float)>(&std::hypot));
    if (std::strcmp(name, "sqrtf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::sqrt));
    if (std::strcmp(name, "cosf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::cos));
    if (std::strcmp(name, "sinf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::sin));
    if (std::strcmp(name, "tanf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::tan));
    if (std::strcmp(name, "acosf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::acos));
    if (std::strcmp(name, "asinf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::asin));
    if (std::strcmp(name, "atanf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::atan));
    if (std::strcmp(name, "atan2f") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float, float)>(&std::atan2));
    if (std::strcmp(name, "fmodf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float, float)>(&std::fmod));
    if (std::strcmp(name, "floorf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::floor));
    if (std::strcmp(name, "ceilf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::ceil));
    if (std::strcmp(name, "roundf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::round));
    if (std::strcmp(name, "fabsf") == 0) return reinterpret_cast<void*>(static_cast<float(*)(float)>(&std::fabs));
    if (std::strcmp(name, "__std_min_element_1") == 0) return reinterpret_cast<void*>(&::__std_min_element_1);
    if (std::strcmp(name, "__std_min_1u") == 0) return reinterpret_cast<void*>(&::__std_min_1u);
    if (std::strcmp(name, "_fltused") == 0) return &_fltused_stub;
    if (std::strcmp(name, "__std_terminate") == 0) return reinterpret_cast<void*>(&StdTerminateStub);
    if (std::strcmp(name, "?_Xout_of_range@std@@YAXPEBD@Z") == 0) return reinterpret_cast<void*>(&StdXErrorStub);
    if (std::strcmp(name, "?_Xlength_error@std@@YAXPEBD@Z") == 0) return reinterpret_cast<void*>(&StdXErrorStub);
    if (std::strcmp(name, "_invalid_parameter_noinfo_noreturn") == 0) return reinterpret_cast<void*>(&InvalidParamStub);
    if (std::strcmp(name, "_invoke_watson") == 0) return reinterpret_cast<void*>(&InvokeWatsonStub);
    if (std::strcmp(name, "__chkstk") == 0) return reinterpret_cast<void*>(&::__chkstk);
    if (std::strcmp(name, "atexit") == 0) return reinterpret_cast<void*>(&AtexitStub);
    return nullptr;
}

std::string ReadSymbolName(const IMAGE_SYMBOL& sym, const char* string_table, size_t str_tab_sz) {
    if (sym.N.Name.Short != 0) {
        char buf[9]{};
        std::memcpy(buf, sym.N.ShortName, 8);
        return std::string(buf);
    }
    uint32_t off = sym.N.Name.Long;
    if (!string_table || off >= str_tab_sz) return {};
    return std::string(string_table + off);
}

size_t AlignUp(size_t v, size_t align) noexcept {
    size_t a = align > 0 ? align : 16;
    return (v + a - 1) & ~(a - 1);
}

struct StubSlot {
    uint8_t jmp_ff25[6]; // FF 25 <rel32 to target>
    uint64_t target;
};
static_assert(offsetof(StubSlot, target) == 8, "StubSlot::target must be 8-byte aligned at +8");

} // namespace

bool CoffLoader::Load(const std::wstring& path, const dota::detail::CoreApiTable* api, LoadedCoff& out) {
    out = {};
    HANDLE hfile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (hfile == INVALID_HANDLE_VALUE) return false;

    LARGE_INTEGER fsz{};
    if (!GetFileSizeEx(hfile, &fsz) || fsz.QuadPart < static_cast<LONGLONG>(sizeof(IMAGE_FILE_HEADER))) {
        CloseHandle(hfile);
        return false;
    }

    std::vector<uint8_t> raw(static_cast<size_t>(fsz.QuadPart));
    DWORD bytes_read = 0;
    bool read_ok = ReadFile(hfile, raw.data(), static_cast<DWORD>(raw.size()), &bytes_read, nullptr) != FALSE;
    CloseHandle(hfile);
    if (!read_ok || bytes_read != raw.size()) return false;

    const auto* hdr = reinterpret_cast<const IMAGE_FILE_HEADER*>(raw.data());
    if (hdr->Machine != IMAGE_FILE_MACHINE_AMD64) return false;

    size_t sec_off = sizeof(IMAGE_FILE_HEADER) + hdr->SizeOfOptionalHeader;
    if (sec_off + hdr->NumberOfSections * sizeof(IMAGE_SECTION_HEADER) > raw.size()) return false;
    const auto* secs = reinterpret_cast<const IMAGE_SECTION_HEADER*>(raw.data() + sec_off);

    if (hdr->PointerToSymbolTable == 0 ||
        hdr->PointerToSymbolTable + hdr->NumberOfSymbols * sizeof(IMAGE_SYMBOL) > raw.size()) {
        return false;
    }
    const auto* syms = reinterpret_cast<const IMAGE_SYMBOL*>(raw.data() + hdr->PointerToSymbolTable);
    size_t str_off = hdr->PointerToSymbolTable + hdr->NumberOfSymbols * sizeof(IMAGE_SYMBOL);
    const char* str_tab = nullptr;
    size_t str_tab_sz = 0;
    if (str_off + 4 <= raw.size()) {
        uint32_t sz = *reinterpret_cast<const uint32_t*>(raw.data() + str_off);
        if (str_off + sz <= raw.size()) {
            str_tab = reinterpret_cast<const char*>(raw.data() + str_off);
            str_tab_sz = sz;
        }
    }

    size_t total_sec_size = 0;
    std::vector<size_t> sec_offsets(hdr->NumberOfSections, 0);
    for (uint16_t i = 0; i < hdr->NumberOfSections; ++i) {
        uint32_t align_bits = (secs[i].Characteristics & IMAGE_SCN_ALIGN_MASK) >> 20;
        size_t sec_align = (align_bits > 0 && align_bits <= 13) ? (size_t{1} << (align_bits - 1)) : 16;
        if (sec_align < 16) sec_align = 16;
        total_sec_size = AlignUp(total_sec_size, sec_align);
        sec_offsets[i] = total_sec_size;
        total_sec_size += secs[i].SizeOfRawData;
    }
    total_sec_size = AlignUp(total_sec_size, 16);

    // Reserve trampoline slots for external symbols
    size_t max_stubs = hdr->NumberOfSymbols + 1;
    size_t alloc_size = total_sec_size + max_stubs * sizeof(StubSlot);

    HANDLE heap = HeapCreate(0, 0, 0);
    void* image = VirtualAlloc(nullptr, alloc_size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!heap || !image) {
        if (heap) HeapDestroy(heap);
        if (image) VirtualFree(image, 0, MEM_RELEASE);
        return false;
    }

    auto* base_bytes = static_cast<uint8_t*>(image);
    for (uint16_t i = 0; i < hdr->NumberOfSections; ++i) {
        if (secs[i].SizeOfRawData == 0) continue;
        if ((secs[i].Characteristics & IMAGE_SCN_CNT_UNINITIALIZED_DATA) != 0) {
            std::memset(base_bytes + sec_offsets[i], 0, secs[i].SizeOfRawData);
        } else if (secs[i].PointerToRawData != 0 &&
                   secs[i].PointerToRawData + secs[i].SizeOfRawData <= raw.size()) {
            std::memcpy(base_bytes + sec_offsets[i], raw.data() + secs[i].PointerToRawData, secs[i].SizeOfRawData);
        }
    }

    auto* stub_area = reinterpret_cast<StubSlot*>(base_bytes + total_sec_size);
    size_t stub_used = 0;
    std::unordered_map<uint32_t, uintptr_t> sym_addrs;
    std::unordered_map<std::string, uintptr_t> global_defined_syms;

    // First pass: resolve defined section symbols
    for (uint32_t i = 0; i < hdr->NumberOfSymbols; ++i) {
        const auto& s = syms[i];
        std::string sname = ReadSymbolName(s, str_tab, str_tab_sz);
        if (s.SectionNumber > 0 && s.SectionNumber <= hdr->NumberOfSections) {
            uintptr_t addr = reinterpret_cast<uintptr_t>(base_bytes + sec_offsets[s.SectionNumber - 1] + s.Value);
            sym_addrs[i] = addr;
            if (!sname.empty() && s.StorageClass == IMAGE_SYM_CLASS_EXTERNAL) {
                global_defined_syms.try_emplace(sname, addr);
            }
        }
        i += s.NumberOfAuxSymbols;
    }

    // Second pass: resolve external symbols (either COMDAT/defined in another obj section or safe whitelist)
    for (uint32_t i = 0; i < hdr->NumberOfSymbols; ++i) {
        const auto& s = syms[i];
        if (s.SectionNumber == IMAGE_SYM_UNDEFINED) {
            std::string sname = ReadSymbolName(s, str_tab, str_tab_sz);
            uintptr_t addr = 0;
            if (sname == "__ImageBase") {
                addr = reinterpret_cast<uintptr_t>(image);
            } else if (auto it = global_defined_syms.find(sname); it != global_defined_syms.end()) {
                addr = it->second;
            } else if (sname == "_fltused") {
                // Place _fltused data integer in-image so any REL32 reference stays within +-2GB and reads 1
                if (stub_used >= max_stubs) {
                    HeapDestroy(heap);
                    VirtualFree(image, 0, MEM_RELEASE);
                    return false;
                }
                StubSlot& slot = stub_area[stub_used++];
                std::memset(&slot, 0, sizeof(slot));
                uint32_t one = 1u;
                std::memcpy(&slot, &one, sizeof(one));
                addr = reinterpret_cast<uintptr_t>(&slot);
            } else if (void* ext = LookupSafeCoffExternal(sname.c_str())) {
                // Allocate near-trampoline inside image so REL32 always fits
                if (stub_used >= max_stubs) {
                    HeapDestroy(heap);
                    VirtualFree(image, 0, MEM_RELEASE);
                    return false;
                }
                StubSlot& slot = stub_area[stub_used++];
                constexpr uint32_t disp = static_cast<uint32_t>(offsetof(StubSlot, target) - 6);
                slot.jmp_ff25[0] = 0xFF;
                slot.jmp_ff25[1] = 0x25;
                std::memcpy(&slot.jmp_ff25[2], &disp, sizeof(disp));
                slot.target = reinterpret_cast<uint64_t>(ext);
                addr = reinterpret_cast<uintptr_t>(&slot);
            }
            sym_addrs[i] = addr;
        }
        i += s.NumberOfAuxSymbols;
    }

    // Apply AMD64 relocations
    for (uint16_t si = 0; si < hdr->NumberOfSections; ++si) {
        if (secs[si].NumberOfRelocations == 0) continue;
        if (secs[si].PointerToRelocations + secs[si].NumberOfRelocations * sizeof(IMAGE_RELOCATION) > raw.size()) {
            HeapDestroy(heap);
            VirtualFree(image, 0, MEM_RELEASE);
            return false;
        }
        const auto* rels = reinterpret_cast<const IMAGE_RELOCATION*>(raw.data() + secs[si].PointerToRelocations);
        uint8_t* sec_base = base_bytes + sec_offsets[si];

        for (uint16_t ri = 0; ri < secs[si].NumberOfRelocations; ++ri) {
            const auto& r = rels[ri];
            if (r.SymbolTableIndex >= hdr->NumberOfSymbols) {
                HeapDestroy(heap);
                VirtualFree(image, 0, MEM_RELEASE);
                return false;
            }
            uint8_t* patch = sec_base + r.VirtualAddress;
            auto it_sym = sym_addrs.find(r.SymbolTableIndex);
            uintptr_t target = (it_sym != sym_addrs.end()) ? it_sym->second : 0;
            if (!target && r.Type != IMAGE_REL_AMD64_ABSOLUTE) {
                HeapDestroy(heap);
                VirtualFree(image, 0, MEM_RELEASE);
                return false;
            }

            switch (r.Type) {
                case IMAGE_REL_AMD64_ABSOLUTE:
                    break;
                case IMAGE_REL_AMD64_ADDR64: {
                    uint64_t val = 0;
                    std::memcpy(&val, patch, sizeof(val));
                    val += static_cast<uint64_t>(target);
                    std::memcpy(patch, &val, sizeof(val));
                    break;
                }
                case IMAGE_REL_AMD64_ADDR32NB: {
                    uint32_t val = 0;
                    std::memcpy(&val, patch, sizeof(val));
                    int64_t disp = static_cast<int64_t>(target) -
                                   static_cast<int64_t>(reinterpret_cast<uintptr_t>(image)) +
                                   static_cast<int32_t>(val);
                    uint32_t out_disp = static_cast<uint32_t>(disp);
                    std::memcpy(patch, &out_disp, sizeof(out_disp));
                    break;
                }
                case IMAGE_REL_AMD64_REL32:
                case IMAGE_REL_AMD64_REL32_1:
                case IMAGE_REL_AMD64_REL32_2:
                case IMAGE_REL_AMD64_REL32_3:
                case IMAGE_REL_AMD64_REL32_4:
                case IMAGE_REL_AMD64_REL32_5: {
                    int64_t extra = static_cast<int64_t>(r.Type - IMAGE_REL_AMD64_REL32);
                    int32_t addend = 0;
                    std::memcpy(&addend, patch, sizeof(addend));
                    uintptr_t next_ip = reinterpret_cast<uintptr_t>(patch) + 4 + static_cast<uintptr_t>(extra);
                    int64_t rel = static_cast<int64_t>(target) - static_cast<int64_t>(next_ip) + static_cast<int64_t>(addend);
                    if (rel < INT32_MIN || rel > INT32_MAX) {
                        HeapDestroy(heap);
                        VirtualFree(image, 0, MEM_RELEASE);
                        return false;
                    }
                    int32_t rel32 = static_cast<int32_t>(rel);
                    std::memcpy(patch, &rel32, sizeof(rel32));
                    break;
                }
                default:
                    break;
            }
        }
    }

    FlushInstructionCache(GetCurrentProcess(), image, alloc_size);

    auto it_entry = global_defined_syms.find("DotaPluginEntry");
    if (it_entry == global_defined_syms.end()) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        return false;
    }

    auto entry = reinterpret_cast<EntryFn>(it_entry->second);
    dota::PluginCallbacks cb{};
    if (!CallEntrySEH(entry, api, &cb)) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        return false;
    }

    if (cb.OnLoad && !CallOnLoadSEH(cb.OnLoad, cb.instance)) {
        if (cb.OnUnload) CallOnUnloadSEH(cb.OnUnload, cb.instance);
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        return false;
    }

    out.heap = heap;
    out.image_base = image;
    out.image_size = alloc_size;
    out.callbacks = cb;
    return true;
}

void CoffLoader::Unload(LoadedCoff& mod) {
    if (mod.callbacks.OnUnload) {
        CallOnUnloadSEH(mod.callbacks.OnUnload, mod.callbacks.instance);
    }
    if (mod.heap) {
        HeapDestroy(mod.heap);
        mod.heap = nullptr;
    }
    if (mod.image_base) {
        VirtualFree(mod.image_base, 0, MEM_RELEASE);
        mod.image_base = nullptr;
    }
    mod.callbacks = {};
}

bool ModuleManager::LoadPlugin(const std::wstring& path) {
    std::lock_guard<std::mutex> lock(mtx_);
    std::filesystem::path p(path);
    auto ext = p.extension().wstring();

    if (ext == L".obj") {
        CoffLoader::LoadedCoff mod{};
        if (!CoffLoader::Load(path, host_impl::GetHostApiTable(), mod)) return false;
        coff_modules_.push_back(std::move(mod));
        return true;
    }

    if (ext == L".dll") {
        std::error_code ec;
        std::filesystem::path cache_dir = p.parent_path() / L".cache";
        std::filesystem::create_directories(cache_dir, ec);
        std::wstring shadow_name = p.stem().wstring() + L".shadow_" +
                                   std::to_wstring(GetTickCount64()) + L".dll";
        std::filesystem::path shadow = cache_dir / shadow_name;
        if (!CopyFileW(path.c_str(), shadow.c_str(), FALSE)) return false;

        HMODULE hmod = LoadLibraryW(shadow.c_str());
        if (!hmod) return false;

        auto entry = reinterpret_cast<EntryFn>(GetProcAddress(hmod, "DotaPluginEntry"));
        if (!entry) {
            FreeLibrary(hmod);
            return false;
        }

        dota::PluginCallbacks cb{};
        if (!CallEntrySEH(entry, host_impl::GetHostApiTable(), &cb)) {
            FreeLibrary(hmod);
            return false;
        }
        if (cb.OnLoad && !CallOnLoadSEH(cb.OnLoad, cb.instance)) {
            if (cb.OnUnload) CallOnUnloadSEH(cb.OnUnload, cb.instance);
            FreeLibrary(hmod);
            return false;
        }

        dll_modules_.push_back({hmod, cb, path, shadow.wstring()});
        return true;
    }

    return false;
}

void ModuleManager::UnloadAll() {
    std::lock_guard<std::mutex> lock(mtx_);
    UnloadManualLocked();
    for (auto& m : coff_modules_) {
        CoffLoader::Unload(m);
    }
    coff_modules_.clear();

    for (auto& d : dll_modules_) {
        if (d.callbacks.OnUnload) {
            CallOnUnloadSEH(d.callbacks.OnUnload, d.callbacks.instance);
        }
        if (d.hmod) FreeLibrary(d.hmod);
        if (!d.shadow_path.empty()) DeleteFileW(d.shadow_path.c_str());
    }
    dll_modules_.clear();
}

size_t ModuleManager::PluginCount() {
    std::lock_guard<std::mutex> lock(mtx_);
    return coff_modules_.size() + dll_modules_.size();
}

} // namespace host
