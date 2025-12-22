cmake_minimum_required(VERSION 3.16)
project(FidelityApp)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_PREFIX_PATH "C:/Qt/6.5.0/msvc2019_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql Core Gui)
find_package(Qt6 OPTIONAL_COMPONENTS PrintSupport)

set(CMAKE_AUTOMOC OFF)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC OFF)

add_executable(FidelityApp 
    src/main.cpp 
    src/Database.cpp
    src/MainWindow.cpp
    src/UserRegistration.cpp
    src/ProductRegistration.cpp
    src/AddPurchase.cpp
    src/UserDetails.cpp
    src/EditData.cpp
    src/Flowers.cpp
    src/FlowersManagement.cpp
    src/moc_MainWindow.cpp
    src/moc_UserRegistration.cpp
    src/moc_ProductRegistration.cpp
    src/moc_AddPurchase.cpp
    src/moc_UserDetails.cpp
    src/moc_EditData.cpp
    src/moc_Flowers.cpp
    src/moc_FlowersManagement.cpp
    include/MainWindow.h
    include/UserRegistration.h
    include/ProductRegistration.h
    include/AddPurchase.h
    include/UserDetails.h
    include/EditData.h
    include/Flowers.h
    include/FlowersManagement.h
    resources/resources.qrc
)

target_include_directories(FidelityApp PRIVATE include)
target_link_libraries(FidelityApp Qt6::Widgets Qt6::Sql)
if(Qt6PrintSupport_FOUND)
    target_link_libraries(FidelityApp Qt6::PrintSupport)
    target_compile_definitions(FidelityApp PRIVATE HAS_PRINT_SUPPORT)
endif()