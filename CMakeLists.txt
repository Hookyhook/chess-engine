cmake_minimum_required(VERSION 3.15) # Note: 4.2.3 does not exist yet; 3.25+ is standard for modern C++
project("chess-engine" LANGUAGES CXX)

# Force strict C++ standard compliance without GNU/Compiler extensions
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Force the build type to Debug if none is specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Define the executable target using game.cpp
add_executable(chess-engine game.cpp)

# Apply strict warning flags to the target
target_compile_options(chess-engine PRIVATE 
    -Wall 
    -Wextra 
    -Wconversion 
    -Wsign-conversion
    -Werror             # Turn all the above into build-stopping errors
    -Wshadow            # (Bonus) Warns if a local variable hides another variable
    -Wnon-virtual-dtor  # (Bonus) Catches safe OOP bugs (better than -Weffc++)
)

