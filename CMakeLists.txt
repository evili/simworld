cmake_minimum_required(VERSION 3.15)
project(world VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(spdlog REQUIRED)

# Configure a version header from include/version.h.in -> <build>/version.h
configure_file(include/version.h.in ${CMAKE_CURRENT_BINARY_DIR}/version.h @ONLY)

add_executable(world src/main.cpp src/World.cpp src/Thing.cpp src/Moss.cpp)

target_include_directories(world PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(world PRIVATE spdlog::spdlog $<$<BOOL:${MINGW}>:ws2_32>)


install(TARGETS world RUNTIME DESTINATION bin)

# --- Testing --------------------------------------------------------------
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
  include(CTest)
  include(FetchContent)

  FetchContent_Declare(
    catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.4.0
  )
  FetchContent_MakeAvailable(catch2)

  add_executable(world_tests tests/test_example.cpp)
  target_link_libraries(world_tests PRIVATE Catch2::Catch2WithMain)
  target_include_directories(world_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}
  )

  include(CTest)
  include(Catch)
  catch_discover_tests(world_tests)
endif()

