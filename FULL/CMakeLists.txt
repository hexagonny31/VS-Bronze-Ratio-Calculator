cmake_minimum_required(VERSION 3.16)
project(vsmetal LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

if(WIN32 AND NOT DEFINED CMAKE_PREFIX_PATH)
    set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/mingw_64")
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(vsmetal
    src/main.cpp
    src/calculations.cpp
    src/alloy_table.cpp
    src/utils/hutils_system.cpp
    src/utils/hutils_table.cpp
    src/utils/hutils_text.cpp
    src/calculatorwidget.h
    src/calculatorwidget.cpp
    src/calculatorwidget.ui
)

file(GLOB ICONS CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    src/assets/app.ico
    src/assets/ingots/*.png
    src/assets/bits/*.png)
qt_add_resources(vsmetal "icons" PREFIX "/" BASE src/assets FILES ${ICONS})

target_include_directories(vsmetal PRIVATE include)
target_link_libraries(vsmetal PRIVATE Qt6::Widgets)