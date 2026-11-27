cmake_minimum_required(VERSION 3.12.0)
project(Project06 LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LAPACK_DEPS REQUIRED IMPORTED_TARGET openblas lapacke)

set(TARGETS main mainA mainB)

foreach(tgt IN LISTS TARGETS)
  add_executable(${tgt} src/main.cpp)
  target_compile_features(${tgt} PRIVATE cxx_std_17)
  target_link_libraries(${tgt} PRIVATE PkgConfig::LAPACK_DEPS)
endforeach()

target_compile_definitions(main PRIVATE DATA_POINTS=8 UNKNOWN_COEFFICIENTS=6)
target_compile_definitions(mainA PRIVATE DATA_POINTS=30 UNKNOWN_COEFFICIENTS=10)
target_compile_definitions(mainB PRIVATE DATA_POINTS=30 UNKNOWN_COEFFICIENTS=20)
