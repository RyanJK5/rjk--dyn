#include "rjk/duck.hpp"

struct Base {
    static auto make() -> int;
};

struct Derived : Base {
    auto get() const -> int;
};

struct Empty {};

rjk::duck<Derived> d{Empty{}};
