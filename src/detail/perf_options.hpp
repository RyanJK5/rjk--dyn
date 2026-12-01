#ifndef RJK_PERF_OPTIONS_HPP
#define RJK_PERF_OPTIONS_HPP

#include "detail/vtable_generator.hpp"

namespace rjk::detail {

struct default_perf_options {
    std::size_t sbo_size = sizeof(void*) * 3UZ;
    std::size_t sbo_alignment = alignof(void*);

    using allocator_type = std::allocator<std::byte>;
};

template <typename VtableGenerator>
struct options_data {
private:
    struct found_options {
        std::size_t sbo_size;
        std::size_t sbo_alignment;
        std::meta::info allocator;
    };

    consteval static found_options find_perf_options() {
        // The class each option came from. Unused by a duck with no traits.
        [[maybe_unused]] auto sbo_size = ^^default_perf_options;
        [[maybe_unused]] auto sbo_alignment = ^^default_perf_options;
        [[maybe_unused]] auto allocator_type = ^^default_perf_options;

        auto sbo_size_value = default_perf_options{}.sbo_size;
        auto sbo_alignment_value = default_perf_options{}.sbo_alignment;
        auto allocator_value = dealias(^^default_perf_options::allocator_type);

        constexpr static auto handle_conflict =
            [](std::string_view option, std::meta::info prev, std::meta::info source,
               bool same_value, std::string_view prev_value, std::string_view value) {
                if (!same_value && prev != ^^default_perf_options) {
                    option_conflict(option, prev, prev_value, source, value);
                }
            };

        template for (constexpr auto trait : VtableGenerator::traits) {
            for (const auto member : options_members_of(trait)) {
                const auto& declared = extract<const options&>(member);
                const auto source = parent_of(member);
                if (declared.sbo_size) {
                    handle_conflict(
                        "sbo_size", sbo_size, source, sbo_size_value == *declared.sbo_size,
                        index_to_string(sbo_size_value), index_to_string(*declared.sbo_size));
                    sbo_size = source;
                    sbo_size_value = *declared.sbo_size;
                }
                if (declared.sbo_alignment) {
                    handle_conflict("sbo_alignment", sbo_alignment, source,
                                    sbo_alignment_value == *declared.sbo_alignment,
                                    index_to_string(sbo_alignment_value),
                                    index_to_string(*declared.sbo_alignment));
                    sbo_alignment = source;
                    sbo_alignment_value = *declared.sbo_alignment;
                }
            }

            // clang-format off
            using trait_type = typename [:trait:];
            // clang-format on
            if constexpr (requires { typename trait_type::allocator_type; }) {
                constexpr auto alias = ^^typename trait_type::allocator_type;
                constexpr auto value = dealias(alias);
                handle_conflict("allocator_type", allocator_type, parent_of(alias),
                                allocator_value == value, display_string_of(allocator_value),
                                display_string_of(value));
                allocator_type = parent_of(alias);
                allocator_value = value;
            }
        }

        return {sbo_size_value, sbo_alignment_value, allocator_value};
    }

    constexpr static auto found = find_perf_options();

public:
    constexpr static std::size_t sbo_size = found.sbo_size;
    constexpr static std::size_t sbo_alignment = found.sbo_alignment;

    // clang-format off
    using allocator = [:found.allocator:];
    // clang-format on
};

} // namespace rjk::detail

#endif // RJK_PERF_OPTIONS_HPP