cmake_minimum_required(VERSION 3.16)
project(VirtuaLuma VERSION 0.0.1 LANGUAGES CXX)

option(VIRTUALUMA_BUILD_TESTS "Enable the built-in self-test" ON)

add_executable(virtualuma
    src/main.cpp
    src/adapter.cpp
)
target_include_directories(virtualuma PRIVATE include)
target_compile_features(virtualuma PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(virtualuma PRIVATE /W4 /permissive-)
else()
    target_compile_options(virtualuma PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(VIRTUALUMA_BUILD_TESTS)
    enable_testing()

    add_test(NAME virtualuma_self_test COMMAND virtualuma --self-test)

    add_executable(virtualuma_adapter_test
        tests/adapter_test.cpp
        src/adapter.cpp
    )
    target_include_directories(virtualuma_adapter_test PRIVATE include)
    target_compile_features(virtualuma_adapter_test PRIVATE cxx_std_17)
    add_test(NAME virtualuma_adapter_test COMMAND virtualuma_adapter_test)
endif()

install(TARGETS virtualuma RUNTIME DESTINATION bin)
