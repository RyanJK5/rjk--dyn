// error: Trait 'Comparable' member .*: parameters of the trait's own type are not allowed in a trait definition
#include "rjk/duck.hpp"

struct Comparable {
    auto operator==(const Comparable&) const -> bool;
};

struct Empty {};

rjk::duck<Comparable> d{Empty{}};
