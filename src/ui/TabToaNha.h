#ifndef TABTOANHA_H
#define TABTOANHA_H

#include <QWidget>
#include "Models.h"

class TabToaNha : public QWidget {
    Q_OBJECT
public:
    explicit TabToaNha(DormData &data, QWidget *parent = nullptr);
    void refreshData();
signals:
    void dataChanged();
private:
    DormData &m_data;
};

#endif // TABTOANHA_H
