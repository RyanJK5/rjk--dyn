// Built with -fno-exceptions, where errors are reported by a static_assert
// instead of a throw.
#include "rjk/duck.hpp"

#include <gtest/gtest.h>

namespace rjk_test {
namespace {

struct Fooable {
    auto foo() const -> int;
};

struct HasFoo {
    auto foo() const -> int { return 1; }
};

static_assert(rjk::satisfies<HasFoo, Fooable>);

TEST(NoExceptions, DucksWork) {
    rjk::duck<Fooable> d{HasFoo{}};
    EXPECT_EQ(d.foo(), 1);
}

} // namespace
} // namespace rjk_test
