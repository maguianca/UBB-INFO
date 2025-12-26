cmake_minimum_required(VERSION 3.0)
project(TemaLab1C__)

set(CMAKE_CXX_STANDARD 17)

add_executable(Dynamic
        Dynamic/main.cpp
        Dynamic/Sequential.cpp
        Dynamic/Horizontal.cpp
        Dynamic/Vertical.cpp
        Dynamic/Delta.cpp
        Dynamic/Block.cpp
)
add_executable(Memory2
        Memory2/main.cpp
)
add_custom_target(bench
        COMMAND pwsh -File ${CMAKE_SOURCE_DIR}/scripts/bench.ps1
        WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        COMMENT "Running PowerShell benchmark"
)
set(CMAKE_GENERATOR_PLATFORM x64)
