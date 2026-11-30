cmake_minimum_required(VERSION 3.16)
project(QtUmlScheme LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if(WIN32)
    set(CMAKE_PREFIX_PATH "C:/Qt/5.15.0/msvc2019_64")
else()
    set(Qt5_DIR "/opt/homebrew/opt/qt@5/lib/cmake/Qt5")
endif()

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(QtUmlScheme
    main.cpp
    UmlItem.h
    UmlItem.cpp
    UmlScene.h
    UmlScene.cpp
)

target_link_libraries(QtUmlScheme PRIVATE Qt5::Widgets)
