# D2 – Tài liệu Thiết kế & Sơ đồ lớp (Class Diagram)

## 1. Sơ đồ lớp (Class Diagram – khớp 100% với mã nguồn C++11)

```mermaid
classDiagram
    class NhanVien {
        <<abstract>>
        -thang : int
        -maNV : string
        -hoTen : string
        +SO_THANG$ : const int = 12
        +trim(s : const string&)$ string
        +lamSachChuoiCSV(s : const string&)$ string
        +laThangHopLe(t : int)$ bool
        +soNgayToiDaCuaThang(t : int)$ int
        +laSoNguyenHopLe(giaTri : double, minVal : int, maxVal : int, kqNguyen : int&)$ bool
        +NhanVien(t : int, ma : const string&, ten : const string&)
        +~NhanVien()*
        +getThang() int
        +getMaNV() const string&
        +getHoTen() const string&
        +capNhatHoTen(tenMoi : const string&) bool
        +tinhLuong()* double
        +getLoai()* string
        +moTaChiTiet()* string
        +capNhatChamCong(giaTri : double)* bool
        +capNhatMucLuong(mucMoi : double)* bool
        +getDonViChamCong()* string
        +xuatDongDuLieuCSV()* string
    }

    class NVFullTime {
        -luongCoBan : double
        -soNgayCong : int
        -phuCap : double
        -thuong : double
        +NGAY_CONG_CHUAN$ : const int = 22
        +NVFullTime(t : int, ma : const string&, ten : const string&, lcb : double, ngayCong : int, pc : double, mucThuong : double)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getPhuCap() double
        +getThuong() double
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri : double) bool
        +capNhatMucLuong(mucMoi : double) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class NVPartTime {
        -soGioLam : double
        -luongTheoGio : double
        +NVPartTime(t : int, ma : const string&, ten : const string&, gioLam : double, donGiaGio : double)
        +getSoGioLam() double
        +getLuongTheoGio() double
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri : double) bool
        +capNhatMucLuong(mucMoi : double) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class NVQuanLy {
        -luongCoBan : double
        -soNgayCong : int
        -heSoChucVu : double
        -phuCapChucVu : double
        +NGAY_CONG_CHUAN$ : const int = 22
        +NVQuanLy(t : int, ma : const string&, ten : const string&, lcb : double, ngayCong : int, heSo : double, pcChucVu : double)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getHeSoChucVu() double
        +getPhuCapChucVu() double
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri : double) bool
        +capNhatMucLuong(mucMoi : double) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class NVSale {
        -luongCoBan : double
        -soNgayCong : int
        -doanhSo : double
        -tiLeHoaHong : double
        +NGAY_CONG_CHUAN$ : const int = 22
        +NVSale(t : int, ma : const string&, ten : const string&, lcb : double, ngayCong : int, ds : double, tiLe : double)
        +getLuongCoBan() double
        +getSoNgayCong() int
        +getDoanhSo() double
        +getTiLeHoaHong() double
        +tinhLuong() double
        +getLoai() string
        +moTaChiTiet() string
        +capNhatChamCong(giaTri : double) bool
        +capNhatMucLuong(mucMoi : double) bool
        +getDonViChamCong() string
        +xuatDongDuLieuCSV() string
    }

    class ThongKeLoai {
        <<struct>>
        +soLuong : int
        +tongLuong : double
        +ThongKeLoai()
    }

    class QuanLyNhanSu {
        -dsNV : vector~NhanVien*~
        -duongDanCSV : string
        -dangTaiCSV : bool
        -toLowerASCII(s : const string&)$ string
        -chuyenSangSoThuc(s : const string&, kq : double&)$ bool
        -xoaTatCaNhanVien() void
        +QuanLyNhanSu()
        +~QuanLyNhanSu()
        +QuanLyNhanSu(other : const QuanLyNhanSu&) deleted
        +operator_assign(other : const QuanLyNhanSu&) deleted
        +datDuongDanCSV(duongDan : const string&) void
        +getDuongDanCSV() const string&
        +taiDuLieuCSV(duongDan : const string&, soDongLoi : int&) bool
        +luuDuLieuCSV() bool
        +tonTaiMaTrongThang(thang : int, maNV : const string&) bool
        +themNhanVien(nv : NhanVien*) bool
        +xoaNhanVien(thang : int, maNV : const string&) bool
        +chamCong(thang : int, maNV : const string&, giaTri : double) bool
        +dieuChinhMucLuong(thang : int, maNV : const string&, mucMoi : double) bool
        +tongSoBanGhi() size_t
        +soLuongNhanVienThang(thang : int) size_t
        +layDanhSachTheoThang(thang : int) vector~const NhanVien*~
        +timTheoMaTrongThang(thang : int, maNV : const string&) const NhanVien*
        +timTheoMaMutable(thang : int, maNV : const string&) NhanVien*
        +locTheoLoai(thang : int, loai : const string&) vector~const NhanVien*~
        +locTheoKhoangLuong(thang : int, minLuong : double, maxLuong : double) vector~const NhanVien*~
        +tinhTongQuyLuong(thang : int) double
        +timLuongCaoNhat(thang : int) const NhanVien*
        +thongKeTheoLoai(thang : int) map~string, ThongKeLoai~
        +xuatBangLuongCSV(thang : int, duongDan : const string&) bool
    }

    NhanVien <|-- NVFullTime : kế thừa (is-a)
    NhanVien <|-- NVPartTime : kế thừa (is-a)
    NhanVien <|-- NVQuanLy : kế thừa (is-a)
    NhanVien <|-- NVSale : kế thừa (is-a)
    QuanLyNhanSu "1" *-- "0..*" NhanVien : sở hữu & quản lý (Composition)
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
