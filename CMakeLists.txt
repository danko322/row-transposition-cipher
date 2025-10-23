cmake_minimum_required(VERSION 3.10)
project(TranspositionCipher)

add_executable(cipher_program main.cpp cipher.cpp)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)