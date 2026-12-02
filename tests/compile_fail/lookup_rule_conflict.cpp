// error: lookup_rule is (none in 'Loose' but strict in 'StrictBase'|strict in 'StrictBase' but none in 'Loose')
#include "rjk/duck.hpp"

struct StrictBase {
    static constexpr rjk::lookup_rule lookup = rjk::lookup_rule::strict;
};

struct Loose : StrictBase {
    static constexpr rjk::lookup_rule lookup = rjk::lookup_rule::none;
    auto get() const -> int;
};

struct HasGet {
    auto get() const -> int { return 1; }
};

rjk::duck<Loose> d{HasGet{}};
