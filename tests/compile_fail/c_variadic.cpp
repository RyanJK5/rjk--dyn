#include "rjk/duck.hpp"

struct Loggable {
    auto log(const char*, ...) const -> void;
};

struct Empty {};

rjk::duck<Loggable> d{Empty{}};
