cmake_minimum_required(VERSION 3.0)
project(TemaLab2C++)

set(CMAKE_CXX_STANDARD 17)

add_executable(Dynamic
        Dynamic/main.cpp
        Dynamic/Sequential.cpp
        Dynamic/Horizontal.cpp
)

add_custom_command(TARGET Dynamic POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:Dynamic> $<TARGET_FILE_DIR:Dynamic>
        COMMAND_EXPAND_LISTS
)

set(CMAKE_GENERATOR_PLATFORM x64)

