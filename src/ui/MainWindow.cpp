#include "MainWindow.h"

#include <QCloseEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

#include "FileManager.h"
#include "TabHoaDon.h"
#include "TabPhong.h"
#include "TabSinhVien.h"
#include "TabThongKe.h"
#include "TabToaNha.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Quản lý KTX Khu B");
    resize(1100, 700);

    FileManager::loadAll(m_data);

    QWidget *central = new QWidget(this);
    QVBoxLayout *rootLayout = new QVBoxLayout(central);

    // Thanh tieu de + nut Luu
    QHBoxLayout *topBar = new QHBoxLayout();
    QLabel *lblTitle = new QLabel("HỆ THỐNG QUẢN LÝ KÝ TÚC XÁ KHU B", this);
    lblTitle->setObjectName("appTitle");
    m_btnSave = new QPushButton("Lưu dữ liệu", this);
    m_btnSave->setObjectName("btnSave");
    topBar->addWidget(lblTitle);
    topBar->addStretch();
    topBar->addWidget(m_btnSave);
    rootLayout->addLayout(topBar);

    // 5 tab chuc nang
    m_tabs = new QTabWidget(this);
    m_tabToaNha = new TabToaNha(m_data, this);
    m_tabPhong = new TabPhong(m_data, this);
    m_tabSinhVien = new TabSinhVien(m_data, this);
    m_tabHoaDon = new TabHoaDon(m_data, this);
    m_tabThongKe = new TabThongKe(m_data, this);

    m_tabs->addTab(m_tabToaNha, "Tòa nhà");
    m_tabs->addTab(m_tabPhong, "Phòng");
    m_tabs->addTab(m_tabSinhVien, "Sinh viên");
    m_tabs->addTab(m_tabHoaDon, "Hóa đơn");
    m_tabs->addTab(m_tabThongKe, "Thống kê");
    rootLayout->addWidget(m_tabs);

    setCentralWidget(central);

    connect(m_btnSave, &QPushButton::clicked, this, &MainWindow::onSaveClicked);
    connect(m_tabToaNha, &TabToaNha::dataChanged, this, &MainWindow::onDataChanged);
    connect(m_tabPhong, &TabPhong::dataChanged, this, &MainWindow::onDataChanged);
    connect(m_tabSinhVien, &TabSinhVien::dataChanged, this, &MainWindow::onDataChanged);
    connect(m_tabHoaDon, &TabHoaDon::dataChanged, this, &MainWindow::onDataChanged);
    connect(m_tabThongKe, &TabThongKe::dataChanged, this, &MainWindow::onDataChanged);

    applyStyle();
}

void MainWindow::onSaveClicked() {
    if (FileManager::saveAll(m_data)) {
        QMessageBox::information(this, "Thành công", "Đã lưu toàn bộ dữ liệu ra thư mục data/.");
    } else {
        QMessageBox::warning(this, "Lỗi", "Không thể ghi dữ liệu ra thư mục data/.");
    }
}

void MainWindow::onDataChanged() {
    m_tabToaNha->refreshData();
    m_tabPhong->refreshData();
    m_tabSinhVien->refreshData();
    m_tabHoaDon->refreshData();
    m_tabThongKe->refreshData();
}

void MainWindow::closeEvent(QCloseEvent *event) {
    FileManager::saveAll(m_data);
    event->accept();
}

void MainWindow::applyStyle() {
    setStyleSheet(
        "QWidget { font-family: 'Segoe UI', Arial, sans-serif; font-size: 13px; color: #1f2937; }"
        "QMainWindow { background-color: #f3f4f6; }"
        "#appTitle { font-size: 16px; font-weight: bold; color: #1e3a8a; }"
        "#btnSave { background-color: #16a34a; color: white; font-weight: bold; padding: 6px 14px; border-radius: 4px; }"
        "#btnSave:hover { background-color: #15803d; }"
        "QPushButton { background-color: #2563eb; color: white; padding: 6px 12px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #1d4ed8; }"
        "QLineEdit, QComboBox { background-color: white; border: 1px solid #d1d5db; border-radius: 4px; padding: 5px 8px; }"
        "QTableWidget { background-color: white; border: 1px solid #d1d5db; gridline-color: #e5e7eb; }"
        "QHeaderView::section { background-color: #e5e7eb; font-weight: bold; padding: 6px; border: none; }"
        "QTabBar::tab { background: #e5e7eb; padding: 8px 16px; margin-right: 2px; border-top-left-radius: 4px; border-top-right-radius: 4px; }"
        "QTabBar::tab:selected { background: white; font-weight: bold; color: #1e3a8a; }"
    );
}
