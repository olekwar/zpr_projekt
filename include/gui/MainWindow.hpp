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
    explicit MainWindow(QWidget *parent_widget = nullptr);
    ~MainWindow();

private slots:
    void onScanClicked();
    void onSyncClicked();
    void onBrowseLocalPath();
    void updateProgress(int current, int total);
    void handleMessage(const QString& msg);
    void onScanFinished(const std::vector<FileRecord>& results);

private:
    void setupUi();

    QLineEdit *hostEdit_;
    QLineEdit *portEdit_;
    QLineEdit *userEdit_;
    QLineEdit *passEdit_;
    QLineEdit *localPathEdit_;
    QLineEdit *remotePathEdit_;

    QTableView *tableView_;
    QProgressBar *progressBar_;
    QPushButton *scanButton_;
    QPushButton *syncButton_;
    QPushButton *browseButton_;
    QLabel *statusLabel_;
    
    SyncModel *tableModel_;
    ActionDelegate *actionDelegate_;
    Synchronizer *synchronizer_;
    QThread *workerThread_;
};