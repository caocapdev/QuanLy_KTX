#include "TabSinhVien.h"
#include <QLabel>
#include <QVBoxLayout>

TabSinhVien::TabSinhVien(DormData &data, QWidget *parent)
    : QWidget(parent), m_data(data) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *lbl = new QLabel("Quản lý Sinh viên", this);
    lbl->setAlignment(Qt::AlignCenter);
    layout->addWidget(lbl);
}

void TabSinhVien::refreshData() {}
