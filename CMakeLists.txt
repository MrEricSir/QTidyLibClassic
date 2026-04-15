cmake_minimum_required(VERSION 3.16)

project(QTidyLibClassic VERSION 1.0.0 LANGUAGES CXX C)
# C is needed for TidyLib's .c sources in standalone mode

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

# TidyLib is bundled as a subdirectory for standalone builds,
# or provided by the parent project.
if(NOT TARGET TidyLib)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/external/tidylib-classic/CMakeLists.txt)
        add_subdirectory(external/tidylib-classic)
    else()
        message(FATAL_ERROR "TidyLib not found. Either provide a TidyLib target or "
                "place tidylib sources in external/tidylib-classic/")
    endif()
endif()

add_library(QTidyLibClassic STATIC
    src/QTidyLibClassic.cpp           src/QTidyLibClassic.h
    src/QTidyNode.cpp          src/QTidyNode.h
    src/QTidyAttribute.cpp     src/QTidyAttribute.h
    src/QTidyLibClassicLogging.cpp    src/QTidyLibClassicLogging.h
)

add_library(QTidyLibClassic::QTidyLibClassic ALIAS QTidyLibClassic)

target_include_directories(QTidyLibClassic PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(QTidyLibClassic PUBLIC Qt6::Core PRIVATE TidyLib)

# Tests, coverage, docs only when building standalone
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    enable_testing()
    add_subdirectory(tests)
    add_subdirectory(tools/qtidy)

    # Coverage
    if(ENABLE_COVERAGE)
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            message(STATUS "Code coverage enabled")

            target_compile_options(QTidyLibClassic PRIVATE --coverage -O0 -g)
            target_link_options(QTidyLibClassic PRIVATE --coverage)

            find_program(LCOV_PATH lcov)
            find_program(GENHTML_PATH genhtml)

            if(LCOV_PATH AND GENHTML_PATH)
                add_custom_target(coverage
                    COMMAND ${LCOV_PATH} --directory . --zerocounters
                    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
                    COMMAND ${LCOV_PATH} --directory . --capture --output-file coverage.info
                        --ignore-errors inconsistent,format,gcov,unsupported,unused
                    COMMAND ${LCOV_PATH} --remove coverage.info '/usr/*' '*/Qt/*' '*/test/*' '*_autogen/*'
                        --output-file coverage.info.cleaned
                        --ignore-errors inconsistent,format,gcov,unsupported,unused
                    COMMAND ${GENHTML_PATH} coverage.info.cleaned --output-directory coverage_html
                        --ignore-errors inconsistent,format,unused
                    COMMAND ${LCOV_PATH} --list coverage.info.cleaned
                        --ignore-errors inconsistent,format,gcov,unsupported,unused
                    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
                    COMMENT "Generating coverage report"
                )
            else()
                message(WARNING "lcov or genhtml not found - coverage target not available")
            endif()
        else()
            message(WARNING "Coverage only supported with GCC or Clang")
        endif()
    endif()

    # Documentation
    find_program(QDOC_EXE qdoc)
    if(QDOC_EXE)
        find_program(QMAKE_EXE NAMES qmake6 qmake)
        if(QMAKE_EXE)
            execute_process(COMMAND ${QMAKE_EXE} -query QT_INSTALL_HEADERS OUTPUT_VARIABLE QT_INSTALL_HEADERS OUTPUT_STRIP_TRAILING_WHITESPACE)
            execute_process(COMMAND ${QMAKE_EXE} -query QT_INSTALL_DOCS OUTPUT_VARIABLE QT_INSTALL_DOCS OUTPUT_STRIP_TRAILING_WHITESPACE)
        endif()

        add_custom_target(QTidyLibClassic_docs
            COMMAND ${CMAKE_COMMAND} -E env
                "QT_INSTALL_HEADERS=${QT_INSTALL_HEADERS}"
                "QT_INSTALL_DOCS=${QT_INSTALL_DOCS}"
                ${QDOC_EXE} ${CMAKE_CURRENT_SOURCE_DIR}/docs/qtidylibclassic.qdocconf
                --outputdir ${CMAKE_CURRENT_BINARY_DIR}/docs
            WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
            COMMENT "Generating QDoc documentation"
        )
    endif()
endif()
