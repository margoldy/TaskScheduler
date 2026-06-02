cmake_minimum_required(VERSION 3.10)
project(TaskScheduler VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include_directories(${CMAKE_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/Command.cpp
    src/Task.cpp
    src/Scheduler.cpp
    src/DependencyManager.cpp
    src/Logger.cpp
    src/DevMode.cpp
    src/TaskMode.cpp     
    src/AutoMode.cpp
      
)

add_executable(task_scheduler ${SOURCES})


