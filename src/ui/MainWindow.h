#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Models.h"

class QTabWidget;
class QPushButton;
class TabToaNha;
class TabPhong;
class TabSinhVien;
class TabHoaDon;
class TabThongKe;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onSaveClicked();
    void onDataChanged();

private:
    void applyStyle();

    DormData m_data;
    QTabWidget *m_tabs;
    QPushButton *m_btnSave;
    TabToaNha *m_tabToaNha;
    TabPhong *m_tabPhong;
    TabSinhVien *m_tabSinhVien;
    TabHoaDon *m_tabHoaDon;
    TabThongKe *m_tabThongKe;
};

#endif // MAINWINDOW_H
