cmake_minimum_required(VERSION 3.10)

project(NBody_MPI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(nbody_seq
    src/main.cpp
    src/Simulation.cpp
)

find_package(MPI REQUIRED)

add_executable(mpi_hello
    src/mpi_hello.cpp
)

add_executable(nbody_mpi
    src/main_mpi.cpp
)

target_include_directories(nbody_mpi PRIVATE include)

target_link_libraries(nbody_mpi PRIVATE MPI::MPI_CXX)

target_link_libraries(mpi_hello PRIVATE MPI::MPI_CXX)

target_include_directories(nbody_seq PRIVATE include)

add_executable(nbody_mpi_ring
    src/main_mpi_ring.cpp
)

target_include_directories(nbody_mpi_ring PRIVATE include)

target_link_libraries(nbody_mpi_ring PRIVATE MPI::MPI_CXX)