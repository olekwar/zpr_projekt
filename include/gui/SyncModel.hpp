/**
 * @file SyncModel.hpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Table model implementing Virtual Scrolling to efficiently display 1M+ file records.
 */

#pragma once

#include <QAbstractTableModel>
#include <vector>
#include "core/FileRecord.hpp"

class SyncModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit SyncModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    
    // Required to make the Action column editable
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;

    void setRecords(const std::vector<FileRecord>& newRecords);
    const std::vector<FileRecord>& getRecords() const;

private:
    std::vector<FileRecord> records_;
    QString formatSize(uintmax_t bytes) const;
    QString actionToString(SyncAction action) const;
};