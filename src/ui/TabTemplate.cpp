#include "TabTemplate.h"

#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

TabTemplate::TabTemplate(DormData &data, QWidget *parent)
    : QWidget(parent), m_data(data), m_sortAsc(true) {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 1. Form nhap lieu
    QFormLayout *formLayout = new QFormLayout();
    m_edtMa = new QLineEdit(this);
    m_edtTen = new QLineEdit(this);
    m_cboLoai = new QComboBox(this);
    m_cboLoai->addItems({"ĐHQG-HCM", "Liên kết", "Khác"});

    formLayout->addRow("Mã:", m_edtMa);
    formLayout->addRow("Tên:", m_edtTen);
    formLayout->addRow("Phân loại:", m_cboLoai);
    mainLayout->addLayout(formLayout);

    // 2. Hang nut chuc nang
    QHBoxLayout *btnLayout = new QHBoxLayout();
    m_btnAdd = new QPushButton("Thêm", this);
    m_btnEdit = new QPushButton("Sửa", this);
    m_btnDelete = new QPushButton("Xóa", this);
    m_btnClear = new QPushButton("Làm mới", this);
    btnLayout->addWidget(m_btnAdd);
    btnLayout->addWidget(m_btnEdit);
    btnLayout->addWidget(m_btnDelete);
    btnLayout->addWidget(m_btnClear);
    btnLayout->addStretch();
    mainLayout->addLayout(btnLayout);

    // 3. Thanh tim kiem + nut sap xep
    QHBoxLayout *searchLayout = new QHBoxLayout();
    m_edtSearch = new QLineEdit(this);
    m_edtSearch->setPlaceholderText("Tìm theo mã hoặc tên...");
    m_btnSort = new QPushButton("Sắp xếp A-Z", this);
    searchLayout->addWidget(m_edtSearch);
    searchLayout->addWidget(m_btnSort);
    mainLayout->addLayout(searchLayout);

    // 4. Bang hien thi
    m_table = new QTableWidget(this);
    m_table->setColumnCount(2);
    m_table->setHorizontalHeaderLabels({"Mã", "Tên"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    mainLayout->addWidget(m_table);

    // Ket noi signal/slot (khong dung lambda)
    connect(m_btnAdd, &QPushButton::clicked, this, &TabTemplate::onAdd);
    connect(m_btnEdit, &QPushButton::clicked, this, &TabTemplate::onEdit);
    connect(m_btnDelete, &QPushButton::clicked, this, &TabTemplate::onDelete);
    connect(m_btnClear, &QPushButton::clicked, this, &TabTemplate::onClear);
    connect(m_edtSearch, &QLineEdit::textChanged, this, &TabTemplate::onSearch);
    connect(m_btnSort, &QPushButton::clicked, this, &TabTemplate::onSort);
    connect(m_table, &QTableWidget::cellClicked, this, &TabTemplate::onRowClicked);

    refreshTable();
}

int TabTemplate::findIndexById(const QString &ma) const {
    for (int i = 0; i < m_data.dsTruong.size(); ++i) {
        if (m_data.dsTruong[i].maTruong == ma) {
            return i;
        }
    }
    return -1;
}

void TabTemplate::refreshTable() {
    QString keyword = m_edtSearch->text().trimmed().toLower();
    m_table->setRowCount(0);

    for (int i = 0; i < m_data.dsTruong.size(); ++i) {
        const Truong &item = m_data.dsTruong[i];
        if (!keyword.isEmpty()) {
            bool matchMa = item.maTruong.toLower().contains(keyword);
            bool matchTen = item.tenTruong.toLower().contains(keyword);
            if (!matchMa && !matchTen) {
                continue;
            }
        }
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(item.maTruong));
        m_table->setItem(row, 1, new QTableWidgetItem(item.tenTruong));
    }
}

void TabTemplate::onAdd() {
    QString ma = m_edtMa->text().trimmed();
    QString ten = m_edtTen->text().trimmed();
    if (ma.isEmpty() || ten.isEmpty()) {
        QMessageBox::warning(this, "Thiếu thông tin", "Vui lòng nhập đầy đủ Mã và Tên.");
        return;
    }
    if (findIndexById(ma) != -1) {
        QMessageBox::warning(this, "Trùng mã", "Mã đã tồn tại trong danh sách.");
        return;
    }

    Truong item;
    item.maTruong = ma;
    item.tenTruong = ten;
    m_data.dsTruong.append(item);

    refreshTable();
    onClear();
    emit dataChanged();
}

void TabTemplate::onEdit() {
    QString ma = m_edtMa->text().trimmed();
    int idx = findIndexById(ma);
    if (idx == -1) {
        QMessageBox::warning(this, "Không tìm thấy", "Chọn dòng cần sửa hoặc nhập đúng Mã.");
        return;
    }
    QString ten = m_edtTen->text().trimmed();
    if (ten.isEmpty()) {
        QMessageBox::warning(this, "Thiếu thông tin", "Tên không được để trống.");
        return;
    }

    m_data.dsTruong[idx].tenTruong = ten;
    refreshTable();
    emit dataChanged();
}

void TabTemplate::onDelete() {
    QString ma = m_edtMa->text().trimmed();
    int idx = findIndexById(ma);
    if (idx == -1) {
        QMessageBox::warning(this, "Không tìm thấy", "Vui lòng chọn dòng cần xóa.");
        return;
    }

    m_data.dsTruong.removeAt(idx);
    refreshTable();
    onClear();
    emit dataChanged();
}

void TabTemplate::onClear() {
    m_edtMa->clear();
    m_edtTen->clear();
    m_cboLoai->setCurrentIndex(0);
    m_table->clearSelection();
}

void TabTemplate::onSearch() {
    refreshTable();
}

void TabTemplate::onSort() {
    int n = m_data.dsTruong.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            bool needSwap = m_sortAsc
                ? (m_data.dsTruong[i].maTruong > m_data.dsTruong[j].maTruong)
                : (m_data.dsTruong[i].maTruong < m_data.dsTruong[j].maTruong);
            if (needSwap) {
                Truong tmp = m_data.dsTruong[i];
                m_data.dsTruong[i] = m_data.dsTruong[j];
                m_data.dsTruong[j] = tmp;
            }
        }
    }
    m_sortAsc = !m_sortAsc;
    m_btnSort->setText(m_sortAsc ? "Sắp xếp A-Z" : "Sắp xếp Z-A");
    refreshTable();
}

void TabTemplate::onRowClicked(int row, int column) {
    Q_UNUSED(column);
    if (row < 0 || row >= m_table->rowCount()) return;
    m_edtMa->setText(m_table->item(row, 0)->text());
    m_edtTen->setText(m_table->item(row, 1)->text());
}
