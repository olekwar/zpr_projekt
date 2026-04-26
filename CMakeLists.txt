cmake_minimum_required(VERSION 3.20)
project(ZPR_Sync VERSION 1.0 LANGUAGES CXX)

# Wymagany standard C++17 dla std::filesystem
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Konfiguracja preprocesorów Qt6
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Wyszukiwanie pakietów dostępnych w Ubuntu 24.04 LTS
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(OpenSSL REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SSH REQUIRED libssh)

# Ścieżki nagłówków
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/core
    ${CMAKE_SOURCE_DIR}/include/gui
    ${SSH_INCLUDE_DIRS}
)

# Konfiguracja pliku wykonywalnego szkieletu
add_executable(zpr_sync
    src/main.cpp
    src/core/HashManager.cpp
    src/core/SshClient.cpp
    src/core/Synchronizer.cpp
    src/gui/MainWindow.cpp
    src/gui/SyncModel.cpp
    src/gui/ActionDelegate.cpp

    include/gui/MainWindow.hpp
    include/gui/SyncModel.hpp
    include/gui/ActionDelegate.hpp
)

# Linkowanie bibliotek
target_link_libraries(zpr_sync PRIVATE
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    OpenSSL::SSL
    OpenSSL::Crypto
    ${SSH_LIBRARIES}
)

# Aktywacja testów i podłączenie katalogu z testami
enable_testing()
add_subdirectory(tests)