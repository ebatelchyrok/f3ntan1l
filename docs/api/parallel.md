# API: `sdk/include/fn/parallel.hpp`

## `fn::par::par_count_if`

```cpp
template <typename T, typename PredFn> requires std::invocable<PredFn&, const T&> inline size_t par_count_if(std::span<const T> items, PredFn&& pred_fn, size_t min_batch = kDefaultMinBatch) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::par::reduce_unordered_f32`

```cpp
inline float reduce_unordered_f32(std::span<const float> items, float init = 0.0f, size_t min_batch = kDefaultMinBatch) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
