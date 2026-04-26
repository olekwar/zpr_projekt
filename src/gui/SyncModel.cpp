/**
 * @file SyncModel.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "gui/SyncModel.hpp"
#include <QColor>

SyncModel::SyncModel(QObject *parent) : QAbstractTableModel(parent) {}

int SyncModel::rowCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return static_cast<int>(records.size());
}

int SyncModel::columnCount(const QModelIndex &parent) const {
    if (parent.isValid()) return 0;
    return 4; // Ścieżka, Rozmiar, Czas modyfikacji, Akcja
}

QVariant SyncModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= static_cast<int>(records.size())) {
        return QVariant();
    }

    const auto& record = records[index.row()];

    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        switch (index.column()) {
            case 0: return QString::fromStdString(record.relativePath);
            case 1: return record.isDirectory ? QString("<Katalog>") : formatSize(record.size);
            case 2: return QString("N/A"); // Do implementacji: konwersja std::filesystem::file_time_type na QString
            case 3: 
                if (role == Qt::EditRole) {
                    return static_cast<int>(record.recommendedAction);
                }
                return actionToString(record.recommendedAction);
        }
    } else if (role == Qt::BackgroundRole) {
        if (record.recommendedAction == SyncAction::Conflict) {
            return QColor(255, 200, 200); // Czerwone tło dla konfliktów
        }
    }

    return QVariant();
}

QVariant SyncModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
        switch (section) {
            case 0: return QString("Ścieżka względna");
            case 1: return QString("Rozmiar");
            case 2: return QString("Modyfikacja");
            case 3: return QString("Akcja");
        }
    }
    return QVariant();
}

Qt::ItemFlags SyncModel::flags(const QModelIndex &index) const {
    Qt::ItemFlags defaultFlags = QAbstractTableModel::flags(index);
    if (index.isValid() && index.column() == 3) {
        return defaultFlags | Qt::ItemIsEditable;
    }
    return defaultFlags;
}

bool SyncModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    if (index.isValid() && role == Qt::EditRole && index.column() == 3) {
        records[index.row()].recommendedAction = static_cast<SyncAction>(value.toInt());
        emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
        return true;
    }
    return false;
}

void SyncModel::setRecords(const std::vector<FileRecord>& newRecords) {
    beginResetModel();
    records = newRecords;
    endResetModel();
}

const std::vector<FileRecord>& SyncModel::getRecords() const {
    return records;
}

QString SyncModel::formatSize(uintmax_t bytes) const {
    if (bytes < 1024) return QString("%1 B").arg(bytes);
    if (bytes < 1024 * 1024) return QString("%1 KB").arg(bytes / 1024);
    return QString("%1 MB").arg(bytes / (1024 * 1024));
}

QString SyncModel::actionToString(SyncAction action) const {
    switch (action) {
        case SyncAction::None: return "Brak";
        case SyncAction::CopyToRemote: return "Kopiuj na serwer";
        case SyncAction::CopyToLocal: return "Pobierz lokalnie";
        case SyncAction::DeleteRemote: return "Usuń na serwerze";
        case SyncAction::DeleteLocal: return "Usuń lokalnie";
        case SyncAction::Conflict: return "KONFLIKT (Zablokowano)";
        default: return "Nieznana";
    }
}