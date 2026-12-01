cmake_minimum_required(VERSION 4.2)
project(Vehicle_imspection)

set(CMAKE_CXX_STANDARD 20)

add_executable(Vehicle_imspection src/main.cpp
        include/InspectionAppointment.h
        include/Car.h
        src/Car.cpp
        src/InspectionAppointment.cpp
        src/InspectionItem.cpp
        include/InspectionItem.h
        src/InspectionSystem.cpp
        include/InspectionSystem.h)

target_include_directories(Vehicle_imspection PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
