#include "TabToaNha.h"
#include <QLabel>
#include <QVBoxLayout>

TabToaNha::TabToaNha(DormData &data, QWidget *parent)
    : QWidget(parent), m_data(data) {
    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *lbl = new QLabel("Quản lý Tòa nhà", this);
    lbl->setAlignment(Qt::AlignCenter);
    layout->addWidget(lbl);
}

void TabToaNha::refreshData() {}
