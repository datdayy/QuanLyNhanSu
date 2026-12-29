# D2 – Tài liệu Thiết kế & Sơ đồ lớp (Class Diagram)

## 1. Sơ đồ lớp (Class Diagram – khớp 100% với mã nguồn C++11)

```mermaid
classDiagram
    class NhanVien {
        <<abstract>>
        -int thang
        -string maNV
        -string hoTen
        +SO_THANG$ : int = 12
        +trim(s)$ string
        +lamSachChuoiCSV(s)$ string
        +laThangHopLe(t)$ bool
        +soNgayToiDaCuaThang(t)$ int
        +laSoNguyenHopLe(giaTri, minVal, maxVal, kqNguyen)$ bool
        +NhanVien(t, ma, ten)
        +virtual ~NhanVien()
        +getThang() int
        +getMaNV() const string&
        +getHoTen() const string&
        +capNhatHoTen(tenMoi) bool
        +tinhLuong()* double
        +getLoai()* string
        +moTaChiTiet()* string
        +capNhatChamCong(giaTri)* bool
        +capNhatMucLuong(mucMoi)* bool
        +getDonViChamCong()* string
        +xuatDongDuLieuCSV()* string
    }

    class NVFullTime {
        -double luongCoBan
        -int soNgayCong
        -double phuCap
        -double thuong
        +NGAY_CONG_CHUAN$ : int = 22
        +NVFullTime(t, ma, ten, lcb, ngayCong, pc, mucThuong)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getPhuCap() double
        +getThuong() double
        +capNhatPhuCap(phuCapMoi) bool
        +capNhatThuong(thuongMoi) bool
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +capNhatMucLuong(mucMoi) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class NVPartTime {
        -double soGioLam
        -double luongTheoGio
        +NVPartTime(t, ma, ten, gioLam, donGiaGio)
        +getSoGioLam() double
        +getLuongTheoGio() double
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +capNhatMucLuong(mucMoi) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class NVQuanLy {
        -double luongCoBan
        -int soNgayCong
        -double heSoChucVu
        -double phuCapChucVu
        +NGAY_CONG_CHUAN$ : int = 22
        +NVQuanLy(t, ma, ten, lcb, ngayCong, heSo, pcChucVu)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getHeSoChucVu() double
        +getPhuCapChucVu() double
        +capNhatHeSoChucVu(heSoMoi) bool
        +capNhatPhuCapChucVu(phuCapMoi) bool
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +capNhatMucLuong(mucMoi) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class NVSale {
        -double luongCoBan
        -int soNgayCong
        -double doanhSo
        -double tiLeHoaHong
        +NGAY_CONG_CHUAN$ : int = 22
        +NVSale(t, ma, ten, lcb, ngayCong, ds, tiLe)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getDoanhSo() double
        +getTiLeHoaHong() double
        +capNhatDoanhSo(doanhSoMoi) bool
        +capNhatTiLeHoaHong(tiLeMoi) bool
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri) bool
        +capNhatMucLuong(mucMoi) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class ThongKeLoai {
        +int soLuong
        +double tongLuong
        +ThongKeLoai()
    }

    class QuanLyNhanSu {
        -vector~NhanVien*~ dsNV
        -string duongDanCSV
        -bool dangTaiCSV
        -toLowerASCII(s)$ string
        -chuyenSangSoThuc(s, kq)$ bool
        -xoaTatCaNhanVien() void
        +QuanLyNhanSu()
        +~QuanLyNhanSu()
        +datDuongDanCSV(duongDan) void
        +getDuongDanCSV() const string&
        +taiDuLieuCSV(duongDan, soDongLoi) bool
        +luuDuLieuCSV() bool
        +tonTaiMaTrongThang(thang, maNV) bool
        +themNhanVien(nv) bool
        +xoaNhanVien(thang, maNV) bool
        +chamCong(thang, maNV, giaTri) bool
        +dieuChinhMucLuong(thang, maNV, mucMoi) bool
        +tongSoBanGhi() size_t
        +soLuongNhanVienThang(thang) size_t
        +layDanhSachTheoThang(thang) vector~const NhanVien*~
        +timTheoMaTrongThang(thang, maNV) const NhanVien*
        +timTheoMaMutable(thang, maNV) NhanVien*
        +locTheoLoai(thang, loai) vector~const NhanVien*~
        +locTheoKhoangLuong(thang, minLuong, maxLuong) vector~const NhanVien*~
        +tinhTongQuyLuong(thang) double
        +timLuongCaoNhat(thang) const NhanVien*
        +thongKeTheoLoai(thang) map~string, ThongKeLoai~
        +xuatBangLuongCSV(thang, duongDan) bool
    }

    NhanVien <|-- NVFullTime : kế thừa (is-a)
    NhanVien <|-- NVPartTime : kế thừa (is-a)
    NhanVien <|-- NVQuanLy : kế thừa (is-a)
    NhanVien <|-- NVSale : kế thừa (is-a)
    QuanLyNhanSu *-- "0..*" NhanVien : sở hữu & quản lý (Composition)
    QuanLyNhanSu ..> ThongKeLoai : trả về thống kê
```

---

## 2. Trách nhiệm từng Class, Cây kế thừa & Các hàm thuần ảo đa hình

### 2.1 Bảng phân chia trách nhiệm các lớp (Đáp ứng Mục 7.1 & Mục 8 – D2)

| Tên lớp / Module | Vai trò trong kiến trúc | Trách nhiệm chính |
| :--- | :--- | :--- |
| **`NhanVien`** *(Lớp cha trừu tượng)* | Abstract Base Class | Đóng gói `thang` (`1–12`), `maNV`, `hoTen` (`private`); kiểm tra tháng/ngày tối đa của tháng & chuẩn hóa chuỗi CSV; khai báo `virtual ~NhanVien()` và **7 hàm thuần ảo (`= 0`)**. |
| **`NVFullTime`** *(Lớp con)* | Concrete Subclass (`is-a NhanVien`) | Nhân viên chính thức: quản lý `luongCoBan`, `soNgayCong`, `phuCap`, `thuong`; tính lương theo công chuẩn `22` ngày (`soNgayCong == 0` thì lương `= 0`). |
| **`NVPartTime`** *(Lớp con)* | Concrete Subclass (`is-a NhanVien`) | Nhân viên bán thời gian: quản lý `soGioLam`, `luongTheoGio`; tính lương `= soGioLam * luongTheoGio`. |
| **`NVQuanLy`** *(Lớp con)* | Concrete Subclass (`is-a NhanVien`) | Cấp quản lý: quản lý `luongCoBan`, `soNgayCong`, `heSoChucVu` (`>= 1.0`), `phuCapChucVu`; tính lương có nhân hệ số chức vụ. |
| **`NVSale`** *(Lớp con)* | Concrete Subclass (`is-a NhanVien`) | Nhân viên kinh doanh: quản lý `luongCoBan`, `soNgayCong`, `doanhSo`, `tiLeHoaHong` (`[0.0, 1.0]`); tính lương cứng theo ngày công cộng hoa hồng doanh số. |
| **`QuanLyNhanSu`** *(Lớp quản lý)* | Manager (Composition) | Sở hữu `std::vector<NhanVien*> dsNV` (cấp phát `new`, thu hồi `delete`); kiểm tra trùng mã trong cùng tháng; đọc/ghi đè CSV gốc; lọc, thống kê và xuất bảng lương CSV theo tháng. Không chứa `cin`/`cout`. |
| **`main.cpp`** *(Giao diện)* | Console UI | Nạp CSV khi khởi động, yêu cầu người dùng chọn `thangDangXuLy` (`1–12`) ngay từ đầu, hiển thị menu `0–8` và in kết quả ra màn hình. |

### 2.2 Danh sách 7 hàm thuần ảo (`pure virtual`) phục vụ Đa hình thực chất (YC3)

1. `virtual double tinhLuong() const = 0;` — Tính thực lĩnh theo công thức riêng của từng loại nhân viên.
2. `virtual std::string getLoai() const = 0;` — Trả về nhãn loại (`"Full-time"`, `"Part-time"`, `"Quan ly"`, `"Sale"`).
3. `virtual std::string moTaChiTiet() const = 0;` — Chuỗi diễn giải các thông số cấu thành lương để in bảng Console & xuất báo cáo CSV.
4. `virtual bool capNhatChamCong(double giaTri) = 0;` — Đa hình chấm công (kiểm tra ngày nguyên cho Full-time/Quản lý/Sale; kiểm tra số giờ thực cho Part-time).
5. `virtual bool capNhatMucLuong(double mucMoi) = 0;` — Đa hình điều chỉnh lương cơ bản hoặc đơn giá giờ làm trong tháng.
6. `virtual std::string getDonViChamCong() const = 0;` — Hiển thị đúng đơn vị và giới hạn hợp lệ của tháng đang chọn khi nhắc nhập liệu.
7. `virtual std::string xuatDongDuLieuCSV() const = 0;` — Xuất dòng dữ liệu 8 cột đúng định dạng của từng lớp con khi ghi đè file CSV gốc.

---

## 3. Cấu trúc File CSV dữ liệu gốc (`data/nhansu_2026.csv`)

Gồm **8 cột** ngăn cách bởi dấu phẩy `,` (mỗi dòng là bản ghi lương của 1 nhân viên trong 1 tháng, cho phép mức lương, thưởng, doanh số và biến động nhân sự thay đổi sát thực tế qua 12 tháng năm 2026):
```text
Thang,LoaiNV,MaNV,HoTen,ThamSo1,ThamSo2,ThamSo3,ChamCong
```
- **`Full-time`:** `ThamSo1 = luongCoBan`, `ThamSo2 = phuCap`, `ThamSo3 = thuong`, `ChamCong = soNgayCong`.
- **`Part-time`:** `ThamSo1 = luongTheoGio`, `ThamSo2 = 0`, `ThamSo3 = 0`, `ChamCong = soGioLam`.
- **`Quan ly`:** `ThamSo1 = luongCoBan`, `ThamSo2 = heSoChucVu`, `ThamSo3 = phuCapChucVu`, `ChamCong = soNgayCong`.
- **`Sale`:** `ThamSo1 = luongCoBan`, `ThamSo2 = doanhSo`, `ThamSo3 = tiLeHoaHong`, `ChamCong = soNgayCong`.

---

## 4. Quản lý bộ nhớ, Đa hình & Cơ chế Ghi đè CSV
- **Giải phóng bộ nhớ tường minh tại mọi điểm kết thúc vòng đời con trỏ trong `QuanLyNhanSu`:**
  1. `~QuanLyNhanSu()` (gọi `xoaTatCaNhanVien()`): duyệt `dsNV` và `delete dsNV[i];`.
  2. `xoaNhanVien(thang, maNV)`: gọi `delete dsNV[i];` trước `dsNV.erase(...)`.
  3. `themNhanVien(nv)`: kiểm tra khóa duy nhất `(thang, maNV)` qua `tonTaiMaTrongThang`; nếu trùng mã trong cùng tháng thì `delete nv;` ngay trước khi trả về `false` (cả khi thêm tay lẫn khi đọc dòng CSV trùng mã).
- **Đa hình thực chất (7 hàm thuần ảo):** Toàn bộ tính lương (`tinhLuong`), mô tả (`moTaChiTiet`), chấm công (`capNhatChamCong`), điều chỉnh mức lương/đơn giá giờ (`capNhatMucLuong`), lấy đơn vị chấm công (`getDonViChamCong`) và xuất dòng dữ liệu gốc (`xuatDongDuLieuCSV`) đều gọi đa hình qua `NhanVien*`, **không dùng `if/switch` kiểm tra loại hay `dynamic_cast`**.
- **Luôn ghi đè (Overwrite) không tạo bản mới:** Mọi thao tác `themNhanVien`, `xoaNhanVien`, `chamCong`, `dieuChinhMucLuong` tự gọi `luuDuLieuCSV()` mở `std::ofstream` ghi đè thẳng vào `data/nhansu_2026.csv`; chức năng xuất báo cáo tháng cũng ghi đè thẳng vào `data/bang_luong_xuat.csv`.
