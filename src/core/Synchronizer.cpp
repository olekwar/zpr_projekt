/**
 * @file Synchronizer.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "core/Synchronizer.hpp"
#include <iostream>

Synchronizer::Synchronizer() : port_(22) {}

void Synchronizer::setCredentials(const std::string& ssh_host, int ssh_port, const std::string& ssh_user, const std::string& ssh_password) {
    host_ = ssh_host;
    port_ = ssh_port;
    user_ = ssh_user;
    password_ = ssh_password;
}

void Synchronizer::setPaths(const std::string& local_path, const std::string& remote_path) {
    localPath_ = local_path;
    remotePath_ = remote_path;
}

void Synchronizer::setProgressCallback(std::function<void(int, int)> callback) {
    progressCallback_ = std::move(callback);
}

void Synchronizer::setMessageCallback(std::function<void(const std::string&)> callback) {
    messageCallback_ = std::move(callback);
}

std::vector<FileRecord> Synchronizer::analyzeDifferences() {
    std::vector<FileRecord> result;

    if (messageCallback_) messageCallback_("Connecting to server: " + host_);

    // NOTE: Exception handling removed. GUI thread will catch the exception.
    sshClient_.connect(host_, port_, user_);
    sshClient_.authenticateWithPassword(password_);
    
    if (messageCallback_) messageCallback_("Authorization successful. Starting scan.");

    auto localFiles = scanLocalDirectory();
    
    int totalFiles = localFiles.size();
    for (int i = 0; i < totalFiles; ++i) {
        if (progressCallback_) progressCallback_(i + 1, totalFiles);
    }

    FileRecord dummyFile;
    dummyFile.relativePath = "test_file.txt";
    dummyFile.size = 1024;
    dummyFile.isDirectory = false;
    dummyFile.recommendedAction = SyncAction::CopyToRemote;
    result.push_back(dummyFile);

    sshClient_.disconnect();
    if (messageCallback_) messageCallback_("Scan completed successfully.");

    return result;
}

void Synchronizer::executeSynchronization(const std::vector<FileRecord>& /*actionList*/) {
    if (messageCallback_) messageCallback_("Starting synchronization process (file transfer)...");
    throw std::logic_error("File transfer has not been implemented in this phase.");
}

std::vector<FileRecord> Synchronizer::scanLocalDirectory() {
    std::vector<FileRecord> files;
    
    if (!std::filesystem::exists(localPath_)) {
        throw std::runtime_error("Indicated local directory does not exist.");
    }

    for (const auto& entry : std::filesystem::recursive_directory_iterator(localPath_)) {
        FileRecord record;
        record.relativePath = std::filesystem::relative(entry.path(), localPath_).string();
        record.isDirectory = entry.is_directory();
        
        if (!record.isDirectory) {
            record.size = std::filesystem::file_size(entry.path());
            record.lastModifiedTime = std::filesystem::last_write_time(entry.path());
            // Intentionally skipping SHA-256 calculation for all files to reduce I/O.
            // Hash should be calculated using hashManager_.calculateSha256() only when size/time suggest a change.
        }
        
        files.push_back(record);
    }
    
    return files;
}