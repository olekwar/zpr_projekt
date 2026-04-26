/**
 * @file Synchronizer.hpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Main synchronization engine coordinating filesystem, hashing and SSH tasks.
 */

#pragma once

#include <string>
#include <vector>
#include <functional>
#include "FileRecord.hpp"
#include "SshClient.hpp"
#include "HashManager.hpp"

class Synchronizer {
public:
    Synchronizer();
    ~Synchronizer() = default;

    void setCredentials(const std::string& host, int port, const std::string& user, const std::string& pass);
    void setPaths(const std::string& local, const std::string& remote);

    // Callbacks for UI updates (Progress: current, total)
    void setProgressCallback(std::function<void(int, int)> callback);
    
    // Callbacks for UI messages (e.g., error reporting in Polish)
    void setMessageCallback(std::function<void(const std::string&)> callback);

    std::vector<FileRecord> analyzeDifferences();
    void executeSynchronization(const std::vector<FileRecord>& actionList);

private:
    std::string localPath;
    std::string remotePath;
    std::string host, user, password;
    int port;

    SshClient sshClient;
    HashManager hashManager;

    std::function<void(int, int)> progressCallback;
    std::function<void(const std::string&)> messageCallback;

    std::vector<FileRecord> scanLocalDirectory();
};