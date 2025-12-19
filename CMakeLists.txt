set(NAME dnTest)
cmake_minimum_required(VERSION 4.0)
project(${NAME})

set(CMAKE_CXX_STANDARD 20)

add_executable(execDnTest source/test.cpp)
target_include_directories(execDnTest PRIVATE include)

include(CheckLibraryExists)
if(TARGET dnLog)
    message("Found dnLog. Linking.")
    target_link_libraries(execDnTest PRIVATE dnLog)
else(TARGET dnLog)
    message("Could not find dnLog. Skipping.")
endif(TARGET dnLog)
