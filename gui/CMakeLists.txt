cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME Nexus-RFID-Tool_GUI)
project(${PROJECT_NAME} VERSION 0.1 LANGUAGES CXX)

# REVIEW(19): Qt 6 braucht C++17. Es baut nur, weil Qt das selbst hochsetzt. Ehrlich 17 eintragen (der Test nutzt schon 17).
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../common")

find_package(Qt6 REQUIRED COMPONENTS Widgets SerialPort)

qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    # REVIEW(20): common_functions.h fehlt in der Liste. Besser: GUI-Logik ohne Fenster (Rahmen bauen, CRC, Parser) in eine kleine Bibliothek (qt_add_library) auslagern. Dann linken App und Tests dieselbe Bibliothek, und gui/test braucht keine eigenen Quellpfade. Test per add_subdirectory(test) einbinden.
    ${COMMON_DIR}/common_defs.h
)
target_include_directories(${PROJECT_NAME} PRIVATE ${COMMON_DIR})
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::SerialPort)

set_target_properties(${PROJECT_NAME} PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
