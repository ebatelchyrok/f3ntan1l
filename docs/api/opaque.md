# API: `sdk/include/fn/opaque.hpp`

## `fn::Opaque::Raw`

```cpp
constexpr T Raw() const noexcept { return raw_; }
```

- **What:** What: голое значение индекса (единственный явный выход из обёртки).
- **Low-level:** Low-level: чистое чтение поля, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated.
