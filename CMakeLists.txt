cmake_minimum_required(VERSION 4.3)
project(CS210_Assignments)

set(CMAKE_CXX_STANDARD 20)

include_directories("Linked List")

add_executable(Assignment_3
        "Linked List/main.cpp"
)

add_executable(PA1_Uno_Turn_Order
        "Uno Turn Order/main.cpp"
)

add_subdirectory("Text Based RPG")
add_subdirectory("Six Degrees of SDSU")
