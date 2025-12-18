cmake_minimum_required(VERSION 3.16)
project(FidelityApp)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

add_executable(FidelityApp 
    src/main.cpp 
    src/Database.cpp
    src/MainWindow.cpp
    src/UserRegistration.cpp
    src/ProductRegistration.cpp
    src/AddPurchase.cpp
    src/UserDetails.cpp
    src/EditData.cpp
    include/MainWindow.h
    include/UserRegistration.h
    include/ProductRegistration.h
    include/AddPurchase.h
    include/UserDetails.h
    include/EditData.h
    resources/resources.qrc
)

target_include_directories(FidelityApp PRIVATE include)
target_link_libraries(FidelityApp Qt6::Widgets Qt6::Sql)