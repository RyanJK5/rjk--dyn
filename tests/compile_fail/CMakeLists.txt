# Each file must fail to compile with output matching the regex in its "// error: " line.
set(compile_fail_tests
    member_template
    static_member
    c_variadic
    data_member
    nonstatic_options
    option_conflict
    two_options
    lookup_rule_conflict
    satisfies_invalid_trait
    destructor
    covariant_invalid_trait
    own_type_parameter
    base_member)

foreach(name IN LISTS compile_fail_tests)
    set(source ${CMAKE_CURRENT_SOURCE_DIR}/${name}.cpp)
    # Re-run CMake when a file's expected message changes.
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${source})
    file(STRINGS ${source} expected REGEX "^// error: " LIMIT_COUNT 1)
    string(REPLACE "// error: " "" expected "${expected}")

    add_test(NAME compile_fail.${name}
        COMMAND ${CMAKE_CXX_COMPILER} $<TARGET_PROPERTY:rjk_duck,INTERFACE_COMPILE_OPTIONS>
            -I${PROJECT_SOURCE_DIR}/include -fsyntax-only ${source}
        COMMAND_EXPAND_LISTS)
    set_tests_properties(compile_fail.${name} PROPERTIES PASS_REGULAR_EXPRESSION "${expected}")
endforeach()
