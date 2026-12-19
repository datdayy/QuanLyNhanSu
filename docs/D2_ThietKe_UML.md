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
        +NGAY_CONG_CHUAN : int = 22
        +NVFullTime(maNV, hoTen, luongCoBan, soNgayCong, phuCap, thuong)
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
        +GIO_LAM_TOI_DA : int = 744
        +NVPartTime(maNV, hoTen, soGioLam, luongTheoGio)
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
        +NGAY_CONG_CHUAN : int = 22
        +NVQuanLy(maNV, hoTen, luongCoBan, soNgayCong, heSoChucVu, phuCapChucVu)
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
        +NGAY_CONG_CHUAN : int = 22
        +NVSale(maNV, hoTen, luongCoBan, soNgayCong, doanhSo, tiLeHoaHong)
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
        -soSanhLuongGiam(a, b)$ bool
        -soSanhLuongTang(a, b)$ bool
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
        +timTheoTen(tuKhoa) vector~const NhanVien*~
        +locTheoLoai(loai) vector~const NhanVien*~
        +locTheoKhoangLuong(minLuong, maxLuong) vector~const NhanVien*~
        +tinhTongQuyLuong() double
        +timLuongCaoNhat() const NhanVien*
        +thongKeTheoLoai() map~string, ThongKeLoai~
        +sapXepTheoLuong(giamDan) void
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

1. **`NhanVien` (Lớp cơ sở trừu tượng):** Chỉ giữ 2 thuộc tính thực sự dùng chung cho mọi nhân viên (`maNV`, `hoTen`), kiểm tra hợp lệ và khai báo giao diện đa hình gồm 5 hàm thuần ảo (`tinhLuong()`, `getLoai()`, `moTaChiTiet()`, `capNhatChamCong()`, `getDonViChamCong()`) cùng `virtual ~NhanVien()`.
2. **`NVFullTime`:** Nhân viên toàn thời gian (giữ `luongCoBan`, `soNgayCong`, `phuCap`, `thuong`). Công thức:
   $$\text{Lương} = \text{luongCoBan} \times \frac{\text{soNgayCong}}{22} + \text{phuCap} + \text{thuong}$$
   Chấm công chấp nhận số nguyên trong `[0, 31]`.
3. **`NVPartTime`:** Nhân viên bán thời gian (chỉ giữ `soGioLam`, `luongTheoGio` — không mang thuộc tính dư thừa từ lớp cha). Công thức:
   $$\text{Lương} = \text{soGioLam} \times \text{luongTheoGio}$$
   Chấm công chấp nhận số thực trong `[0, 744]`.
4. **`NVQuanLy`:** Nhân viên quản lý (`luongCoBan`, `soNgayCong`, `heSoChucVu`, `phuCapChucVu`). Công thức:
   $$\text{Lương} = \text{luongCoBan} \times \text{heSoChucVu} \times \frac{\text{soNgayCong}}{22} + \text{phuCapChucVu}$$
   Chấm công chấp nhận số nguyên trong `[0, 31]`.
5. **`NVSale`:** Nhân viên kinh doanh (`luongCoBan`, `soNgayCong`, `doanhSo`, `tiLeHoaHong`). Công thức:
   $$\text{Lương} = \text{luongCoBan} \times \frac{\text{soNgayCong}}{22} + \text{doanhSo} \times \text{tiLeHoaHong}$$
   Chấm công chấp nhận số nguyên trong `[0, 31]`.
6. **`QuanLyNhanSu`:** Quản lý danh sách nhân viên qua `std::vector<NhanVien*>`, đảm bảo không trùng mã, gọi đa hình khi tính tổng quỹ lương, chấm công (`chamCong(maNV, giaTri)`), thống kê, lọc, sắp xếp (dùng 2 hàm `static` `soSanhLuongGiam` / `soSanhLuongTang`, không dùng lambda) và xuất CSV. Không dùng `dynamic_cast`, không chứa `cin`/`cout`.
7. **`main.cpp`:** Chỉ làm nhiệm vụ giao diện Console (hiển thị menu, đọc input an toàn, gọi phương thức của `QuanLyNhanSu` và in bảng kết quả).

---

## 3. Quản lý bộ nhớ & Cơ chế Đa hình (Phục vụ bảo vệ cá nhân)
- **Giải phóng bộ nhớ rõ ràng tại 3 vị trí trong `QuanLyNhanSu`:**
  1. `~QuanLyNhanSu()`: duyệt `dsNV` và gọi `delete dsNV[i];`, sau đó `dsNV.clear();`.
  2. `xoaNhanVien(maNV)`: gọi `delete *it;` **trước** `dsNV.erase(it);`.
  3. `themNhanVien(nv)`: nếu mã nhân viên bị trùng, gọi `delete nv;` **trước** khi trả về `false` để không rò rỉ con trỏ mà nơi gọi đã `new`.
- **Chống Shallow Copy / Double Free:** Khai báo `QuanLyNhanSu(const QuanLyNhanSu&) = delete;` và `QuanLyNhanSu& operator=(const QuanLyNhanSu&) = delete;`.
- **Virtual Destructor:** `virtual ~NhanVien() = default;` đảm bảo khi gọi `delete dsNV[i];`, destructor của đúng lớp con được gọi trước rồi mới đến lớp cha.
- **Đa hình thực chất:** Khi gọi `nv->tinhLuong()` hay `nv->capNhatChamCong(giaTri)`, C++ tra bảng hàm ảo (**vtable**) thông qua con trỏ **vptr** của đối tượng thực tế lúc chạy. Không dùng `if/switch` theo loại và không dùng `dynamic_cast`.
- **Tương thích C++11 & Dev-C++:** Không dùng `std::unique_ptr`, `std::make_unique`, `static constexpr` hay lambda; biên dịch sạch với `-std=c++11 -Wall -Wextra -Wpedantic`.
