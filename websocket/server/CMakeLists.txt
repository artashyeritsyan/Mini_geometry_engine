cmake_minimum_required(VERSION 3.16)
project(websocket_server CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Boost.JSON needs Boost 1.75+. If it isn't installed, download Boost (first build only).
find_package(Boost 1.75 QUIET COMPONENTS json)
if(Boost_FOUND)
  set(BOOST_TARGETS Boost::headers Boost::json)
else()
  message(STATUS "Boost 1.75+ not found, downloading it (this takes a few minutes)")
  include(FetchContent)
  set(BOOST_INCLUDE_LIBRARIES beast json)
  FetchContent_Declare(Boost
    URL https://github.com/boostorg/boost/releases/download/boost-1.87.0/boost-1.87.0-cmake.tar.xz
    URL_HASH SHA256=7da75f171837577a52bbf217e17f8ea576c7c246e4594d617bfde7fafd408be5)
  FetchContent_MakeAvailable(Boost)
  set(BOOST_TARGETS Boost::beast Boost::json)
endif()

find_package(Threads REQUIRED)

add_executable(server main.cpp WebSocketServer.cpp Session.cpp)
target_compile_options(server PRIVATE -Wall -Wextra)
target_link_libraries(server PRIVATE ${BOOST_TARGETS} Threads::Threads)
