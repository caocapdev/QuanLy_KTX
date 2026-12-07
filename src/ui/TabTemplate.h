#ifndef TABTEMPLATE_H
#define TABTEMPLATE_H

#include <QWidget>
#include "Models.h"

class QLineEdit;
class QComboBox;
class QPushButton;
class QTableWidget;

class TabTemplate : public QWidget {
    Q_OBJECT

public:
    explicit TabTemplate(DormData &data, QWidget *parent = nullptr);
    void refreshTable();

signals:
    void dataChanged();

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onClear();
    void onSearch();
    void onSort();
    void onRowClicked(int row, int column);

private:
    int findIndexById(const QString &ma) const;

    DormData &m_data;
    QLineEdit *m_edtMa;
    QLineEdit *m_edtTen;
    QComboBox *m_cboLoai;
    QLineEdit *m_edtSearch;
    QPushButton *m_btnAdd;
    QPushButton *m_btnEdit;
    QPushButton *m_btnDelete;
    QPushButton *m_btnClear;
    QPushButton *m_btnSort;
    QTableWidget *m_table;
    bool m_sortAsc;
};

#endif // TABTEMPLATE_H
