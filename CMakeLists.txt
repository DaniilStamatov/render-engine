cmake_minimum_required(VERSION 3.25)

project(render_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_executable(engine engine/src/main.cc  
  engine/src/io/ppm_writer.cc
  engine/src/render/software/rasterizer.cc
)

target_include_directories(engine PRIVATE 
  ${CMAKE_CURRENT_SOURCE_DIR}/engine
)
target_precompile_headers(engine PRIVATE
  <cstddef>
  <cstdint>
  <array>
  <vector>
  <string>
  <cmath>
)

option(BUILD_TESTING "Build the engine tests" OFF)
if(BUILD_TESTING)
  enable_testing()
  find_package(GTest CONFIG REQUIRED)
  include(GoogleTest)

  add_executable(engine_tests
    tests/math_test.cc
    tests/clipping_test.cc
    tests/rasterizer_test.cc
    engine/src/render/software/rasterizer.cc
  )
  target_include_directories(engine_tests PRIVATE engine)
  target_link_libraries(engine_tests PRIVATE GTest::gtest_main)
  gtest_discover_tests(engine_tests)
endif()
