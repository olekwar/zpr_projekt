/**
 * @file ActionDelegate.hpp
 * @author Mateusz Kowalczuk (331172), Aleksander Tytus (331189)
 * @brief Item delegate providing a QComboBox to quickly change synchronization actions.
 */

#pragma once

#include <QStyledItemDelegate>
#include <QComboBox>

class ActionDelegate : public QStyledItemDelegate {
    Q_OBJECT

public:
    explicit ActionDelegate(QObject *parent = nullptr);

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};