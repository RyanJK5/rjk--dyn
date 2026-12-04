#ifndef RJK_DISPLAY_ERROR_HPP
#define RJK_DISPLAY_ERROR_HPP

#include <meta>
#include <string_view>

#include "detail/fixed_string.hpp"

namespace rjk::detail {
template <fixed_string Error>
consteval void display_error_impl() {
    static_assert(false, Error);
}

// Throws when it can, since a static_assert is swallowed inside a concept.
// std::meta::exception, as GCC hides the message of our own exception types.
consteval void display_error(std::string_view message, [[maybe_unused]] std::meta::info from) {
#ifdef __cpp_exceptions
    throw std::meta::exception{message, from, source_location_of(from)};
#else
    const auto message_refl = std::meta::reflect_constant(fixed_string{message});
    const auto error_func = substitute(^^display_error_impl, {message_refl});
    extract<void (*)()>(error_func);
#endif
}
} // namespace rjk::detail

#endif
