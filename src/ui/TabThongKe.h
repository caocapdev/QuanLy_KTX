#ifndef TABTHONGKE_H
#define TABTHONGKE_H

#include <QWidget>
#include "Models.h"

class TabThongKe : public QWidget {
    Q_OBJECT
public:
    explicit TabThongKe(DormData &data, QWidget *parent = nullptr);
    void refreshData();
signals:
    void dataChanged();
private:
    DormData &m_data;
};

#endif // TABTHONGKE_H
