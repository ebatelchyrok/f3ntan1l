// P0-12: co_await на fn::Option внутри Result<T, E> без fn::ErrorTraits<E> — ошибка
// компиляции, а не молчаливое E{} (первый enumerator, который читается как "всё хорошо").
// EXPECT: needs a fn::ErrorTraits<E> specialization
#include "fn/result.hpp"

struct NoTraitsError {
    int code;
};

fn::Result<int, NoTraitsError> Sam123E23(fn::Option<int> o) noexcept {
    const int v = co_await o;
    co_return fn::Ok(v);
}
