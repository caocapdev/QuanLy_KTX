# Tổng Quan Dự Án: Quản Lý Ký Túc Xá Khu B (C++ / Qt)

- **Môn học:** Kỹ thuật lập trình (Lớp `26ICD1` — Thầy Cao Trần Bảo Thương)
- **Nhóm thực hiện:** Nhóm 12 (Trần Cao Cấp, Huỳnh Kỳ Anh, Điền Thành Nhân, Hồ Hoàng Long, Đỗ Lê Đức Minh)
- **Công nghệ:** C++17, Qt Widgets (`QMainWindow`, `QTabWidget`, `QTableWidget`), CMake
- **Phạm vi kiến thức KTLT:** `struct` thuần, hàm con, mảng động / con trỏ (`new[]` / `delete[]` hoặc `QVector` đơn giản), vòng lặp `for`/`if-else`, tìm kiếm tuần tự, sắp xếp cơ bản, đọc/ghi tập tin text (`data/*.txt`).

---

## 1. Mô Hình Dữ Liệu (6 Struct Theo Tài Liệu Nhóm)

1. **`ToaNha`**
   - `maToa` (VD: `C5`, `D4`, `E1`), `cumNha` (`Cụm C`, `Cụm D`, `Cụm E`...), `soTang`, `gioiTinhToa` (`Nam` / `Nữ` / `Cả hai`), `tenTruongNha`, `sdtTruongNha`.
   - *Ràng buộc:* Khi tạo `Phong`, bắt buộc `maToa` tồn tại trong danh sách `ToaNha`, `tang <= soTang`, và giới tính phòng khớp `gioiTinhToa`.

2. **`LoaiPhong`**
   - `maLoai` (VD: `P4_ML`, `P6_THUONG`, `P8_THUONG`), `tenLoai`, `sucChua`, `coMayLanh`, `giaPhongThang`.
   - *Tác dụng:* Chuẩn hóa sức chứa và đơn giá theo loại phòng.

3. **`Phong`**
   - `maPhong` (VD: `C5-402`), `maToa`, `tang`, `maLoai`, `gioiTinhPhong`, `soNguoiHienTai`, `trangThai` (`Hoạt động` / `Đang sửa chữa`).

4. **`Truong`**
   - `maTruong` (VD: `HCMUS`, `HCMUT`, `UIT`), `tenTruong`.
   - *Tác dụng:* Chuẩn hóa danh sách trường liên kết để tra cứu từ `SinhVien::maTruong`.

5. **`SinhVien`**
   - `mssv`, `hoTen`, `gioiTinh`, `sdt`, `queQuan`, `maTruong` (`HCMUS`, `HCMUT`, `UIT`...), `maPhong`, `ngayVao`, `ngayHetHan`, `trangThai` (`Đang ở` / `Đã trả phòng`).

6. **`HoaDon`**
   - `maHD`, `loaiHoaDon` (`TIEN_PHONG`, `DIEN_NUOC`, `BAO_HIEM`, `TIEN_PHAT`, `KHAC`), `maPhong`, `mssv`, `ngayLap`, `hanDong`, các chỉ số điện/nước (`chiSoDienCu`, `chiSoDienMoi`, `chiSoNuocCu`, `chiSoNuocMoi`), `soTien`, `trangThai` (`Chưa đóng` / `Đã đóng` / `Quá hạn`), `ghiChu`.

---

## 2. Cấu Trúc Thư Mục & Phân Công Đúng Theo Nhóm 12

Mỗi người chỉ sửa đúng file `*Manager` và `Tab*` của mình, không đụng vào `Models.h` hay `MainWindow` khi chưa thống nhất.

```text
QuanLyKTX_KhuB/
├── CMakeLists.txt
├── .gitignore
├── main.cpp
├── data/
│   ├── truong.txt
│   ├── toanha.txt
│   ├── loaiphong.txt
│   ├── phong.txt
│   ├── sinhvien.txt
│   └── hoadon.txt
└── src/
    ├── Models.h                        # [Cấp] 6 struct + struct DormData chứa 6 danh sách
    ├── core/
    │   ├── FileManager.h / .cpp        # [Cấp] Thuần C++ (ifstream/ofstream) đọc & ghi 6 file text
    │   ├── ToaNhaManager.h / .cpp      # [Kỳ Anh] Thêm/sửa/xóa/tìm/sắp xếp Tòa nhà & Loại phòng
    │   ├── PhongManager.h / .cpp       # [Nhân] Thêm/sửa/xóa/lọc/kiểm tra Phòng
    │   ├── SinhVienManager.h / .cpp    # [Long] Thêm/sửa/xóa/kiểm tra điều kiện & tìm kiếm SV
    │   └── HoaDonManager.h / .cpp      # [Minh] 5 loại hóa đơn, tính điện nước, thống kê
    └── ui/
        ├── MainWindow.h / .cpp         # [Cấp] Khung QTabWidget + kết nối các tab
        ├── TabTemplate.h / .cpp        # [Cấp] 1 tab mẫu chuẩn để anh em copy làm theo
        ├── TabToaNha.h / .cpp          # [Kỳ Anh] UI Tòa nhà & Loại phòng
        ├── TabPhong.h / .cpp           # [Nhân] UI xem Tòa -> Tầng -> Phòng, lọc phòng
        ├── TabSinhVien.h / .cpp        # [Long] UI tìm kiếm, lọc, thêm/sửa/xóa SV
        ├── TabHoaDon.h / .cpp          # [Minh] UI tạo & cập nhật 5 loại hóa đơn
        └── TabThongKe.h / .cpp         # [Minh] UI doanh thu, công nợ, tỉ lệ lấp đầy KTX
```

### Bảng phân công chi tiết
- **Cấp (Lead — nhánh `main`):** Viết 6 `struct` (`Models.h`), hàm đọc/ghi file thuần C++ (`FileManager`), dựng project Qt (`MainWindow`), làm 1 tab mẫu template (`TabTemplate`), tổng hợp và ghép/sửa để tương thích code anh em.
- **Kỳ Anh (nhánh `feature/toanha`):** Viết `ToaNhaManager` (thêm, sửa, xóa, tìm kiếm, sắp xếp tòa nhà & loại phòng) + thiết kế `TabToaNha`.
- **Nhân (nhánh `feature/phong`):** Viết `PhongManager` (thêm, sửa, xóa phòng, chặn xóa khi còn người, kiểm tra `maToa`/`maLoai` hợp lệ, lọc phòng trống/máy lạnh/2-4-6 người) + thiết kế `TabPhong` (xem tòa -> bấm ra tầng -> bấm ra phòng, lọc phòng).
- **Long (nhánh `feature/sinhvien`):** Viết `SinhVienManager` (thêm, sửa, xóa SV, check trùng MSSV, phòng đầy, sai giới tính, tìm phòng trống khi thêm SV) + thiết kế `TabSinhVien` (tìm kiếm, lọc SV).
- **Minh (nhánh `feature/hoadon`):** Viết `HoaDonManager` (5 loại hóa đơn, tự tính tiền điện nước theo chỉ số nhập, cập nhật đã đóng/chưa đóng/quá hạn, thống kê doanh thu/công nợ/tỉ lệ lấp đầy) + thiết kế `TabHoaDon` & `TabThongKe`.
