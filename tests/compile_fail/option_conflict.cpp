// error: sbo_size is (0 in 'NoBuffer' but 32 in 'SmallBuffer'|32 in 'SmallBuffer' but 0 in 'NoBuffer')
#include "rjk/duck.hpp"

struct Gettable {
    auto get() const -> int;
};

struct NoBuffer {
    static constexpr rjk::options options{.sbo_size = 0};
};

struct SmallBuffer {
    static constexpr rjk::options options{.sbo_size = 32};
};

struct HasGet {
    auto get() const -> int { return 1; }
};

rjk::duck<Gettable, NoBuffer, SmallBuffer> d{HasGet{}};
