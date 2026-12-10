cmake_minimum_required(VERSION 3.16)
project(HVH LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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

# ---- Sources: every .cpp except websocket/, third_party/, tests/ and build dirs ----
file(GLOB_RECURSE ALL_SRCS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/*.cpp)
list(FILTER ALL_SRCS EXCLUDE REGEX "^${CMAKE_SOURCE_DIR}/(websocket|third_party|tests|build[^/]*)/")
set(MAIN_SRC ${CMAKE_SOURCE_DIR}/main.cpp)
list(REMOVE_ITEM ALL_SRCS ${MAIN_SRC})

# Include dirs: the root plus every folder that holds a .hpp
file(GLOB_RECURSE ALL_HDRS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/*.hpp)
list(FILTER ALL_HDRS EXCLUDE REGEX "^${CMAKE_SOURCE_DIR}/(websocket|third_party|build[^/]*)/")
set(INC_DIRS ${CMAKE_SOURCE_DIR})
foreach(hdr ${ALL_HDRS})
    get_filename_component(dir ${hdr} DIRECTORY)
    list(APPEND INC_DIRS ${dir})
endforeach()
list(REMOVE_DUPLICATES INC_DIRS)

# ---- Project code shared by the app and the tests (everything but main.cpp) ----
add_library(hvh_core STATIC ${ALL_SRCS})
target_include_directories(hvh_core PUBLIC ${INC_DIRS})
target_include_directories(hvh_core SYSTEM PUBLIC ${BOOST_DIR}/include)
target_compile_options(hvh_core PUBLIC -Wall -Wextra
    $<$<CONFIG:Release>:-ffunction-sections -fdata-sections>)
target_link_libraries(hvh_core PUBLIC nlohmann_json::nlohmann_json Threads::Threads)

# ---- App ----
add_executable(main ${MAIN_SRC})
target_link_libraries(main PRIVATE hvh_core)
target_link_options(main PRIVATE $<$<CONFIG:Release>:-s -Wl,--gc-sections>)

# ---- Tests (GoogleTest) ----
file(GLOB TEST_SRCS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/*.cpp)
find_package(GTest)
if(GTest_FOUND AND TEST_SRCS)
    enable_testing()
    add_executable(run_tests ${TEST_SRCS})
    set_target_properties(run_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
    target_link_libraries(run_tests PRIVATE hvh_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(run_tests)
endif()
