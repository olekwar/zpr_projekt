/**
 * @file ActionDelegate.cpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 */

#include "gui/ActionDelegate.hpp"
#include "core/FileRecord.hpp"

ActionDelegate::ActionDelegate(QObject *parent) : QStyledItemDelegate(parent) {}

QWidget *ActionDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &/*option*/, const QModelIndex &/*index*/) const {
    QComboBox *editor = new QComboBox(parent);
    
    // Należy zachować kolejność zgodną z definicją enum class SyncAction
    editor->addItem("Brak", static_cast<int>(SyncAction::None));
    editor->addItem("Kopiuj na serwer", static_cast<int>(SyncAction::CopyToRemote));
    editor->addItem("Pobierz lokalnie", static_cast<int>(SyncAction::CopyToLocal));
    editor->addItem("Usuń na serwerze", static_cast<int>(SyncAction::DeleteRemote));
    editor->addItem("Usuń lokalnie", static_cast<int>(SyncAction::DeleteLocal));
    
    // Zgodnie z poleceniem, interfejs (w tym edytor) musi być w języku polskim
    return editor;
}

void ActionDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const {
    int value = index.model()->data(index, Qt::EditRole).toInt();
    QComboBox *comboBox = static_cast<QComboBox*>(editor);
    
    int comboIndex = comboBox->findData(value);
    if (comboIndex >= 0) {
        comboBox->setCurrentIndex(comboIndex);
    }
}

void ActionDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const {
    QComboBox *comboBox = static_cast<QComboBox*>(editor);
    int value = comboBox->currentData().toInt();
    model->setData(index, value, Qt::EditRole);
}

void ActionDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &/*index*/) const {
    editor->setGeometry(option.rect);
}