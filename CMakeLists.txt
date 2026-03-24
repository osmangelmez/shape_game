cmake_minimum_required(VERSION 3.10.0)
project(shape_game VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SFML_DIR "/home/osmangelmez/sdks/SFML-2.6.0/lib/cmake/SFML/")
set(CMAKE_INSTALL_RPATH "/home/osmangelmez/sdks/SFML-2.6.0/lib/")
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

add_executable(shape_game Entity.cpp EntityManager.cpp Game.cpp Vec2.cpp main.cpp)

# Link the libraries
# On Linux, this automatically handles the -lsfml flags
target_link_libraries(shape_game sfml-graphics sfml-window sfml-system)