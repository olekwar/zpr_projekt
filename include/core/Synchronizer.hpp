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

    void setCredentials(const std::string& ssh_host, int ssh_port, const std::string& ssh_user, const std::string& ssh_password);
    void setPaths(const std::string& local_path, const std::string& remote_path);

    void setProgressCallback(std::function<void(int, int)> callback);
    void setMessageCallback(std::function<void(const std::string&)> callback);

    std::vector<FileRecord> analyzeDifferences();
    void executeSynchronization(const std::vector<FileRecord>& actionList);

private:
    std::string localPath_;
    std::string remotePath_;
    std::string host_;
    std::string user_;
    std::string password_;
    int port_;

    SshClient sshClient_;
    HashManager hashManager_;

    std::function<void(int, int)> progressCallback_;
    std::function<void(const std::string&)> messageCallback_;

    std::vector<FileRecord> scanLocalDirectory();
};