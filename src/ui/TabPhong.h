#ifndef TABPHONG_H
#define TABPHONG_H

#include <QWidget>
#include "Models.h"

class TabPhong : public QWidget {
    Q_OBJECT
public:
    explicit TabPhong(DormData &data, QWidget *parent = nullptr);
    void refreshData();
signals:
    void dataChanged();
private:
    DormData &m_data;
};

#endif // TABPHONG_H
