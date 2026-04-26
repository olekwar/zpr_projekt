# tests/CMakeLists.txt

find_package(GTest REQUIRED)

# Dołączamy pliki źródłowe logiki i modeli, z pominięciem src/main.cpp i src/gui/MainWindow.cpp
set(TEST_SOURCES
    main_test.cpp
    CoreTests.cpp
    ModelTests.cpp
    ../src/core/HashManager.cpp
    ../src/core/SshClient.cpp
    ../src/core/Synchronizer.cpp
    ../src/gui/SyncModel.cpp
    ../src/gui/ActionDelegate.cpp

    ../include/gui/SyncModel.hpp
    ../include/gui/ActionDelegate.hpp
)

add_executable(zpr_sync_tests ${TEST_SOURCES})

# Ustawienie ścieżek nagłówków (takich samych jak w głównym CMakeLists.txt)
target_include_directories(zpr_sync_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/core
    ${CMAKE_SOURCE_DIR}/include/gui
    ${SSH_INCLUDE_DIRS}
)

# Linkowanie bibliotek testowych, Qt6 oraz pozostałych zależności
target_link_libraries(zpr_sync_tests PRIVATE
    GTest::gtest
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    OpenSSL::SSL
    OpenSSL::Crypto
    ${SSH_LIBRARIES}
)

# Rejestracja testu w systemie CTest
add_test(NAME UnitTests COMMAND zpr_sync_tests)