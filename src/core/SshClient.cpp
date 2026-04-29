/**
 * @file SshClient.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "core/SshClient.hpp"
#include <libssh/libssh.h>

SshClient::SshClient() : session_(ssh_new()), isConnected_(false) {
    if (session_ == nullptr) {
        throw std::runtime_error("Błąd krytyczny: nie można utworzyć sesji SSH.");
    }
}

SshClient::~SshClient() {
    disconnect();
    ssh_free(session_);
}

void SshClient::connect(const std::string& host, int port, const std::string& username) {
    if (isConnected_) return;

    ssh_options_set(session_, SSH_OPTIONS_HOST, host.c_str());
    ssh_options_set(session_, SSH_OPTIONS_USER, username.c_str());
    ssh_options_set(session_, SSH_OPTIONS_PORT, &port);

    int rc = ssh_connect(session_);
    if (rc != SSH_OK) {
        std::string errorMsg = ssh_get_error(session_);
        throw std::runtime_error("Błąd połączenia SSH: " + errorMsg);
    }
    
    isConnected_ = true;
}

void SshClient::authenticateWithPassword(const std::string& password) {
    if (!isConnected_) {
        throw std::logic_error("Brak połączenia bazowego przed autoryzacją.");
    }

    int rc = ssh_userauth_password(session_, nullptr, password.c_str());
    if (rc != SSH_AUTH_SUCCESS) {
        std::string errorMsg = ssh_get_error(session_);
        disconnect();
        throw std::runtime_error("Odmowa dostępu. Błędne hasło: " + errorMsg);
    }
}

void SshClient::disconnect() {
    if (isConnected_) {
        ssh_disconnect(session_);
        ssh_free(session_);
        session_ = ssh_new();
        if (session_ == nullptr) {
            throw std::runtime_error("Nie można było odnowić kontekstu SSH po rozłączeniu.");
        }
        isConnected_ = false;
    }
}

std::vector<FileRecord> SshClient::scanRemoteDirectory(const std::string& /*remotePath*/) {
    if (!isConnected_) {
        throw std::logic_error("Brak aktywnego połączenia SSH.");
    }
    
    // Zwraca pusty wektor dla potrzeb weryfikacji kompilacji szkieletu
    return std::vector<FileRecord>();
}

void SshClient::downloadFile(const std::string& /*remotePath*/, const std::string& /*localPath*/) {
    throw std::logic_error("Funkcjonalność pobierania pliku jeszcze niezaimplementowana.");
}

void SshClient::uploadFile(const std::string& /*localPath*/, const std::string& /*remotePath*/) {
    throw std::logic_error("Funkcjonalność wysyłania pliku jeszcze niezaimplementowana.");
}