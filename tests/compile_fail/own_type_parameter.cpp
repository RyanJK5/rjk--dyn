#include "rjk/duck.hpp"

struct Comparable {
    auto operator==(const Comparable&) const -> bool;
};

struct Empty {};

rjk::duck<Comparable> d{Empty{}};
