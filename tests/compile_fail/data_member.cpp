#include "rjk/duck.hpp"

struct Counted {
    int count;
    auto get() const -> int;
};

struct Empty {};

rjk::duck<Counted> d{Empty{}};
