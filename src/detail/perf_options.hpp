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
        std::size_t sbo_size = default_perf_options{}.sbo_size;
        std::size_t sbo_alignment = default_perf_options{}.sbo_alignment;
        std::meta::info allocator = dealias(^^default_perf_options::allocator_type);
    };

    consteval static found_options find_perf_options() {
        found_options found{};

        // The class each option came from, or null for the default.
        std::meta::info sbo_size_source{};
        std::meta::info sbo_alignment_source{};
        std::meta::info allocator_source{};

        template for (constexpr auto trait : VtableGenerator::traits) {
            for (const auto member : options_members_of(trait)) {
                const auto& declared = extract<const options&>(member);
                const auto source = parent_of(member);
                if (declared.sbo_size) {
                    if (sbo_size_source != std::meta::info{} &&
                        found.sbo_size != *declared.sbo_size) {
                        option_conflict("sbo_size", sbo_size_source,
                                        index_to_string(found.sbo_size), source,
                                        index_to_string(*declared.sbo_size));
                    }
                    found.sbo_size = *declared.sbo_size;
                    sbo_size_source = source;
                }
                if (declared.sbo_alignment) {
                    if (sbo_alignment_source != std::meta::info{} &&
                        found.sbo_alignment != *declared.sbo_alignment) {
                        option_conflict("sbo_alignment", sbo_alignment_source,
                                        index_to_string(found.sbo_alignment), source,
                                        index_to_string(*declared.sbo_alignment));
                    }
                    found.sbo_alignment = *declared.sbo_alignment;
                    sbo_alignment_source = source;
                }
            }

            // clang-format off
            using trait_type = typename [:trait:];
            // clang-format on
            if constexpr (requires { typename trait_type::allocator_type; }) {
                constexpr auto value = dealias(^^typename trait_type::allocator_type);
                if (allocator_source != std::meta::info{} && found.allocator != value) {
                    option_conflict("allocator_type", allocator_source,
                                    display_string_of(found.allocator), trait,
                                    display_string_of(value));
                }
                found.allocator = value;
                allocator_source = trait;
            }
        }

        return found;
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