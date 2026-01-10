cmake_minimum_required (VERSION 3.16)

include(FetchContent)

FetchContent_Declare(
  libnpy
  GIT_REPOSITORY https://github.com/matajoh/libnpy
  GIT_TAG        15bb2b66228d01ce47e2039bf39a4b4feca1a4bb
)


FetchContent_MakeAvailable(libnpy)

project(libnpy-crc-mismatch)

add_executable (libnpy-crc-mismatch source.cpp)
set_property(TARGET libnpy-crc-mismatch PROPERTY CXX_STANDARD 20)

target_link_libraries("libnpy-crc-mismatch" PRIVATE npy::npy)
