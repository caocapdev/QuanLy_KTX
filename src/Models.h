#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QVector>

struct ToaNha {
    QString maToa;
    QString cumNha;
    int soTang = 0;
    QString gioiTinhToa; // Nam / Nữ / Cả hai
    QString tenTruongNha;
    QString sdtTruongNha;
};

struct LoaiPhong {
    QString maLoai;
    QString tenLoai;
    int sucChua = 0;
    bool coMayLanh = false;
    long long giaPhongThang = 0;
};

struct Phong {
    QString maPhong;
    QString maToa;
    int tang = 0;
    QString maLoai;
    QString gioiTinhPhong;
    int soNguoiHienTai = 0;
    QString trangThai; // Hoạt động / Đang sửa chữa
};

struct Truong {
    QString maTruong;
    QString tenTruong;
};

struct SinhVien {
    QString mssv;
    QString hoTen;
    QString gioiTinh;
    QString sdt;
    QString queQuan;
    QString maTruong;
    QString maPhong;
    QString ngayVao;
    QString ngayHetHan;
    QString trangThai; // Đang ở / Đã trả phòng
};

struct HoaDon {
    QString maHD;
    QString loaiHoaDon; // TIEN_PHONG, DIEN_NUOC, BAO_HIEM, TIEN_PHAT, KHAC
    QString maPhong;
    QString mssv;
    QString ngayLap;
    QString hanDong;
    int chiSoDienCu = 0;
    int chiSoDienMoi = 0;
    int chiSoNuocCu = 0;
    int chiSoNuocMoi = 0;
    long long soTien = 0;
    QString trangThai; // Chưa đóng / Đã đóng / Quá hạn
    QString ghiChu;
};

struct DormData {
    QVector<Truong> dsTruong;
    QVector<ToaNha> dsToaNha;
    QVector<LoaiPhong> dsLoaiPhong;
    QVector<Phong> dsPhong;
    QVector<SinhVien> dsSinhVien;
    QVector<HoaDon> dsHoaDon;
};

#endif // MODELS_H
