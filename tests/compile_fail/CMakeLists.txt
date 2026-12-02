# Each file must fail to compile with the given message.
set(RJK_DUCK_COMPILE_FAIL_TESTS
    "member_template|member function templates are not allowed in a trait definition"
    "static_member|static member functions are not allowed in a trait definition"
    "c_variadic|C-style variadic functions are not allowed in a trait definition"
    "data_member|data members other than options are not allowed in a trait definition"
    "own_type_parameter|parameters of the trait's own type are not allowed in a trait definition"
    "base_member|Trait 'Base' member .*static member functions are not allowed")

foreach(entry IN LISTS RJK_DUCK_COMPILE_FAIL_TESTS)
    string(REPLACE "|" ";" parts "${entry}")
    list(GET parts 0 name)
    list(GET parts 1 message)
    add_test(NAME compile_fail.${name}
        COMMAND ${CMAKE_CXX_COMPILER} -std=c++26 -freflection -fsyntax-only
            -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/${name}.cpp)
    set_tests_properties(compile_fail.${name} PROPERTIES PASS_REGULAR_EXPRESSION "${message}")
endforeach()
