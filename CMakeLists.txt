cmake_minimum_required(VERSION 3.16)
project(HVH LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(HVH_ENABLE_ASAN "Build with AddressSanitizer" OFF)
option(HVH_ENABLE_VALGRIND "Build with debug information for Valgrind" OFF)
option(HVH_ENABLE_GCOV "Build with gcov coverage instrumentation" OFF)

if((HVH_ENABLE_ASAN AND HVH_ENABLE_VALGRIND)
    OR (HVH_ENABLE_ASAN AND HVH_ENABLE_GCOV)
    OR (HVH_ENABLE_VALGRIND AND HVH_ENABLE_GCOV))
    message(FATAL_ERROR "Enable only one of HVH_ENABLE_ASAN, HVH_ENABLE_VALGRIND, or HVH_ENABLE_GCOV")
endif()

if(HVH_ENABLE_ASAN OR HVH_ENABLE_VALGRIND OR HVH_ENABLE_GCOV)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        message(FATAL_ERROR "Instrumentation options require GCC or Clang")
    endif()
    add_compile_options(-g -fno-omit-frame-pointer)
endif()

if(HVH_ENABLE_ASAN)
    add_compile_options(-fsanitize=address)
    add_link_options(-fsanitize=address)
endif()

if(HVH_ENABLE_GCOV)
    if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        message(FATAL_ERROR "HVH_ENABLE_GCOV requires GCC")
    endif()
    add_compile_options(--coverage -O0)
    add_link_options(--coverage)
endif()

# Release by default: no optimization (-O0), but stripped. Use -DCMAKE_BUILD_TYPE=Debug for gdb.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "-O0")

# Put ./main in the project root
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

# ---- Boost.Beast (header-only), installed by scripts/install_boost.sh ----
set(BOOST_DIR ${CMAKE_SOURCE_DIR}/third_party/boost)
if(NOT EXISTS ${BOOST_DIR}/include/boost/beast.hpp)
    message(FATAL_ERROR "Boost not found in ${BOOST_DIR}. Run ./scripts/install_boost.sh once")
endif()
find_package(Threads REQUIRED)

# ---- nlohmann/json (apt install nlohmann-json3-dev) ----
find_package(nlohmann_json 3.9 REQUIRED)

# ---- Sources in Source/, headers in Headers/ ----
file(GLOB_RECURSE ALL_SRCS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/Source/*.cpp)
set(MAIN_SRC ${CMAKE_SOURCE_DIR}/Source/main.cpp)
list(REMOVE_ITEM ALL_SRCS ${MAIN_SRC})

# ---- Project code shared by the app and the tests (everything but main.cpp) ----
add_library(hvh_core STATIC ${ALL_SRCS})
target_include_directories(hvh_core PUBLIC ${CMAKE_SOURCE_DIR}/Headers)
target_include_directories(hvh_core SYSTEM PUBLIC ${BOOST_DIR}/include)
target_compile_options(hvh_core PUBLIC -Wall -Wextra
    $<$<CONFIG:Release>:-ffunction-sections -fdata-sections>)
target_link_libraries(hvh_core PUBLIC nlohmann_json::nlohmann_json Threads::Threads)

# ---- App ----
add_executable(main ${MAIN_SRC})
target_link_libraries(main PRIVATE hvh_core)
target_link_options(main PRIVATE $<$<CONFIG:Release>:-Wl,--gc-sections>)
if(NOT HVH_ENABLE_ASAN AND NOT HVH_ENABLE_VALGRIND AND NOT HVH_ENABLE_GCOV)
    target_link_options(main PRIVATE $<$<CONFIG:Release>:-s>)
endif()

# ---- Tests (GoogleTest) ----
file(GLOB TEST_SRCS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/*.cpp)
if(HVH_ENABLE_GCOV)
    find_package(GTest REQUIRED)
else()
    find_package(GTest)
endif()
if(GTest_FOUND AND TEST_SRCS)
    enable_testing()
    add_executable(run_tests ${TEST_SRCS})
    set_target_properties(run_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
    target_link_libraries(run_tests PRIVATE hvh_core GTest::gtest_main)
    if(HVH_ENABLE_GCOV)
        include(GoogleTest)
        gtest_discover_tests(run_tests)
        find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)
        add_custom_target(coverage
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/scripts/coverage.py"
                    "${CMAKE_CTEST_COMMAND}" ${ALL_SRCS} ${TEST_SRCS}
            DEPENDS run_tests
            WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
            USES_TERMINAL VERBATIM)
    else()
        add_test(NAME all_tests COMMAND run_tests)
    endif()
endif()

# Each WebSocket fixture needs a fresh controller and an OS-assigned port.
add_executable(ws_test_server EXCLUDE_FROM_ALL websocket/client/test_server.cpp)
target_link_libraries(ws_test_server PRIVATE hvh_core)
set_target_properties(ws_test_server PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
add_custom_target(websocket_tests
    COMMAND node run-tests.js "$<TARGET_FILE:ws_test_server>"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/websocket/client"
    DEPENDS ws_test_server
    USES_TERMINAL VERBATIM)

if(HVH_ENABLE_GCOV)
    add_custom_target(websocket_coverage
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/scripts/coverage.py"
                --websocket "$<TARGET_FILE:ws_test_server>" ${ALL_SRCS}
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        DEPENDS ws_test_server
        USES_TERMINAL VERBATIM)
endif()
