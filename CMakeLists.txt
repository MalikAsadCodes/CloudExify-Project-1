cmake_minimum_required(VERSION 3.16)
project(CloudExifyNeonNumberArena VERSION 2.0 LANGUAGES CXX)

add_executable(number_guesser main.cpp)
target_compile_features(number_guesser PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(number_guesser PRIVATE /W4)
else()
    target_compile_options(number_guesser PRIVATE -Wall -Wextra -pedantic)
endif()
