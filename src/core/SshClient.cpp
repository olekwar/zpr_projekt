/**
 * @file SshClient.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "core/SshClient.hpp"
#include <libssh/libssh.h>

SshClient::SshClient() : session(ssh_new()), isConnected(false) {
    if (session == nullptr) {
        throw std::runtime_error("Błąd krytyczny: nie można utworzyć sesji SSH.");
    }
}

SshClient::~SshClient() {
    disconnect();
    ssh_free(session);
}

void SshClient::connect(const std::string& host, int port, const std::string& username) {
    if (isConnected) return;

    ssh_options_set(session, SSH_OPTIONS_HOST, host.c_str());
    ssh_options_set(session, SSH_OPTIONS_USER, username.c_str());
    ssh_options_set(session, SSH_OPTIONS_PORT, &port);

    int rc = ssh_connect(session);
    if (rc != SSH_OK) {
        std::string errorMsg = ssh_get_error(session);
        throw std::runtime_error("Błąd połączenia SSH: " + errorMsg);
    }
    
    isConnected = true;
}

void SshClient::authenticateWithPassword(const std::string& password) {
    if (!isConnected) {
        throw std::logic_error("Brak połączenia bazowego przed autoryzacją.");
    }

    int rc = ssh_userauth_password(session, nullptr, password.c_str());
    if (rc != SSH_AUTH_SUCCESS) {
        std::string errorMsg = ssh_get_error(session);
        disconnect();
        throw std::runtime_error("Odmowa dostępu. Błędne hasło: " + errorMsg);
    }
}

void SshClient::disconnect() {
    if (isConnected) {
        ssh_disconnect(session);
        ssh_free(session);         // Zwalniamy starą, "zużytą" sesję
        session = ssh_new();       // Alokujemy świeżą sesję na poczet kolejnego kliknięcia
        if (session == nullptr) {
            throw std::runtime_error("Nie można było odnowić kontekstu SSH po rozłączeniu.");
        }
        isConnected = false;
    }
}

std::vector<FileRecord> SshClient::scanRemoteDirectory(const std::string& /*remotePath*/) {
    // Szkielet: Tu zostanie użyty libssh sftp (ssh_sftp_new, sftp_opendir, sftp_readdir)
    if (!isConnected) {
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