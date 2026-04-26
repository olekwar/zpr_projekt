/**
 * @file ModelTests.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Unit tests for the Qt View-Model implementations.
 */

#include <gtest/gtest.h>
#include "gui/SyncModel.hpp"
#include "core/FileRecord.hpp"

// Weryfikacja poprawnego stanu początkowego modelu danych (Virtual Scrolling)
TEST(ModelTests, InitialRowCountIsZero) {
    SyncModel model;
    EXPECT_EQ(model.rowCount(), 0);
    EXPECT_EQ(model.columnCount(), 4);
}

// Weryfikacja aktualizacji stanu modelu w pamięci
TEST(ModelTests, SetRecordsUpdatesRowCount) {
    SyncModel model;
    
    std::vector<FileRecord> mockData;
    mockData.push_back({"file1.txt", 100, {}, "", false, SyncAction::CopyToRemote});
    mockData.push_back({"dir1", 0, {}, "", true, SyncAction::None});
    mockData.push_back({"file2.cpp", 250, {}, "", false, SyncAction::DeleteLocal});

    model.setRecords(mockData);

    EXPECT_EQ(model.rowCount(), 3);
}

// Weryfikacja poprawności formatowania danych dla warstwy prezentacji
TEST(ModelTests, DataRoleFormatting) {
    SyncModel model;
    std::vector<FileRecord> mockData = {
        {"big_file.iso", 1048576, {}, "", false, SyncAction::None} // 1 MB
    };
    model.setRecords(mockData);

    QModelIndex indexPath = model.index(0, 0); // Kolumna 0: Ścieżka
    QModelIndex indexSize = model.index(0, 1); // Kolumna 1: Rozmiar

    EXPECT_EQ(model.data(indexPath, Qt::DisplayRole).toString().toStdString(), "big_file.iso");
    EXPECT_EQ(model.data(indexSize, Qt::DisplayRole).toString().toStdString(), "1 MB");
}