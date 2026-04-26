/**
 * @file HashManager.hpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Cryptographic module for calculating file hashes using OpenSSL.
 */

#pragma once

#include <string>
#include <filesystem>
#include <stdexcept>

class HashManager {
public:
    HashManager() = default;
    ~HashManager() = default;

    /**
     * @brief Calculates SHA-256 hash for a given file.
     * @param filePath Path to the local file.
     * @return std::string Hexadecimal representation of the hash.
     * @throws std::runtime_error on I/O or OpenSSL context errors.
     */
    std::string calculateSha256(const std::filesystem::path& filePath) const;
};