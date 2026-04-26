/**
 * @file MainWindow.hpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#pragma once

#include <QMainWindow>
#include <QTableView>
#include <QProgressBar>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QThread>
#include "core/Synchronizer.hpp"
#include "gui/SyncModel.hpp"
#include "gui/ActionDelegate.hpp"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onScanClicked();
    void onSyncClicked();
    void onBrowseLocalPath(); // Nowy slot dla przycisku przeglądania
    void updateProgress(int current, int total);
    void handleMessage(const QString& msg);
    void onScanFinished(const std::vector<FileRecord>& results);

private:
    void setupUi();

    // Input fields for configuration
    QLineEdit *hostEdit;
    QLineEdit *portEdit;
    QLineEdit *userEdit;
    QLineEdit *passEdit;
    QLineEdit *localPathEdit;
    QLineEdit *remotePathEdit;

    QTableView *tableView;
    QProgressBar *progressBar;
    QPushButton *scanButton;
    QPushButton *syncButton;
    QPushButton *browseButton;
    QLabel *statusLabel;
    
    SyncModel *tableModel;
    ActionDelegate *actionDelegate;
    Synchronizer *synchronizer;
    QThread *workerThread;
};