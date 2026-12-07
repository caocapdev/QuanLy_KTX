#include "TabHoaDon.h"
#include <QLabel>
#include <QVBoxLayout>

TabHoaDon::TabHoaDon(DormData &data, QWidget *parent)
    : QWidget(parent), m_data(data) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *lbl = new QLabel("Quản lý Hóa đơn", this);
    lbl->setAlignment(Qt::AlignCenter);
    layout->addWidget(lbl);
}

void TabHoaDon::refreshData() {}
