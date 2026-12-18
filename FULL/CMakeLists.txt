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
    src/utils/hutils_text.cpp
    src/calculatorwidget.h
    src/calculatorwidget.cpp
    src/calculatorwidget.ui
)

set_target_properties(vsmetal PROPERTIES WIN32_EXECUTABLE TRUE)

if(WIN32)
    target_sources(vsmetal PRIVATE src/app.rc)
endif()
if(APPLE)
    set(MAC_ICON ${CMAKE_CURRENT_SOURCE_DIR}/src/assets/app.icns)
    target_sources(vsmetal PRIVATE ${MAC_ICON})
    set_source_files_properties(${MAC_ICON} PROPERTIES
        MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(vsmetal PROPERTIES
        MACOSX_BUNDLE_ICON_FILE app.icns)
endif()

file(GLOB ICONS CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    src/assets/app.ico
    src/assets/ingots/*.png
    src/assets/bits/*.png)
qt_add_resources(vsmetal "icons" PREFIX "/" BASE src/assets FILES ${ICONS})

target_include_directories(vsmetal PRIVATE include)
target_link_libraries(vsmetal PRIVATE Qt6::Widgets)

add_custom_command(TARGET vsmetal POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/alloy_table.json"
        "$<TARGET_FILE_DIR:vsmetal>/alloy_table.json"
)

if(APPLE)
    set_target_properties(vsmetal PROPERTIES MACOSX_BUNDLE TRUE)

    add_custom_command(TARGET vsmetal POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:vsmetal>/../Resources"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/alloy_table.json"
            "$<TARGET_FILE_DIR:vsmetal>/../Resources/alloy_table.json"
    )
endif()