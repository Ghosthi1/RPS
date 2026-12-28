cmake_minimum_required(VERSION 4.4)
project(RPS)
set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(dawn_prebuilt
        URL https://github.com/google/dawn/releases/download/v20261221.172529/Dawn-3cc310ee3f687b57d306d3d855551654abbf1a77-ubuntu-latest-Release.tar.gz
)

add_executable(RPS main.cpp)
