#include "TabPhong.h"
#include <QLabel>
#include <QVBoxLayout>

TabPhong::TabPhong(DormData &data, QWidget *parent)
    : QWidget(parent), m_data(data) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *lbl = new QLabel("Quản lý Phòng", this);
    lbl->setAlignment(Qt::AlignCenter);
    layout->addWidget(lbl);
}

void TabPhong::refreshData() {}
