# D2 – Tài liệu Thiết kế & Sơ đồ lớp (Class Diagram)

## 1. Sơ đồ lớp (Class Diagram – khớp 100% với mã nguồn C++11)

```mermaid
classDiagram
    class NhanVien {
        <<abstract>>
        -string maNV
        -string hoTen
        +SO_THANG$ : int = 12
        +trim(s)$ string
        +laThangHopLe(thang)$ bool
        +soNgayToiDaCuaThang(thang)$ int
        +NhanVien(ma, ten)
        +virtual ~NhanVien()
        +getMaNV() const string&
        +getHoTen() const string&
        +capNhatHoTen(tenMoi) bool
        +tinhLuong(thang)* double
        +getLoai()* string
        +moTaChiTiet(thang)* string
        +capNhatChamCong(thang, giaTri)* bool
        +getDonViChamCong(thang)* string
    }

    class NVFullTime {
        -double luongCoBan
        -int soNgayCong[12]
        -double phuCap
        -double thuong
        +NGAY_CONG_CHUAN$ : int = 22
        +NVFullTime(ma, ten, lcb, thang, ngayCong, pc, mucThuong)
        +getLuongCoBan() double
        +getSoNgayCong(thang) int
        +getPhuCap() double
        +getThuong() double
        +capNhatLuongCoBan(luongMoi) bool
        +capNhatPhuCap(phuCapMoi) bool
        +capNhatThuong(thuongMoi) bool
        +tinhLuong(thang) double
        +getLoai() string
        +moTaChiTiet(thang) string
        +capNhatChamCong(thang, giaTri) bool
        +getDonViChamCong(thang) string
    }

    class NVPartTime {
        -double soGioLam[12]
        -double luongTheoGio
        +NVPartTime(ma, ten, thang, gioLam, donGiaGio)
        +getSoGioLam(thang) double
        +getLuongTheoGio() double
        +capNhatLuongTheoGio(donGiaMoi) bool
        +tinhLuong(thang) double
        +getLoai() string
        +moTaChiTiet(thang) string
        +capNhatChamCong(thang, giaTri) bool
        +getDonViChamCong(thang) string
    }

    class NVQuanLy {
        -double luongCoBan
        -int soNgayCong[12]
        -double heSoChucVu
        -double phuCapChucVu
        +NGAY_CONG_CHUAN$ : int = 22
        +NVQuanLy(ma, ten, lcb, thang, ngayCong, heSo, pcChucVu)
        +getLuongCoBan() double
        +getSoNgayCong(thang) int
        +getHeSoChucVu() double
        +getPhuCapChucVu() double
        +capNhatLuongCoBan(luongMoi) bool
        +capNhatHeSoChucVu(heSoMoi) bool
        +capNhatPhuCapChucVu(phuCapMoi) bool
        +tinhLuong(thang) double
        +getLoai() string
        +moTaChiTiet(thang) string
        +capNhatChamCong(thang, giaTri) bool
        +getDonViChamCong(thang) string
    }

    class NVSale {
        -double luongCoBan
        -int soNgayCong[12]
        -double doanhSo
        -double tiLeHoaHong
        +NGAY_CONG_CHUAN$ : int = 22
        +NVSale(ma, ten, lcb, thang, ngayCong, ds, tiLe)
        +getLuongCoBan() double
        +getSoNgayCong(thang) int
        +getDoanhSo() double
        +getTiLeHoaHong() double
        +capNhatLuongCoBan(luongMoi) bool
        +capNhatDoanhSo(doanhSoMoi) bool
        +capNhatTiLeHoaHong(tiLeMoi) bool
        +tinhLuong(thang) double
        +getLoai() string
        +moTaChiTiet(thang) string
        +capNhatChamCong(thang, giaTri) bool
        +getDonViChamCong(thang) string
    }

    class ThongKeLoai {
        +int soLuong
        +double tongLuong
        +ThongKeLoai()
    }

    class QuanLyNhanSu {
        -vector~NhanVien*~ dsNV
        -toLowerASCII(s)$ string
        +QuanLyNhanSu()
        +~QuanLyNhanSu()
        +tonTaiMa(maNV) bool
        +themNhanVien(nv) bool
        +xoaNhanVien(maNV) bool
        +chamCong(maNV, thang, giaTri) bool
        +soLuongNhanVien() size_t
        +getDanhSach() const vector&
        +timTheoMa(maNV) const NhanVien*
        +timTheoMaMutable(maNV) NhanVien*
        +locTheoLoai(loai) vector~const NhanVien*~
        +locTheoKhoangLuong(thang, minLuong, maxLuong) vector~const NhanVien*~
        +tinhTongQuyLuong(thang) double
        +timLuongCaoNhat(thang) const NhanVien*
        +thongKeTheoLoai(thang) map~string, ThongKeLoai~
        +xuatBangLuongCSV(thang, duongDan) bool
        +khoiTaoDuLieuMau() void
    }

    NhanVien <|-- NVFullTime : kế thừa (is-a)
    NhanVien <|-- NVPartTime : kế thừa (is-a)
    NhanVien <|-- NVQuanLy : kế thừa (is-a)
    NhanVien <|-- NVSale : kế thừa (is-a)
    QuanLyNhanSu *-- "0..*" NhanVien : sở hữu & quản lý (Composition)
    QuanLyNhanSu ..> ThongKeLoai : trả về thống kê
```

---

## 2. Trách nhiệm từng lớp

1. **`NhanVien` (Lớp cơ sở trừu tượng):** Giữ 2 thuộc tính dùng chung (`maNV`, `hoTen`), hằng `SO_THANG = 12`, các hàm tiện ích tĩnh (`trim`, `laThangHopLe`, `soNgayToiDaCuaThang`), `virtual ~NhanVien()` và 5 hàm thuần ảo theo tháng (`tinhLuong(thang)`, `getLoai()`, `moTaChiTiet(thang)`, `capNhatChamCong(thang, giaTri)`, `getDonViChamCong(thang)`).
2. **`NVFullTime`:** Lưu mảng `soNgayCong[12]`. Nếu `soNgayCong[thang - 1] == 0` thì lương tháng đó là `0`; ngược lại:
   $$\text{Lương}(t) = \text{luongCoBan} \times \frac{\text{soNgayCong}[t-1]}{22} + \text{phuCap} + \text{thuong}$$
   Chấm công chấp nhận số nguyên trong `[0, soNgayToiDaCuaThang(thang)]`.
3. **`NVPartTime`:** Lưu mảng `soGioLam[12]` (không mang thuộc tính dư thừa từ lớp cha):
   $$\text{Lương}(t) = \text{soGioLam}[t-1] \times \text{luongTheoGio}$$
   Chấm công chấp nhận số thực trong `[0, soNgayToiDaCuaThang(thang) * 24]`.
4. **`NVQuanLy`:** Lưu mảng `soNgayCong[12]`. Nếu `soNgayCong[thang - 1] == 0` thì lương là `0`; ngược lại:
   $$\text{Lương}(t) = \text{luongCoBan} \times \text{heSoChucVu} \times \frac{\text{soNgayCong}[t-1]}{22} + \text{phuCapChucVu}$$
5. **`NVSale`:** Lưu mảng `soNgayCong[12]`. Nếu `soNgayCong[thang - 1] == 0` thì lương là `0`; ngược lại:
   $$\text{Lương}(t) = \text{luongCoBan} \times \frac{\text{soNgayCong}[t-1]}{22} + \text{doanhSo} \times \text{tiLeHoaHong}$$
6. **`QuanLyNhanSu`:** Quản lý `std::vector<NhanVien*>`, đảm bảo không trùng mã, gọi đa hình theo tháng cho 3 chức năng mở rộng đã chốt: lọc theo loại & khoảng lương tháng, thống kê quỹ lương 4 loại + tổng + cao nhất theo tháng, xuất bảng lương tháng ra file CSV. Không chứa `cin`/`cout`, không dùng `dynamic_cast`.
7. **`main.cpp`:** Giao diện Console 7 lựa chọn (xem bảng lương tháng `1–12`, thêm NV, chấm công theo tháng, xóa NV, lọc theo loại/khoảng lương, thống kê theo tháng, xuất CSV theo tháng).

---

## 3. Quản lý bộ nhớ & Cơ chế Đa hình
- **Giải phóng bộ nhớ tường minh tại 3 vị trí trong `QuanLyNhanSu`:**
  1. `~QuanLyNhanSu()`: duyệt `dsNV` và gọi `delete dsNV[i];`, sau đó `dsNV.clear();`.
  2. `xoaNhanVien(maNV)`: gọi `delete *it;` **trước** `dsNV.erase(it);`.
  3. `themNhanVien(nv)`: nếu mã nhân viên bị trùng, gọi `delete nv;` **trước** khi trả về `false`.
- **Chống Shallow Copy / Double Free:** Khai báo `= delete` cho copy constructor và `operator=` của `QuanLyNhanSu`.
- **Virtual Destructor:** `virtual ~NhanVien() = default;` đảm bảo giải phóng đúng lớp con trước lớp cha.
- **Đa hình thực chất:** Mọi phép tính lương, chấm công, thống kê, lọc khoảng lương, in bảng và xuất CSV theo tháng đều gọi qua `NhanVien*` (`vtable`/`vptr`), **không dùng `if/switch` theo loại và không dùng `dynamic_cast`**.
