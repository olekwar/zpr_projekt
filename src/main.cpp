/**
 * @file main.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Entry point for the ZPR Synchronization Tool.
 */

#include <QApplication>
#include "gui/MainWindow.hpp"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Ustawienia aplikacji (przydatne m.in. dla QSettings)
    QApplication::setApplicationName("ZPR_Sync");
    QApplication::setApplicationVersion("1.0");

    MainWindow window;
    window.resize(1024, 768);
    window.show();

    return app.exec();
}