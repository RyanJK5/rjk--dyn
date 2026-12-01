// error: Trait 'Sized' member .*: rjk::options must be declared static constexpr
#include "rjk/duck.hpp"

struct Sized {
    rjk::options options{.sbo_size = 64};
    auto get() const -> int;
};

struct Empty {};

rjk::duck<Sized> d{Empty{}};
