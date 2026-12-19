
cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(LdpcMatrixGenerator VERSION 0.1.0 LANGUAGES C CXX)
set(COMPATIBLE_VERSION 0.1.0)

set(PROJECT_RELEASE 1)
set(PROJECT_DESCRIPTION "A generator and tester for LDPC matrix.")

file(MAKE_DIRECTORY "${PROJECT_BINARY_DIR}/generated")
configure_file(
    cmake/project.hpp.in
    ${PROJECT_BINARY_DIR}/generated/project.hpp
    @ONLY
)

include(cmake/Deps.cmake)

add_subdirectory(src)


include(CTest)

if(BUILD_TESTING)
    add_subdirectory(test)
endif ()
