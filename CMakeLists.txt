cmake_minimum_required(VERSION 4.3)
project(AhhZombies)

set(CMAKE_CXX_STANDARD 20)

add_executable(AhhZombies main.cpp
        Organism.h
        GameSpecs.h
        City.h
        City.cpp
        Organism.cpp
        Zombie.cpp
        Human.cpp
        Human.h
        Zombie.h
        Color.h
        Color.cpp)
