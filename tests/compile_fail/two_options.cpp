// error: Trait 'Twice' member .*: a trait may declare only one rjk::options
#include "rjk/duck.hpp"

struct Twice {
    static constexpr rjk::options size{.sbo_size = 32};
    static constexpr rjk::options alignment{.sbo_alignment = 16};
    auto get() const -> int;
};

struct Empty {};

rjk::duck<Twice> d{Empty{}};
