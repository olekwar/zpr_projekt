/**
 * @file main_test.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Entry point for Google Test execution.
 */

#include <gtest/gtest.h>
#include <QApplication>

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    // Qt wymaga zainicjowania QApplication nawet dla testów testujących QAbstractTableModel
    QApplication app(argc, argv);
    
    return RUN_ALL_TESTS();
}