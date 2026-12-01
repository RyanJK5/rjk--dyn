#include "rjk/duck.hpp"

struct Printable {
    template <typename Stream>
    auto print(Stream&) const -> void;
};

struct Empty {};

rjk::duck<Printable> d{Empty{}};
