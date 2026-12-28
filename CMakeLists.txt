cmake_minimum_required(VERSION 3.27)
project(Problem_Solving)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mavx2 -mbmi -mbmi2 -mlzcnt -mpopcnt")
set(CMAKE_CXX_STANDARD 23)

add_executable(Problem_Solving
        "Trees and XOR Queries Again.cpp"

        #        "Yet Another String Matching Problem.cpp"
        #        "Xor Spanning Tree.cpp"
        #        "Adaptive Shield Calibration.cpp"

)
