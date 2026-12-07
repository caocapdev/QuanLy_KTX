#ifndef TABHOADON_H
#define TABHOADON_H

#include <QWidget>
#include "Models.h"

class TabHoaDon : public QWidget {
    Q_OBJECT
public:
    explicit TabHoaDon(DormData &data, QWidget *parent = nullptr);
    void refreshData();
signals:
    void dataChanged();
private:
    DormData &m_data;
};

#endif // TABHOADON_H
