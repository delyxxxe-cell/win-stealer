cmake_minimum_required(VERSION 3.20)
project(stealer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(stealer
    src/main.cpp
    src/utils.cpp
    src/stealth.cpp
    src/collectors.cpp
    src/zip.cpp
    src/exfil.cpp
    third_party/miniz.c
)

target_link_libraries(stealer PRIVATE winhttp shlwapi shell32)
target_compile_definitions(stealer PRIVATE UNICODE _UNICODE)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(STATUS "Building x64")
else()
    message(STATUS "Building x86")
endif()
