# D2 – Tài liệu Thiết kế & Sơ đồ lớp (Class Diagram)

## 1. Sơ đồ lớp (Class Diagram – khớp 100% với mã nguồn C++11)

```mermaid
classDiagram
    class NhanVien {
        <<abstract>>
        -string maNV
        -string hoTen
        +trim(s)$ string
        +NhanVien(ma, ten)
        +virtual ~NhanVien()
        +getMaNV() const string&
        +getHoTen() const string&
        +capNhatHoTen(tenMoi) bool
        +tinhLuong()* double
        +getLoai()* string
        +moTaChiTiet()* string
        +capNhatChamCong(giaTri)* bool
        +getDonViChamCong()* string
    }

    class NVFullTime {
        -double luongCoBan
        -int soNgayCong
        -double phuCap
        -double thuong
        +NGAY_CONG_CHUAN$ : int = 22
        +NVFullTime(ma, ten, lcb, ngayCong, pc, mucThuong)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getPhuCap() double
        +getThuong() double
        +capNhatLuongCoBan(luongMoi) bool
        +capNhatPhuCap(phuCapMoi) bool
        +capNhatThuong(thuongMoi) bool
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +getDonViChamCong() string
    }

    class NVPartTime {
        -double soGioLam
        -double luongTheoGio
        +GIO_LAM_TOI_DA$ : int = 744
        +NVPartTime(ma, ten, gioLam, donGiaGio)
        +getSoGioLam() double
        +getLuongTheoGio() double
        +capNhatLuongTheoGio(donGiaMoi) bool
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +getDonViChamCong() string
    }

    class NVQuanLy {
        -double luongCoBan
        -int soNgayCong
        -double heSoChucVu
        -double phuCapChucVu
        +NGAY_CONG_CHUAN$ : int = 22
        +NVQuanLy(ma, ten, lcb, ngayCong, heSo, pcChucVu)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getHeSoChucVu() double
        +getPhuCapChucVu() double
        +capNhatLuongCoBan(luongMoi) bool
        +capNhatHeSoChucVu(heSoMoi) bool
        +capNhatPhuCapChucVu(phuCapMoi) bool
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +getDonViChamCong() string
    }

    class NVSale {
        -double luongCoBan
        -int soNgayCong
        -double doanhSo
        -double tiLeHoaHong
        +NGAY_CONG_CHUAN$ : int = 22
        +NVSale(ma, ten, lcb, ngayCong, ds, tiLe)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getDoanhSo() double
        +getTiLeHoaHong() double
        +capNhatLuongCoBan(luongMoi) bool
        +capNhatDoanhSo(doanhSoMoi) bool
        +capNhatTiLeHoaHong(tiLeMoi) bool
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +getDonViChamCong() string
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
        +chamCong(maNV, giaTri) bool
        +soLuongNhanVien() size_t
        +getDanhSach() const vector&
        +timTheoMa(maNV) const NhanVien*
        +timTheoMaMutable(maNV) NhanVien*
        +locTheoLoai(loai) vector~const NhanVien*~
        +locTheoKhoangLuong(minLuong, maxLuong) vector~const NhanVien*~
        +tinhTongQuyLuong() double
        +timLuongCaoNhat() const NhanVien*
        +thongKeTheoLoai() map~string, ThongKeLoai~
        +xuatBangLuongCSV(duongDan) bool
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

1. **`NhanVien` (Lớp cơ sở trừu tượng):** Giữ 2 thuộc tính dùng chung (`maNV`, `hoTen`), hàm tiện ích tĩnh `trim`, `virtual ~NhanVien()` và 5 hàm thuần ảo (`tinhLuong()`, `getLoai()`, `moTaChiTiet()`, `capNhatChamCong(giaTri)`, `getDonViChamCong()`).
2. **`NVFullTime`:** Lưu `luongCoBan`, `soNgayCong` (`[0, 31]`), `phuCap`, `thuong`:
   $$\text{Lương} = \text{luongCoBan} \times \frac{\text{soNgayCong}}{22} + \text{phuCap} + \text{thuong}$$
   Chấm công chấp nhận số nguyên trong `[0, 31]`.
3. **`NVPartTime`:** Lưu `soGioLam` (`[0, 744]`), `luongTheoGio` (không mang thuộc tính dư thừa từ lớp cha):
   $$\text{Lương} = \text{soGioLam} \times \text{luongTheoGio}$$
   Chấm công chấp nhận số thực trong `[0, 744]`.
4. **`NVQuanLy`:** Lưu `luongCoBan`, `soNgayCong` (`[0, 31]`), `heSoChucVu` (`>= 1.0`), `phuCapChucVu`:
   $$\text{Lương} = \text{luongCoBan} \times \text{heSoChucVu} \times \frac{\text{soNgayCong}}{22} + \text{phuCapChucVu}$$
5. **`NVSale`:** Lưu `luongCoBan`, `soNgayCong` (`[0, 31]`), `doanhSo`, `tiLeHoaHong` (`[0.0, 1.0]`):
   $$\text{Lương} = \text{luongCoBan} \times \frac{\text{soNgayCong}}{22} + \text{doanhSo} \times \text{tiLeHoaHong}$$
6. **`QuanLyNhanSu`:** Quản lý `std::vector<NhanVien*>`, đảm bảo không trùng mã, gọi đa hình cho 3 chức năng mở rộng đã chốt: lọc theo loại & khoảng lương, thống kê quỹ lương 4 loại + tổng + cao nhất, xuất bảng lương ra file CSV. Không chứa `cin`/`cout`, không dùng `dynamic_cast`.
7. **`main.cpp`:** Giao diện Console 7 lựa chọn (hiển thị bảng lương, thêm NV, chấm công, xóa NV, lọc theo loại/khoảng lương, thống kê, xuất CSV).

---

## 3. Quản lý bộ nhớ & Cơ chế Đa hình
- **Giải phóng bộ nhớ tường minh tại 3 vị trí trong `QuanLyNhanSu`:**
  1. `~QuanLyNhanSu()`: duyệt `dsNV` và gọi `delete dsNV[i];`, sau đó `dsNV.clear();`.
  2. `xoaNhanVien(maNV)`: gọi `delete *it;` **trước** `dsNV.erase(it);`.
  3. `themNhanVien(nv)`: nếu mã nhân viên bị trùng, gọi `delete nv;` **trước** khi trả về `false`.
- **Chống Shallow Copy / Double Free:** Khai báo `= delete` cho copy constructor và `operator=` của `QuanLyNhanSu`.
- **Virtual Destructor:** `virtual ~NhanVien() = default;` đảm bảo giải phóng đúng lớp con trước lớp cha.
- **Đa hình thực chất:** Mọi phép tính lương, chấm công, thống kê, lọc khoảng lương, in bảng và xuất CSV đều gọi qua `NhanVien*` (`vtable`/`vptr`), **không dùng `if/switch` theo loại và không dùng `dynamic_cast`**.
