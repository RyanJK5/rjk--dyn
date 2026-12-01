#include "rjk/duck.hpp"

struct Makeable {
    static auto make() -> int;
};

struct Empty {};

rjk::duck<Makeable> d{Empty{}};
