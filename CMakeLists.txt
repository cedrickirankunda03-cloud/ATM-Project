cmake_minimum_required(VERSION 3.14)
project(ATM_Project VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include)

set(MAIN_SOURCES
    src/main.cpp
    src/atm.cpp
    src/Account.cpp
    src/Transaction.cpp
    src/Bank.cpp
    src/VoiceGuidance.cpp
)

add_executable(ATM_Project ${MAIN_SOURCES})

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
set(TEST_SOURCES
    tests/test_atm.cpp
    src/atm.cpp
    src/Account.cpp
    src/Transaction.cpp
    src/Bank.cpp
    src/VoiceGuidance.cpp
)

add_executable(ATM_Tests ${TEST_SOURCES})
target_link_libraries(ATM_Tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(ATM_Tests)