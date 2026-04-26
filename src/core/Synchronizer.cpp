/**
 * @file Synchronizer.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "core/Synchronizer.hpp"
#include <iostream>

Synchronizer::Synchronizer() : port(22) {}

void Synchronizer::setCredentials(const std::string& host, int port, const std::string& user, const std::string& pass) {
    this->host = host;
    this->port = port;
    this->user = user;
    this->password = pass;
}

void Synchronizer::setPaths(const std::string& local, const std::string& remote) {
    this->localPath = local;
    this->remotePath = remote;
}

void Synchronizer::setProgressCallback(std::function<void(int, int)> callback) {
    progressCallback = std::move(callback);
}

void Synchronizer::setMessageCallback(std::function<void(const std::string&)> callback) {
    messageCallback = std::move(callback);
}

std::vector<FileRecord> Synchronizer::analyzeDifferences() {
    std::vector<FileRecord> result;

    if (messageCallback) messageCallback("Nawiązywanie połączenia z serwerem: " + host);

    // UWAGA: Usunięto blok try...catch. Pozwalamy wątkowi GUI złapać wyjątek!
    sshClient.connect(host, port, user);
    sshClient.authenticateWithPassword(password);
    
    if (messageCallback) messageCallback("Autoryzacja zakończona sukcesem. Rozpoczynam skanowanie.");

    // Skanowanie lokalne
    auto localFiles = scanLocalDirectory();
    
    int totalFiles = localFiles.size();
    for (int i = 0; i < totalFiles; ++i) {
        if (progressCallback) progressCallback(i + 1, totalFiles);
    }

    // Szkielet - symulacja zwrócenia przykładowych rekordów
    FileRecord dummyFile;
    dummyFile.relativePath = "test_file.txt";
    dummyFile.size = 1024;
    dummyFile.isDirectory = false;
    dummyFile.recommendedAction = SyncAction::CopyToRemote;
    result.push_back(dummyFile);

    sshClient.disconnect();
    if (messageCallback) messageCallback("Skanowanie zakończone pomyślnie.");

    return result;
}

void Synchronizer::executeSynchronization(const std::vector<FileRecord>& /*actionList*/) {
    if (messageCallback) messageCallback("Rozpoczynanie procesu synchronizacji (transfer plików)...");
    
    // Szkielet - wywołanie rzuca wyjątek implementacyjny, który powinien być złapany przez watek GUI
    throw std::logic_error("Transfer plików nie został jeszcze zaimplementowany w tej fazie.");
}

std::vector<FileRecord> Synchronizer::scanLocalDirectory() {
    std::vector<FileRecord> files;
    
    if (!std::filesystem::exists(localPath)) {
        throw std::runtime_error("Wskazany katalog lokalny nie istnieje.");
    }

    // Iteracja po katalogu lokalnym 
    for (const auto& entry : std::filesystem::recursive_directory_iterator(localPath)) {
        FileRecord record;
        record.relativePath = std::filesystem::relative(entry.path(), localPath).string();
        record.isDirectory = entry.is_directory();
        
        if (!record.isDirectory) {
            record.size = std::filesystem::file_size(entry.path());
            record.lastModifiedTime = std::filesystem::last_write_time(entry.path());
            // Z premedytacją pomijamy tu liczenie SHA-256 dla wszystkich plików by oszczędzić I/O.
            // Hash powinien być liczony z użyciem hashManager.calculateSha256() tylko gdy rozmiar/data sugerują zmianę.
        }
        
        files.push_back(record);
    }
    
    return files;
}