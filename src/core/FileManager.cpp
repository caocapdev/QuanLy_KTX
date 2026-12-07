#include "FileManager.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, '|')) {
        parts.push_back(item);
    }
    if (!line.empty() && line.back() == '|') {
        parts.push_back("");
    }
    return parts;
}

static std::string trimCR(std::string s) {
    if (!s.empty() && s.back() == '\r') {
        s.pop_back();
    }
    return s;
}

static QString toQ(const std::string &s) {
    return QString::fromUtf8(s.c_str());
}

static std::string toStd(const QString &s) {
    return s.toUtf8().constData();
}

bool FileManager::loadAll(DormData &data) {
    data.dsTruong.clear();
    data.dsToaNha.clear();
    data.dsLoaiPhong.clear();
    data.dsPhong.clear();
    data.dsSinhVien.clear();
    data.dsHoaDon.clear();

    std::string line;

    {
        std::ifstream in("data/truong.txt");
        if (in.is_open()) {
            while (std::getline(in, line)) {
                line = trimCR(line);
                if (line.empty()) continue;
                std::vector<std::string> p = splitLine(line);
                if (p.size() < 2) continue;
                Truong t;
                t.maTruong = toQ(p[0]);
                t.tenTruong = toQ(p[1]);
                data.dsTruong.append(t);
            }
        }
    }

    {
        std::ifstream in("data/toanha.txt");
        if (in.is_open()) {
            while (std::getline(in, line)) {
                line = trimCR(line);
                if (line.empty()) continue;
                std::vector<std::string> p = splitLine(line);
                if (p.size() < 6) continue;
                ToaNha t;
                t.maToa = toQ(p[0]);
                t.cumNha = toQ(p[1]);
                t.soTang = std::stoi(p[2]);
                t.gioiTinhToa = toQ(p[3]);
                t.tenTruongNha = toQ(p[4]);
                t.sdtTruongNha = toQ(p[5]);
                data.dsToaNha.append(t);
            }
        }
    }

    {
        std::ifstream in("data/loaiphong.txt");
        if (in.is_open()) {
            while (std::getline(in, line)) {
                line = trimCR(line);
                if (line.empty()) continue;
                std::vector<std::string> p = splitLine(line);
                if (p.size() < 5) continue;
                LoaiPhong lp;
                lp.maLoai = toQ(p[0]);
                lp.tenLoai = toQ(p[1]);
                lp.sucChua = std::stoi(p[2]);
                lp.coMayLanh = (std::stoi(p[3]) != 0);
                lp.giaPhongThang = std::stoll(p[4]);
                data.dsLoaiPhong.append(lp);
            }
        }
    }

    {
        std::ifstream in("data/phong.txt");
        if (in.is_open()) {
            while (std::getline(in, line)) {
                line = trimCR(line);
                if (line.empty()) continue;
                std::vector<std::string> p = splitLine(line);
                if (p.size() < 7) continue;
                Phong ph;
                ph.maPhong = toQ(p[0]);
                ph.maToa = toQ(p[1]);
                ph.tang = std::stoi(p[2]);
                ph.maLoai = toQ(p[3]);
                ph.gioiTinhPhong = toQ(p[4]);
                ph.soNguoiHienTai = std::stoi(p[5]);
                ph.trangThai = toQ(p[6]);
                data.dsPhong.append(ph);
            }
        }
    }

    {
        std::ifstream in("data/sinhvien.txt");
        if (in.is_open()) {
            while (std::getline(in, line)) {
                line = trimCR(line);
                if (line.empty()) continue;
                std::vector<std::string> p = splitLine(line);
                if (p.size() < 10) continue;
                SinhVien sv;
                sv.mssv = toQ(p[0]);
                sv.hoTen = toQ(p[1]);
                sv.gioiTinh = toQ(p[2]);
                sv.sdt = toQ(p[3]);
                sv.queQuan = toQ(p[4]);
                sv.maTruong = toQ(p[5]);
                sv.maPhong = toQ(p[6]);
                sv.ngayVao = toQ(p[7]);
                sv.ngayHetHan = toQ(p[8]);
                sv.trangThai = toQ(p[9]);
                data.dsSinhVien.append(sv);
            }
        }
    }

    {
        std::ifstream in("data/hoadon.txt");
        if (in.is_open()) {
            while (std::getline(in, line)) {
                line = trimCR(line);
                if (line.empty()) continue;
                std::vector<std::string> p = splitLine(line);
                if (p.size() < 13) continue;
                HoaDon hd;
                hd.maHD = toQ(p[0]);
                hd.loaiHoaDon = toQ(p[1]);
                hd.maPhong = toQ(p[2]);
                hd.mssv = toQ(p[3]);
                hd.ngayLap = toQ(p[4]);
                hd.hanDong = toQ(p[5]);
                hd.chiSoDienCu = std::stoi(p[6]);
                hd.chiSoDienMoi = std::stoi(p[7]);
                hd.chiSoNuocCu = std::stoi(p[8]);
                hd.chiSoNuocMoi = std::stoi(p[9]);
                hd.soTien = std::stoll(p[10]);
                hd.trangThai = toQ(p[11]);
                hd.ghiChu = toQ(p[12]);
                data.dsHoaDon.append(hd);
            }
        }
    }

    return true;
}

bool FileManager::saveAll(const DormData &data) {
    std::filesystem::create_directories("data");

    {
        std::ofstream out("data/truong.txt", std::ios::trunc);
        if (!out.is_open()) return false;
        for (int i = 0; i < data.dsTruong.size(); ++i) {
            const Truong &t = data.dsTruong[i];
            out << toStd(t.maTruong) << "|" << toStd(t.tenTruong) << "\n";
        }
    }

    {
        std::ofstream out("data/toanha.txt", std::ios::trunc);
        if (!out.is_open()) return false;
        for (int i = 0; i < data.dsToaNha.size(); ++i) {
            const ToaNha &t = data.dsToaNha[i];
            out << toStd(t.maToa) << "|" << toStd(t.cumNha) << "|" << t.soTang << "|"
                << toStd(t.gioiTinhToa) << "|" << toStd(t.tenTruongNha) << "|"
                << toStd(t.sdtTruongNha) << "\n";
        }
    }

    {
        std::ofstream out("data/loaiphong.txt", std::ios::trunc);
        if (!out.is_open()) return false;
        for (int i = 0; i < data.dsLoaiPhong.size(); ++i) {
            const LoaiPhong &lp = data.dsLoaiPhong[i];
            out << toStd(lp.maLoai) << "|" << toStd(lp.tenLoai) << "|" << lp.sucChua << "|"
                << (lp.coMayLanh ? 1 : 0) << "|" << lp.giaPhongThang << "\n";
        }
    }

    {
        std::ofstream out("data/phong.txt", std::ios::trunc);
        if (!out.is_open()) return false;
        for (int i = 0; i < data.dsPhong.size(); ++i) {
            const Phong &ph = data.dsPhong[i];
            out << toStd(ph.maPhong) << "|" << toStd(ph.maToa) << "|" << ph.tang << "|"
                << toStd(ph.maLoai) << "|" << toStd(ph.gioiTinhPhong) << "|"
                << ph.soNguoiHienTai << "|" << toStd(ph.trangThai) << "\n";
        }
    }

    {
        std::ofstream out("data/sinhvien.txt", std::ios::trunc);
        if (!out.is_open()) return false;
        for (int i = 0; i < data.dsSinhVien.size(); ++i) {
            const SinhVien &sv = data.dsSinhVien[i];
            out << toStd(sv.mssv) << "|" << toStd(sv.hoTen) << "|" << toStd(sv.gioiTinh) << "|"
                << toStd(sv.sdt) << "|" << toStd(sv.queQuan) << "|" << toStd(sv.maTruong) << "|"
                << toStd(sv.maPhong) << "|" << toStd(sv.ngayVao) << "|" << toStd(sv.ngayHetHan) << "|"
                << toStd(sv.trangThai) << "\n";
        }
    }

    {
        std::ofstream out("data/hoadon.txt", std::ios::trunc);
        if (!out.is_open()) return false;
        for (int i = 0; i < data.dsHoaDon.size(); ++i) {
            const HoaDon &hd = data.dsHoaDon[i];
            out << toStd(hd.maHD) << "|" << toStd(hd.loaiHoaDon) << "|" << toStd(hd.maPhong) << "|"
                << toStd(hd.mssv) << "|" << toStd(hd.ngayLap) << "|" << toStd(hd.hanDong) << "|"
                << hd.chiSoDienCu << "|" << hd.chiSoDienMoi << "|"
                << hd.chiSoNuocCu << "|" << hd.chiSoNuocMoi << "|"
                << hd.soTien << "|" << toStd(hd.trangThai) << "|" << toStd(hd.ghiChu) << "\n";
        }
    }

    return true;
}
