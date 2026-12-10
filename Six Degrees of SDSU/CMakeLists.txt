cmake_minimum_required(VERSION 3.20)
project(Six_Degrees_of_SDSU)

set(CMAKE_CXX_STANDARD 20)

add_executable(Six_Degrees_of_SDSU
        main.cpp
        Network.cpp
)

set_target_properties(Six_Degrees_of_SDSU PROPERTIES OUTPUT_NAME network)

# Copy the network files next to the program so ./network can find them.
configure_file(sdsu_network.txt sdsu_network.txt COPYONLY)
configure_file(bad_network.txt bad_network.txt COPYONLY)
configure_file(my_network.txt my_network.txt COPYONLY)
configure_file(harness_input.txt harness_input.txt COPYONLY)
