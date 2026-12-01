include(FetchContent)
include(CTest)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.16.0.zip
    SYSTEM
)
# googletest is only a test dependency; keep it out of `cmake --install`.
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(rjk_duck_tests test_operators.cpp
    test_construction.cpp
    test_copy_move.cpp
    test_lifetime.cpp
    test_stdlib.cpp
    test_overloads.cpp
    test_variadic_operators.cpp
    test_multiple_traits.cpp
    test_duck_view.cpp
    test_subsumption.cpp
    test_return_deduction.cpp
    test_like.cpp
    test_impl.cpp
    test_access.cpp
    test_rejection.cpp
    test_constexpr.cpp
    allocators/basic.cpp
    allocators/extended_constructor.cpp
    allocators/propagation.cpp
    allocators/pmr.cpp
        allocators/conversion.cpp
        allocators/swap.cpp
        allocators/select_on_copy.cpp
        allocators/valueless.cpp
        allocators/exception_safety.cpp
)

target_compile_options(rjk_duck_tests PRIVATE
    -Werror -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wno-error=maybe-uninitialized)
target_link_libraries(rjk_duck_tests PRIVATE rjk::duck GTest::gtest_main)

if(RJK_DUCK_SANITIZE)
    # The null, alignment and vptr checks are disabled because GCC trunk
    # (seen with 17.0.0 20261025) rejects consteval calls in instrumented
    # code ("call to consteval function ... is not a constant expression",
    # then an ICE in cp_gimplify_expr) in tests/test_duck_view.cpp. Each of
    # the three triggers it on its own. nonnull-attribute and
    # returns-nonnull-attribute are disabled for the same family of bug: they
    # make vtable address comparisons in tests/test_constexpr.cpp "not a
    # constant expression" (seen with 20261004 and 20261101).
    set(RJK_DUCK_SANITIZER_FLAGS
        -fsanitize=address,undefined
        -fno-sanitize=null,alignment,vptr,nonnull-attribute,returns-nonnull-attribute
        -fno-sanitize-recover=undefined
        -fno-omit-frame-pointer)
    target_compile_options(rjk_duck_tests PRIVATE ${RJK_DUCK_SANITIZER_FLAGS})
    target_link_options(rjk_duck_tests PRIVATE ${RJK_DUCK_SANITIZER_FLAGS})
endif()

# Ducks without rjk::rtti must work without RTTI.
add_executable(rjk_duck_tests_no_rtti test_no_rtti.cpp)
target_compile_options(rjk_duck_tests_no_rtti PRIVATE -fno-rtti
    -Werror -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wno-error=maybe-uninitialized)
target_link_libraries(rjk_duck_tests_no_rtti PRIVATE rjk::duck GTest::gtest_main)

# Each file must fail to compile with the given message.
set(RJK_DUCK_COMPILE_FAIL_TESTS
    "member_template|member function templates can't be type-erased"
    "static_member|static member functions can't be type-erased"
    "c_variadic|C-style variadic functions can't be type-erased"
    "data_member|data members other than options aren't allowed"
    "own_type_parameter|a parameter of the trait's own type can't be type-erased"
    "base_member|Trait 'Base' member .*static member functions can't be type-erased")
foreach(entry IN LISTS RJK_DUCK_COMPILE_FAIL_TESTS)
    string(REPLACE "|" ";" parts "${entry}")
    list(GET parts 0 name)
    list(GET parts 1 message)
    add_test(NAME compile_fail.${name}
        COMMAND ${CMAKE_CXX_COMPILER} -std=c++26 -freflection -fsyntax-only
            -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/${name}.cpp)
    set_tests_properties(compile_fail.${name} PROPERTIES PASS_REGULAR_EXPRESSION "${message}")
endforeach()

include(GoogleTest)
gtest_discover_tests(rjk_duck_tests)
gtest_discover_tests(rjk_duck_tests_no_rtti)
