#ifndef TABSINHVIEN_H
#define TABSINHVIEN_H

#include <QWidget>
#include "Models.h"

class TabSinhVien : public QWidget {
    Q_OBJECT
public:
    explicit TabSinhVien(DormData &data, QWidget *parent = nullptr);
    void refreshData();
signals:
    void dataChanged();
private:
    DormData &m_data;
};

#endif // TABSINHVIEN_H
