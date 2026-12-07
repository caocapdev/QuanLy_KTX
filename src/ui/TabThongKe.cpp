#include "TabThongKe.h"
#include <QLabel>
#include <QVBoxLayout>

TabThongKe::TabThongKe(DormData &data, QWidget *parent)
    : QWidget(parent), m_data(data) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *lbl = new QLabel("Thống kê KTX", this);
    lbl->setAlignment(Qt::AlignCenter);
    layout->addWidget(lbl);
}

void TabThongKe::refreshData() {}
