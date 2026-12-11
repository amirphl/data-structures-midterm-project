cmake_minimum_required(VERSION 3.16)
project(data_structures_midterm_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(services Service.cpp Agency.cpp Order.cpp)
target_include_directories(services PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(services PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall;-Wextra;-Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

add_executable(project1 main.cpp)
target_link_libraries(project1 PRIVATE services)

include(CTest)
if(BUILD_TESTING)
    add_executable(smoke_test tests/SmokeTest.cpp)
    target_link_libraries(smoke_test PRIVATE services)
    add_test(NAME smoke_test COMMAND smoke_test)
    add_test(NAME cli_smoke COMMAND ${CMAKE_COMMAND}
        -DPROGRAM=$<TARGET_FILE:project1>
        -DINPUT_FILE=${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_input.txt
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/CliSmoke.cmake)
endif()
