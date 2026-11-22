cmake_minimum_required(VERSION 3.16)
project(UITest LANGUAGES CXX)

enable_testing()

# 1. Widgets hinzufügen! MainWindow ist ein Widget, Gui allein reicht nicht.
# find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Gui Test Widgets SerialPort)
# REVIEW(33) [FEHLER, Build bricht ab]: Widgets und SerialPort werden nicht gesucht, aber unten gelinkt -> CMake-Fehler "target was not found". Ergänzen: COMPONENTS Gui Test Widgets SerialPort. Nur Qt6 suchen, Qt5 wird nicht unterstützt. Mit REVIEW(20) erledigt sich die ganze Datei fast.
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Gui Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Gui Test)
set(COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../common")

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17) # Tipp: Nutze 17 für modernes Qt/C++
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. Syntax-Fix: Variable ohne ${} definieren!
# Und: Die .ui Datei muss mit rein, damit AUTOUIC die ui_mainwindow.h bauen kann.
set(MAIN_PROJECT_SOURCES
    ../mainwindow.cpp
    ../mainwindow.ui
    # ../../common/common_defs.h
    # ../../common/common_functions.h
)

add_executable(UITest tst_uitest.cpp ${MAIN_PROJECT_SOURCES})

# 3. Verzeichnis angeben, keine Datei!
# target_include_directories erwartet den Ordner, in dem die Header liegen.
target_include_directories(UITest PRIVATE .. ${COMMON_DIR})

# 4. Verlinkung vervollständigen (Widgets und SerialPort)
target_link_libraries(UITest PRIVATE
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::SerialPort
)

add_test(NAME UITest COMMAND UITest)
