cmake_minimum_required(VERSION 3.14)
project(RationalProject)

# Використовуємо стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Збирання основної програми (якщо у вас є main.cpp)
add_executable(main_app main.cpp LongLong.cpp Rational.cpp)

# --- Налаштування Google Test ---
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/release-1.12.1.zip
)
# Запобігає конфліктам на Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# 2. Збирання тестів (UnitTest.cpp замість main.cpp)
add_executable(unit_tests UnitTest.cpp LongLong.cpp Rational.cpp)

# Підключаємо бібліотеки Google Test до нашого тестового файлу
target_link_libraries(unit_tests GTest::gtest_main)

# Вмикаємо підтримку тестування в CMake
include(GoogleTest)
gtest_discover_tests(unit_tests)