/**
 * @file HashManager.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "core/HashManager.hpp"
#include <openssl/evp.h>
#include <fstream>
#include <iomanip>
#include <sstream>

std::string HashManager::calculateSha256(const std::filesystem::path& filePath) const {
    if (!std::filesystem::exists(filePath) || !std::filesystem::is_regular_file(filePath)) {
        throw std::runtime_error("Plik nie istnieje lub nie jest zwykłym plikiem: " + filePath.string());
    }

    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Nie udało się otworzyć pliku do odczytu: " + filePath.string());
    }

    EVP_MD_CTX* context = EVP_MD_CTX_new();
    if (context == nullptr) {
        throw std::runtime_error("Błąd alokacji kontekstu OpenSSL.");
    }

    if (EVP_DigestInit_ex(context, EVP_sha256(), nullptr) != 1) {
        EVP_MD_CTX_free(context);
        throw std::runtime_error("Błąd inicjalizacji algorytmu SHA-256.");
    }

    constexpr size_t bufferSize = 32768; // Zoptymalizowany bufor pod I/O
    char buffer[bufferSize];

    while (file.read(buffer, bufferSize)) {
        EVP_DigestUpdate(context, buffer, file.gcount());
    }
    EVP_DigestUpdate(context, buffer, file.gcount()); // Ostatnia partia danych

    unsigned char hash[EVP_MAX_MD_SIZE];
    unsigned int lengthOfHash = 0;

    if (EVP_DigestFinal_ex(context, hash, &lengthOfHash) != 1) {
        EVP_MD_CTX_free(context);
        throw std::runtime_error("Błąd finalizacji obliczania skrótu SHA-256.");
    }

    EVP_MD_CTX_free(context);

    std::stringstream ss;
    for (unsigned int i = 0; i < lengthOfHash; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash[i]);
    }

    return ss.str();
}