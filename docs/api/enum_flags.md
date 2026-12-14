# API: `sdk/include/fn/enum_flags.hpp`

## `fn::EnumFlags::BitOf`

```cpp
static constexpr U BitOf(E flag) noexcept { return static_cast<U>(flag); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EnumFlags::HasAny`

```cpp
constexpr bool HasAny(EnumFlags o) const noexcept { return (mask_ & o.mask_) != 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EnumFlags::Set`

```cpp
constexpr void Set(E flag) noexcept { mask_ |= BitOf(flag); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EnumFlags::Remove`

```cpp
constexpr void Remove(E flag) noexcept { mask_ &= ~BitOf(flag); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EnumFlags::Toggle`

```cpp
constexpr void Toggle(E flag) noexcept { mask_ ^= BitOf(flag); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EnumFlags::Clear`

```cpp
constexpr void Clear() noexcept { mask_ = 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EnumFlags::Raw`

```cpp
constexpr U Raw() const noexcept { return mask_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
