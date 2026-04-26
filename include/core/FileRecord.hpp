/**
 * @file FileRecord.hpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Representation of a single file or directory for synchronization purposes.
 */

#pragma once

#include <string>
#include <filesystem>
#include <cstdint>

enum class SyncAction {
    None,
    CopyToRemote,
    CopyToLocal,
    DeleteRemote,
    DeleteLocal,
    Conflict  // Zgodnie z wymaganiem blokowania przy modyfikacjach obustronnych
};

struct FileRecord {
    std::string relativePath;
    uintmax_t size;
    std::filesystem::file_time_type lastModifiedTime;
    std::string sha256Hash;
    bool isDirectory;
    SyncAction recommendedAction;
};