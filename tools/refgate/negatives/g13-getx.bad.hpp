#pragma once
// Negative fixture for G13: a removed GetX name must fail.
struct FakeNpc {
  int GetHealth() const noexcept { return 0; }
};
