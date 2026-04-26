/**
 * @file MainWindow.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "gui/MainWindow.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QGroupBox>
#include <QMessageBox>
#include <QFileDialog>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent) 
    : QMainWindow(parent), 
      tableModel(new SyncModel(this)), 
      actionDelegate(new ActionDelegate(this)),
      synchronizer(new Synchronizer()),
      workerThread(nullptr) {
    
    setupUi();

    // Setup callbacks
    synchronizer->setProgressCallback([this](int current, int total) {
        QMetaObject::invokeMethod(this, [this, current, total]() {
            this->updateProgress(current, total);
        }, Qt::QueuedConnection);
    });

    synchronizer->setMessageCallback([this](const std::string& msg) {
        QMetaObject::invokeMethod(this, [this, msg]() {
            this->handleMessage(QString::fromStdString(msg));
        }, Qt::QueuedConnection);
    });
}

MainWindow::~MainWindow() {
    if (workerThread && workerThread->isRunning()) {
        workerThread->requestInterruption();
        workerThread->wait();
    }
    delete synchronizer;
}

void MainWindow::setupUi() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // --- Configuration Panel ---
    QGroupBox *configGroup = new QGroupBox("Konfiguracja połączenia", this);
    QGridLayout *configLayout = new QGridLayout(configGroup);

    hostEdit = new QLineEdit("127.0.0.1", this);
    portEdit = new QLineEdit("22", this);
    userEdit = new QLineEdit(this);
    passEdit = new QLineEdit(this);
    passEdit->setEchoMode(QLineEdit::Password);
    
    localPathEdit = new QLineEdit(this);
    remotePathEdit = new QLineEdit("/home/user/sync_folder", this);
    browseButton = new QPushButton("Przeglądaj...", this);

    configLayout->addWidget(new QLabel("Host:"), 0, 0);
    configLayout->addWidget(hostEdit, 0, 1);
    configLayout->addWidget(new QLabel("Port:"), 0, 2);
    configLayout->addWidget(portEdit, 0, 3);

    configLayout->addWidget(new QLabel("Użytkownik:"), 1, 0);
    configLayout->addWidget(userEdit, 1, 1);
    configLayout->addWidget(new QLabel("Hasło:"), 1, 2);
    configLayout->addWidget(passEdit, 1, 3);

    configLayout->addWidget(new QLabel("Katalog lokalny:"), 2, 0);
    configLayout->addWidget(localPathEdit, 2, 1, 1, 2);
    configLayout->addWidget(browseButton, 2, 3);

    configLayout->addWidget(new QLabel("Katalog zdalny:"), 3, 0);
    configLayout->addWidget(remotePathEdit, 3, 1, 1, 3);

    mainLayout->addWidget(configGroup);

    // --- Table View ---
    tableView = new QTableView(this);
    tableView->setModel(tableModel);
    tableView->setItemDelegateForColumn(3, actionDelegate);
    tableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    mainLayout->addWidget(tableView);

    // --- Buttons & Progress ---
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    scanButton = new QPushButton("Analizuj różnice", this);
    syncButton = new QPushButton("Uruchom synchronizację", this);
    syncButton->setEnabled(false);

    buttonLayout->addWidget(scanButton);
    buttonLayout->addWidget(syncButton);
    mainLayout->addLayout(buttonLayout);

    progressBar = new QProgressBar(this);
    mainLayout->addWidget(progressBar);

    statusLabel = new QLabel("Gotowy.", this);
    mainLayout->addWidget(statusLabel);

    connect(browseButton, &QPushButton::clicked, this, &MainWindow::onBrowseLocalPath);
    connect(scanButton, &QPushButton::clicked, this, &MainWindow::onScanClicked);
    connect(syncButton, &QPushButton::clicked, this, &MainWindow::onSyncClicked);

    setCentralWidget(centralWidget);
    setWindowTitle("ZPR - Narzędzie Synchronizacji");
}

void MainWindow::onBrowseLocalPath() {
    QString dir = QFileDialog::getExistingDirectory(this, "Wybierz katalog lokalny", 
                                                    QDir::homePath(), 
                                                    QFileDialog::ShowDirsOnly);
    if (!dir.isEmpty()) {
        localPathEdit->setText(dir);
    }
}

void MainWindow::onScanClicked() {
    // Walidacja podstawowa
    if (localPathEdit->text().isEmpty() || userEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Brak danych", "Uzupełnij nazwę użytkownika i ścieżkę lokalną.");
        return;
    }
    if (workerThread) {
        workerThread->wait();
        delete workerThread;
        workerThread = nullptr;
    }

    // Przekazanie aktualnych danych z GUI do synchronizatora
    synchronizer->setCredentials(
        hostEdit->text().toStdString(),
        portEdit->text().toInt(),
        userEdit->text().toStdString(),
        passEdit->text().toStdString()
    );
    synchronizer->setPaths(
        localPathEdit->text().toStdString(),
        remotePathEdit->text().toStdString()
    );

    scanButton->setEnabled(false);
    tableModel->setRecords({});
    
    workerThread = QThread::create([this]() {
        try {
            auto results = synchronizer->analyzeDifferences();
            QTimer::singleShot(0, this, [this, results]() { this->onScanFinished(results); });
        } catch (const std::exception& e) {
            QString err = QString::fromStdString(e.what());
            QTimer::singleShot(0, this, [this, err]() {
                handleMessage("Błąd: " + err);
                scanButton->setEnabled(true);
            });
        }
    });
    workerThread->start();
}

// Pozostałe metody (onSyncClicked, updateProgress, itd.) pozostają bez zmian
void MainWindow::onSyncClicked() {
    const auto& records = tableModel->getRecords();
    
    syncButton->setEnabled(false);
    scanButton->setEnabled(false);

    workerThread = QThread::create([this, records]() {
        try {
            synchronizer->executeSynchronization(records);
            QTimer::singleShot(0, this, [this]() {
                this->handleMessage("Synchronizacja zakończona pomyślnie.");
                this->scanButton->setEnabled(true);
            });
        } catch (const std::exception& e) {
            QString errorMsg = QString::fromUtf8(e.what());
            QTimer::singleShot(0, this, [this, errorMsg]() {
                QMessageBox::critical(this, "Błąd synchronizacji", errorMsg);
                this->scanButton->setEnabled(true);
                this->syncButton->setEnabled(true);
            });
        }
    });

    workerThread->start();
}

void MainWindow::updateProgress(int current, int total) {
    if (total > 0) {
        progressBar->setMaximum(total);
        progressBar->setValue(current);
    }
}

void MainWindow::handleMessage(const QString& msg) {
    statusLabel->setText(msg);
}

void MainWindow::onScanFinished(const std::vector<FileRecord>& results) {
    tableModel->setRecords(results);
    scanButton->setEnabled(true);
    syncButton->setEnabled(!results.empty());
    statusLabel->setText(QString("Znaleziono wpisów: %1").arg(results.size()));
}