// error: Trait 'Counted' member .*: data members other than rjk::options are not allowed in a trait definition
#include "rjk/duck.hpp"

struct Counted {
    int count;
    auto get() const -> int;
};

struct Empty {};

rjk::duck<Counted> d{Empty{}};
