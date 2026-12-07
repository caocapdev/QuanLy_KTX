cmake_minimum_required(VERSION 3.16)
project(QuanLyKTX_KhuB VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(QuanLyKTX_KhuB
    main.cpp
    src/Models.h
    src/core/FileManager.h
    src/core/FileManager.cpp
    src/core/ToaNhaManager.h
    src/core/ToaNhaManager.cpp
    src/core/PhongManager.h
    src/core/PhongManager.cpp
    src/core/SinhVienManager.h
    src/core/SinhVienManager.cpp
    src/core/HoaDonManager.h
    src/core/HoaDonManager.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/TabTemplate.h
    src/ui/TabTemplate.cpp
    src/ui/TabToaNha.h
    src/ui/TabToaNha.cpp
    src/ui/TabPhong.h
    src/ui/TabPhong.cpp
    src/ui/TabSinhVien.h
    src/ui/TabSinhVien.cpp
    src/ui/TabHoaDon.h
    src/ui/TabHoaDon.cpp
    src/ui/TabThongKe.h
    src/ui/TabThongKe.cpp
)

target_include_directories(QuanLyKTX_KhuB PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui
)
target_link_libraries(QuanLyKTX_KhuB PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
