#pragma once
// REFGATE NEGATIVE FIXTURE (G9): hand-written public name with the classic
// Octarine typo class (GetPhysicBarrier). Must FAIL refgate.
namespace refgate::neg::g9 {
struct CNPCFake {
    bool GetPhysicBarrier() const;
};
} // namespace refgate::neg::g9
