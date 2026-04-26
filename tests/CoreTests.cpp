/**
 * @file CoreTests.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Unit tests for the core logic module.
 */

#include <gtest/gtest.h>
#include "core/HashManager.hpp"
#include "core/FileRecord.hpp"

// Weryfikacja poprawnego rzucania wyjątków przez warstwę I/O
TEST(CoreTests, HashManagerThrowsOnInvalidFile) {
    HashManager hashManager;
    // Oczekujemy std::runtime_error z polskim komunikatem błędu
    EXPECT_THROW(hashManager.calculateSha256("nieistniejacy_plik.txt"), std::runtime_error);
}

// Weryfikacja struktury rekordu pliku
TEST(CoreTests, FileRecordInitialization) {
    FileRecord record;
    record.relativePath = "docs/test.pdf";
    record.size = 2048;
    record.isDirectory = false;
    record.recommendedAction = SyncAction::Conflict;

    EXPECT_EQ(record.size, 2048);
    EXPECT_FALSE(record.isDirectory);
    EXPECT_EQ(record.recommendedAction, SyncAction::Conflict);
}