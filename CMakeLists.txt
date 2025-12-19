set(NAME dnTest)

cmake_minimum_required(VERSION 4.0)
project(${NAME})

set(CMAKE_CXX_STANDARD 20)

# Add files
file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS source/*.cpp)

# Main library
add_library(${NAME} STATIC ${SOURCE_FILES})

# Add include
target_include_directories(${NAME} PUBLIC include)

if(DEFINED DN_TEST_SOURCES)
    add_executable(execDnTest ${DN_TEST_SOURCES})
    target_include_directories(execDnTest PRIVATE test/include)
    if(dnLog)
        message("Found dnLog. Linking.")
        target_link_libraries(execDnTest PRIVATE dnLog)
    else(dnLog)
        message("Could not find dnLog. Skipping.")
    endif(dnLog)
endif(DEFINED DN_TEST_SOURCES)
