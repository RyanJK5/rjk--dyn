// error: Trait 'Base' member .*: static member functions are not allowed in a trait definition
#include "rjk/duck.hpp"

struct Base {
    static auto make() -> int;
};

struct Derived : Base {
    auto get() const -> int;
};

struct Empty {};

rjk::duck<Derived> d{Empty{}};
