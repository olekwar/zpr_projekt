/**
 * @file SshClient.hpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief SSH communication layer managing session and data transfer.
 */

#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include "FileRecord.hpp"

// Forward declaration for libssh session to avoid leaking C headers
struct ssh_session_struct;
typedef struct ssh_session_struct* ssh_session;

class SshClient {
public:
    SshClient();
    ~SshClient();

    void connect(const std::string& host, int port, const std::string& username);
    void authenticateWithPassword(const std::string& password);
    void disconnect();

    std::vector<FileRecord> scanRemoteDirectory(const std::string& remotePath);
    void downloadFile(const std::string& remotePath, const std::string& localPath);
    void uploadFile(const std::string& localPath, const std::string& remotePath);

private:
    ssh_session session_;
    bool isConnected_;
};