find_package(Qt6 REQUIRED COMPONENTS Test)

set(CMAKE_AUTOMOC ON)

qt_add_executable(tst_qtidylibclassic
    tst_qtidylibclassic.cpp
)

target_link_libraries(tst_qtidylibclassic PRIVATE
    QTidyLibClassic
    Qt6::Test
)

# Apply coverage flags to the test binary.
if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tst_qtidylibclassic PRIVATE --coverage -O0 -g)
    target_link_options(tst_qtidylibclassic PRIVATE --coverage)
endif()

add_test(NAME QTidyLibClassic COMMAND tst_qtidylibclassic)

# Comparison tests: run both system tidy and qtidy, compare output.
# These tests only work against the classic TidyLib-based tidy (macOS ships
# /usr/bin/tidy built on the same 2006-era library). Modern HTML Tidy 5.x
# (the version packaged on Linux) is a different codebase with different output.
find_program(TIDY_EXECUTABLE tidy)

if(APPLE AND NOT TIDY_EXECUTABLE)
    message(FATAL_ERROR "Could not find /usr/bin/tidy. "
            "The qtidy comparison tests require the classic tidy binary.")
endif()

if(TIDY_EXECUTABLE)
    set(TEST_DATA_DIR ${CMAKE_CURRENT_SOURCE_DIR}/data)

    macro(add_tidy_comparison_test NAME ARGS INPUT)
        add_test(
            NAME qtidy_vs_tidy_${NAME}
            COMMAND ${CMAKE_COMMAND}
                -DTIDY_EXE=${TIDY_EXECUTABLE}
                -DQTIDY_EXE=$<TARGET_FILE:qtidy>
                -DARGS=${ARGS}
                -DINPUT=${TEST_DATA_DIR}/${INPUT}
                -P ${CMAKE_CURRENT_SOURCE_DIR}/compare_tidy.cmake
        )
    endmacro()

    add_tidy_comparison_test(simple_default "" simple.html)
    # Note: -i (indent) is skipped because system tidy uses "auto" indent
    # while QTidyLibClassic::setIndent(true) uses "yes" (full) indent.
    add_tidy_comparison_test(simple_wrap "-w;80" simple.html)
    add_tidy_comparison_test(simple_asxhtml "-asxhtml" simple.html)
    add_tidy_comparison_test(simple_clean "-c" simple.html)
    add_tidy_comparison_test(simple_numeric "-n" simple.html)
    add_tidy_comparison_test(simple_upper "-u;--output-html;yes" simple.html)
    add_tidy_comparison_test(malformed_default "" malformed.html)
    add_tidy_comparison_test(malformed_asxhtml "-asxhtml" malformed.html)
    add_tidy_comparison_test(entities_numeric "-n" entities.html)
    add_tidy_comparison_test(unicode_utf8 "-utf8" unicode.html)
    add_tidy_comparison_test(comments_hide "--hide-comments;yes" comments.html)
    add_tidy_comparison_test(microsoft_bare "-b" microsoft.html)
endif()
