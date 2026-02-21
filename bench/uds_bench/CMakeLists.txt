
cmake_minimum_required(VERSION 3.16)
project(uds_bench_mock C)
set(CMAKE_C_STANDARD 11)
add_executable(uds-cli src/main.c src/cli.c src/udsc.c src/mock_link.c)
target_include_directories(uds-cli PUBLIC include)
