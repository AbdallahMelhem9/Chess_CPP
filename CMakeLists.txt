cmake_minimum_required(VERSION 3.10)

project(chess_game_console)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(chess_game_console
    main.cpp
    Board.cpp
    Pawn.cpp
    Rook.cpp
    Knight.cpp
    Bishop.cpp
    Queen.cpp
    King.cpp
    Database.cpp
    Menu.cpp
)


# Create the executable
#add_executable(chess_game_console ${SOURCES})
