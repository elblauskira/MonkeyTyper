cmake_minimum_required(VERSION 3.21)
project(MonkeyTyper)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        sfml
        GIT_REPOSITORY https://github.com/sfml/sfml
        GIT_TAG 2.6.1
)

FetchContent_Declare(
        fmt
        GIT_REPOSITORY https://github.com/fmtlib/fmt
        GIT_TAG 10.2.1
)

FetchContent_MakeAvailable(sfml)
FetchContent_MakeAvailable(fmt)

add_executable(MonkeyTyper
        src/main.cpp
        src/Game.cpp
        src/Menu.cpp
        src/Word.cpp
        src/GameConfig.cpp
        src/WordManager.cpp
)

target_link_libraries(MonkeyTyper sfml-graphics fmt sfml-audio)
