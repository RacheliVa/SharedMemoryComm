cmake_minimum_required(VERSION 4.1)
project(untitled)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled main.cpp
        KernelMemory.cpp
        KernelMemory.h
        RegistryEntry.h
        Manager.cpp
        Manager.h
        ApplicationProcess.cpp
        ApplicationProcess.h)
