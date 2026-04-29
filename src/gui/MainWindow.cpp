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

MainWindow::MainWindow(QWidget *parent_widget) 
    : QMainWindow(parent_widget), 
      tableModel_(new SyncModel(this)), 
      actionDelegate_(new ActionDelegate(this)),
      synchronizer_(new Synchronizer()),
      workerThread_(nullptr) {
    
    setupUi();

    // Setup callbacks
    synchronizer_->setProgressCallback([this](int current, int total) {
        QMetaObject::invokeMethod(this, [this, current, total]() {
            this->updateProgress(current, total);
        }, Qt::QueuedConnection);
    });

    synchronizer_->setMessageCallback([this](const std::string& msg) {
        QMetaObject::invokeMethod(this, [this, msg]() {
            this->handleMessage(QString::fromStdString(msg));
        }, Qt::QueuedConnection);
    });
}

MainWindow::~MainWindow() {
    if (workerThread_ && workerThread_->isRunning()) {
        workerThread_->requestInterruption();
        workerThread_->wait();
    }
    delete synchronizer_;
}

void MainWindow::setupUi() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    QGroupBox *configGroup = new QGroupBox("Konfiguracja połączenia", this);
    QGridLayout *configLayout = new QGridLayout(configGroup);

    hostEdit_ = new QLineEdit("127.0.0.1", this);
    portEdit_ = new QLineEdit("22", this);
    userEdit_ = new QLineEdit(this);
    passEdit_ = new QLineEdit(this);
    passEdit_->setEchoMode(QLineEdit::Password);
    
    localPathEdit_ = new QLineEdit(this);
    remotePathEdit_ = new QLineEdit("/home/user/sync_folder", this);
    browseButton_ = new QPushButton("Przeglądaj...", this);

    configLayout->addWidget(new QLabel("Host:"), 0, 0);
    configLayout->addWidget(hostEdit_, 0, 1);
    configLayout->addWidget(new QLabel("Port:"), 0, 2);
    configLayout->addWidget(portEdit_, 0, 3);

    configLayout->addWidget(new QLabel("Użytkownik:"), 1, 0);
    configLayout->addWidget(userEdit_, 1, 1);
    configLayout->addWidget(new QLabel("Hasło:"), 1, 2);
    configLayout->addWidget(passEdit_, 1, 3);

    configLayout->addWidget(new QLabel("Katalog lokalny:"), 2, 0);
    configLayout->addWidget(localPathEdit_, 2, 1, 1, 2);
    configLayout->addWidget(browseButton_, 2, 3);

    configLayout->addWidget(new QLabel("Katalog zdalny:"), 3, 0);
    configLayout->addWidget(remotePathEdit_, 3, 1, 1, 3);

    mainLayout->addWidget(configGroup);

    tableView_ = new QTableView(this);
    tableView_->setModel(tableModel_);
    tableView_->setItemDelegateForColumn(3, actionDelegate_);
    tableView_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    mainLayout->addWidget(tableView_);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    scanButton_ = new QPushButton("Analizuj różnice", this);
    syncButton_ = new QPushButton("Uruchom synchronizację", this);
    syncButton_->setEnabled(false);

    buttonLayout->addWidget(scanButton_);
    buttonLayout->addWidget(syncButton_);
    mainLayout->addLayout(buttonLayout);

    progressBar_ = new QProgressBar(this);
    mainLayout->addWidget(progressBar_);

    statusLabel_ = new QLabel("Gotowy.", this);
    mainLayout->addWidget(statusLabel_);

    connect(browseButton_, &QPushButton::clicked, this, &MainWindow::onBrowseLocalPath);
    connect(scanButton_, &QPushButton::clicked, this, &MainWindow::onScanClicked);
    connect(syncButton_, &QPushButton::clicked, this, &MainWindow::onSyncClicked);

    setCentralWidget(centralWidget);
    setWindowTitle("ZPR - Narzędzie Synchronizacji");
}

void MainWindow::onBrowseLocalPath() {
    QString dir = QFileDialog::getExistingDirectory(this, "Wybierz katalog lokalny", 
                                                    QDir::homePath(), 
                                                    QFileDialog::ShowDirsOnly);
    if (!dir.isEmpty()) {
        localPathEdit_->setText(dir);
    }
}

void MainWindow::onScanClicked() {
    if (localPathEdit_->text().isEmpty() || userEdit_->text().isEmpty()) {
        QMessageBox::warning(this, "Brak danych", "Uzupełnij nazwę użytkownika i ścieżkę lokalną.");
        return;
    }
    if (workerThread_) {
        workerThread_->wait();
        delete workerThread_;
        workerThread_ = nullptr;
    }

    // Przekazanie aktualnych danych z GUI do synchronizatora
    synchronizer_->setCredentials(
        hostEdit_->text().toStdString(),
        portEdit_->text().toInt(),
        userEdit_->text().toStdString(),
        passEdit_->text().toStdString()
    );
    synchronizer_->setPaths(
        localPathEdit_->text().toStdString(),
        remotePathEdit_->text().toStdString()
    );

    scanButton_->setEnabled(false);
    tableModel_->setRecords({});
    
    workerThread_ = QThread::create([this]() {
        try {
            auto results = synchronizer_->analyzeDifferences();
            QTimer::singleShot(0, this, [this, results]() { this->onScanFinished(results); });
        } catch (const std::exception& e) {
            QString err = QString::fromStdString(e.what());
            QTimer::singleShot(0, this, [this, err]() {
                handleMessage("Błąd: " + err);
                scanButton_->setEnabled(true);
            });
        }
    });
    workerThread_->start();
}

void MainWindow::onSyncClicked() {
    const auto& records = tableModel_->getRecords();
    
    syncButton_->setEnabled(false);
    scanButton_->setEnabled(false);

    workerThread_ = QThread::create([this, records]() {
        try {
            synchronizer_->executeSynchronization(records);
            QTimer::singleShot(0, this, [this]() {
                this->handleMessage("Synchronizacja zakończona pomyślnie.");
                this->scanButton_->setEnabled(true);
            });
        } catch (const std::exception& e) {
            QString errorMsg = QString::fromUtf8(e.what());
            QTimer::singleShot(0, this, [this, errorMsg]() {
                QMessageBox::critical(this, "Błąd synchronizacji", errorMsg);
                this->scanButton_->setEnabled(true);
                this->syncButton_->setEnabled(true);
            });
        }
    });

    workerThread_->start();
}

void MainWindow::updateProgress(int current, int total) {
    if (total > 0) {
        progressBar_->setMaximum(total);
        progressBar_->setValue(current);
    }
}

void MainWindow::handleMessage(const QString& msg) {
    statusLabel_->setText(msg);
}

void MainWindow::onScanFinished(const std::vector<FileRecord>& results) {
    tableModel_->setRecords(results);
    scanButton_->setEnabled(true);
    syncButton_->setEnabled(!results.empty());
    statusLabel_->setText(QString("Znaleziono wpisów: %1").arg(results.size()));
}