cmake_minimum_required(VERSION 3.20)
project(rubiks_cube_solver)

set(CMAKE_CXX_STANDARD 14)

find_package(OpenCV REQUIRED)

include_directories(Model Scanner)

add_executable(rubiks_cube_solver
        main.cpp
        Model/RubiksCube.cpp
        Model/math.cpp
        Model/RubiksCube3dArray.cpp
        Scanner/CubeScanner.cpp
        PatternDatabases/NibbleArray.cpp
        PatternDatabases/PatternDatabase.cpp
        PatternDatabases/CornerPatternDatabase.cpp
        PatternDatabases/CornerDBMaker.cpp
)

target_link_libraries(rubiks_cube_solver ${OpenCV_LIBS})
