cmake_minimum_required(VERSION 3.28)
project(myfs)

set(CMAKE_CXX_STANDARD 20)

add_executable(myfs
        blkdev.cpp
        blkdev.h
        myfs.cpp
        myfs.h
        myfs_main.cpp
        vfs.cpp
        vfs.h
        )
