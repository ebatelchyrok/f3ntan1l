// expert_probe — рабочий стенд эксперта на dota::unsafe (SAM-U, kCapRaw).
//
// Что показывает (одна кнопка «Run expert probe», всё под причиной why<"..">
// и в реестре причин хоста/инспектора; любая ошибка — Err(Fault) в лог,
// не краш):
//   1. НАХОДИТ функцию по сигнатуре в client.dll (libhat на стороне хоста,
//      exactly-once) — без хардкода RVA: адрес выведен из байтов;
//   2. ХУКАЕТ её (Detour, safetyhook в хосте) и ВЫЗЫВАЕТ ОРИГИНАЛ через
//      трамплин, считая вызовы игры;
//   3. ВЫЗЫВАЕТ ВИРТУАЛЬНЫЙ МЕТОД по слоту (VCall) у своего героя;
//   4. ЧИТАЕТ СТРУКТУРУ под защитой (Peek) — копия без висячей ссылки.
//
// Манифест kCapRaw объявлен ниже (DotaPluginCaps): без него и без выданного
// хостом бита вербов у модуля нет (в релизных сборках хоста бит не выдаётся).
// COFF-аудит загрузчика не отключается: плагин собирается как обычный .obj.
//
// Цели ниже — рабочие гипотезы для стенда, а не контракт SDK. Берите их из
// source2-dump/patterns.json и docs/ida_contracts/*.md; «слот 0 вирт. таблицы
// сущности» — verified в docs/ida_contracts/entity_system.md §7.1.
//
// Исследовательский код живёт в plugins/experimental/: здесь допустимы
// литералы сигнатур и номера слотов, но каждый вызов обязан нести why<"..">.

#include <dota/script.hpp>
#include <dota/unsafe.hpp>

using namespace dota;
namespace us = dota::unsafe;

// Манифест: плагин просит сырые вербы (kCapRaw). Одна строка, без макросов.
DOTA_EXPORT_ATTR const uint64_t DotaPluginCaps = us::kManifestCaps;

namespace {

// dwPrediction из patterns.json: геттер глобала (lea rax,[rip+..]; ret) и
// пролог следующей функции — безопасная цель для наблюдающего хука.
constexpr std::string_view kClientModule = "client.dll";
constexpr std::string_view kGetterSignature =
    "48 8D 05 ?? ?? ?? ?? C3 CC CC CC CC CC CC CC CC 40 53 56 41 54";

// Слот 0 вирт. таблицы сущности -> CEntityClass* (entity_system.md §7.1).
constexpr uint32_t kEntityClassSlot = 0;

// Первые байты объекта сущности: указатель на vtable и три следующих слова.
struct EntityHeadWords {
  uint64_t w[4];
};

// Колбэку хука нужен оригинал и счётчик без доступа к экземпляру. До установки
// трамплина (и после снятия) оригинал — безопасная заглушка.
void *NoGetter() {
  void *none{};
  return none;
}
using GetterFn = void *(*)();
GetterFn g_orig = &NoGetter;
uint32_t g_game_calls = 0;

} // namespace

class ExpertProbe {
  CMenuTab tab_ = Menu::Create("General", "ExpertProbe", "Expert Probe");
  CMenuGroup grp_ = tab_.Create("Probe").CreateGroup("dota::unsafe");
  CMenuButton run_btn_ = grp_.Button("Run expert probe");
  CMenuButton unhook_btn_ = grp_.Button("Remove hook");

  us::Detour<void *()> getter_hook_{};

public:
  ExpertProbe() {
    run_btn_.OnClick([this] { Run(); });
    unhook_btn_.OnClick([this] { Unhook(); });
  }

  bool OnLoad() {
    Log::Info(us::Available() ? "expert_probe loaded: kCapRaw available"
                              : "expert_probe loaded: kCapRaw denied");
    return true;
  }

  // RAII Detour снимется и сам, хост дополнительно снимает хуки модуля при
  // выгрузке; явный вызов оставляет трамплин валидным до конца OnUnload.
  void OnUnload() {
    Unhook();
  }

  // Колбэк хука: считает вызовы игры и отдаёт значение оригинала.
  static void *HookedGetter() {
    ++g_game_calls;
    return g_orig();
  }

private:
  static void Report(std::string_view what, const us::Fault &f) {
    fn::StrBuf<192> msg;
    msg << "expert_probe: " << what << " failed: " << us::FaultName(f.kind)
        << " code=" << f.code << " addr=" << f.addr;
    Log::Info(msg.View());
  }

  void Unhook() {
    getter_hook_.Remove();
    g_orig = &NoGetter;
  }

  void Run() {
    if (!us::Available()) {
      Log::Info("expert_probe: kCapRaw denied (release host or no manifest)");
      return;
    }
    FindAndHook();
    VirtualAndStruct();
  }

  // 1 + 2: сигнатура -> адрес -> хук -> вызов оригинала.
  void FindAndHook() {
    auto hit = us::FindPattern(
        us::why<"expert_probe: locate prediction getter by signature">,
        us::Module(kClientModule), kGetterSignature,
        us::PatternOptions{.exec_only = true});
    if (hit.IsErr()) {
      Report("pattern", hit.Error());
      return;
    }
    fn::StrBuf<160> msg;
    msg << "expert_probe: getter found, matches=" << hit.Value().matches
        << " rva=" << hit.Value().rva
        << (hit.Value().cached ? " (cached)" : "");
    Log::Info(msg.View());

    getter_hook_.Remove();
    auto inst = us::Detour<void *()>::Install(
        us::why<"expert_probe: observe prediction getter calls">,
        hit.Value().addr, &ExpertProbe::HookedGetter);
    if (inst.IsErr()) {
      Report("detour", inst.Error());
      return;
    }
    getter_hook_ = std::move(inst.Value());
    g_orig = getter_hook_.Original();

    // Оригинал через трамплин: адрес глобала, который отдаёт геттер.
    void *global = g_orig();
    fn::StrBuf<160> done;
    done << "expert_probe: original via trampoline returned "
         << reinterpret_cast<uint64_t>(global) << ", game calls so far "
         << g_game_calls;
    Log::Info(done.View());
  }

  // 3 + 4: виртуальный вызов по слоту и чтение структуры под SEH.
  void VirtualAndStruct() {
    CHero me = script::Me();
    if (!me) {
      Log::Info("expert_probe: no local hero, skipping vcall/peek");
      return;
    }
    auto raw = us::RawOf(me.Id());
    if (!raw) {
      Log::Info("expert_probe: hero has no live raw object");
      return;
    }

    auto cls = us::VCall<void *()>(
        us::why<"expert_probe: entity vtable slot 0 (CEntityClass getter)">,
        *raw, kEntityClassSlot);
    if (cls.IsErr()) {
      Report("vcall", cls.Error());
    } else {
      fn::StrBuf<128> m;
      m << "expert_probe: vcall slot " << kEntityClassSlot
        << " -> class ptr " << reinterpret_cast<uint64_t>(cls.Value());
      Log::Info(m.View());
    }

    auto head = us::Peek<EntityHeadWords>(
        us::why<"expert_probe: read entity header words under guard">, *raw);
    if (head.IsErr()) {
      Report("peek", head.Error());
      return;
    }
    fn::StrBuf<192> m;
    m << "expert_probe: header w0(vtbl)=" << head.Value().w[0]
      << " w1=" << head.Value().w[1] << " w2=" << head.Value().w[2];
    Log::Info(m.View());

    // Недоступный адрес — Err, а не падение: демонстрация защиты.
    auto bad = us::Peek<uint64_t>(
        us::why<"expert_probe: deliberate probe of unmapped page">,
        us::Addr{uint64_t{16}});
    if (bad.IsErr()) {
      fn::StrBuf<128> r;
      r << "expert_probe: guarded read of unmapped page -> "
        << us::FaultName(bad.Error().kind);
      Log::Info(r.View());
    }
  }
};

DOTA_SCRIPT(ExpertProbe)
