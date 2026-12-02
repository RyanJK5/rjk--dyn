// error: Trait 'Makeable' member .*: static member functions are not allowed in a trait definition
#include "rjk/duck.hpp"

struct Makeable {
    static auto make() -> int;
};

struct Empty {};

rjk::duck<Makeable> d{Empty{}};
