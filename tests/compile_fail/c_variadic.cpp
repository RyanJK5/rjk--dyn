// error: Trait 'Loggable' member .*: C-style variadic functions are not allowed in a trait definition
#include "rjk/duck.hpp"

struct Loggable {
    auto log(const char*, ...) const -> void;
};

struct Empty {};

rjk::duck<Loggable> d{Empty{}};
