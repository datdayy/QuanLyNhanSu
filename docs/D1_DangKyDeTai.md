# D1 – Phiếu đăng ký đề tài & Phân tích yêu cầu

- **Học phần:** Lập trình Hướng đối tượng (C++)
- **Giảng viên phụ trách:** Nguyễn Thị Ngọc
- **Đề tài (Lĩnh vực 6):** Quản lý Nhân sự & Tính lương hằng tháng (Console C++11)
- **Quy mô nhóm:** 3 sinh viên *(1 Leader + 2 thành viên)*

---

## 1. Mô tả ngắn bài toán
Xây dựng phần mềm quản lý nhân sự, chấm công và xuất bảng lương **theo từng tháng (tháng 1 đến tháng 12, không cần năm)** trên giao diện Console. Hệ thống quản lý 4 loại nhân viên (Full-time, Part-time, Quản lý, Sale), đảm bảo kiểm tra hợp lệ dữ liệu đầu vào (không trùng mã nhân viên, không âm lương/giờ làm/ngày công/doanh số, giới hạn số ngày công theo đúng từng tháng `1–12`), hỗ trợ lọc danh sách, thống kê báo cáo quỹ lương theo tháng và xuất bảng lương tháng ra file `.csv`.

---

## 2. Đáp ứng 3 yêu cầu cốt lõi (YC1 – YC3)

| Yêu cầu | Cách hiện thực trong đồ án |
| :--- | :--- |
| **YC1 – Đóng gói & Hợp lệ** | Toàn bộ thuộc tính để `private`. `NhanVien` chỉ giữ `maNV`, `hoTen`; các lớp con giữ riêng mảng chấm công 12 tháng (`soNgayCong[12]` hoặc `soGioLam[12]`) và thuộc tính đặc thù. Kiểm tra chặt: `trim` khoảng trắng, mã không rỗng & không trùng, `thang` thuộc `[1, 12]`, số ngày công là số nguyên trong `[0, soNgayToiDaCuaThang(thang)]` (T2 tối đa 29, T4/6/9/11 tối đa 30, còn lại 31), số giờ làm trong `[0, soNgayToiDa * 24]`, lương/phụ cấp/thưởng/doanh số hữu hạn & không âm, `heSoChucVu >= 1.0`, `tiLeHoaHong` thuộc `[0.0, 1.0]`. |
| **YC2 – Quan hệ lớp & Tách nghiệp vụ** | Lớp `QuanLyNhanSu` chứa danh sách nhân viên qua `std::vector<NhanVien*>` (Composition, cấp phát bằng `new` và giải phóng rõ ràng bằng `delete` trong `~QuanLyNhanSu()`, `xoaNhanVien()`, và khi từ chối trùng mã ở `themNhanVien()`). Toàn bộ nghiệp vụ nằm trong class; `main.cpp` chỉ xử lý hiển thị menu và đọc/in Console. |
| **YC3 – Kế thừa & Đa hình thực chất** | Lớp cơ sở trừu tượng `NhanVien` có 5 hàm thuần ảo theo tháng (`tinhLuong(int thang) const = 0`, `getLoai() const = 0`, `moTaChiTiet(int thang) const = 0`, `capNhatChamCong(int thang, double giaTri) = 0`, `getDonViChamCong(int thang) const = 0`) và `virtual ~NhanVien() = default`. Bốn lớp con `NVFullTime`, `NVPartTime`, `NVQuanLy`, `NVSale` kế thừa `public` và ghi đè bằng `override`. Không dùng `if/switch` kiểm tra loại và không dùng `dynamic_cast`. |

---

## 3. Đúng 3 chức năng mở rộng đã chốt
1. **Lọc danh sách:** Lọc theo **loại nhân viên** (`Full-time`, `Part-time`, `Quan ly`, `Sale`) và theo **khoảng lương trong tháng** (`1–12`).
2. **Thống kê & Báo cáo tổng hợp theo tháng (`1–12`):** Quỹ lương của từng loại (`Full-time`, `Part-time`, `Quan ly`, `Sale`), **tổng quỹ lương toàn công ty**, và **thông tin nhân viên có lương cao nhất** trong tháng.
3. **Xuất bảng lương theo tháng ra file `.csv`:** Người dùng chọn tháng (`1–12`) để xuất file `bang_luong_thang_<thang>.csv` (hoặc tên tùy chọn).

---

## 4. Bảng phân công 3 thành viên

| STT | Thành viên | Class & File sở hữu (`D3`) | Chức năng mở rộng phụ trách |
| :---: | :--- | :--- | :--- |
| 1 | **TV1 – Leader** | `NhanVien` (`NhanVien.h/.cpp`), lõi `QuanLyNhanSu` (`them`, `xoa`, `~QuanLyNhanSu`, `chamCong`, `khoiTaoDuLieuMau`), khung `main.cpp` & `Makefile` | **CN3:** Xuất bảng lương theo tháng ra file `.csv` (`xuatBangLuongCSV`, `escapeCSV`) |
| 2 | **TV2** | `NVFullTime` (`NVFullTime.h/.cpp`), `NVQuanLy` (`NVQuanLy.h/.cpp`) | **CN1:** Lọc danh sách theo loại NV & khoảng lương theo tháng (`locTheoLoai`, `locTheoKhoangLuong`, `menuLocDanhSach`) |
| 3 | **TV3** | `NVPartTime` (`NVPartTime.h/.cpp`), `NVSale` (`NVSale.h/.cpp`), `struct ThongKeLoai` | **CN2:** Thống kê & báo cáo quỹ lương theo 4 loại, tổng toàn công ty & NV lương cao nhất theo tháng (`tinhTongQuyLuong`, `thongKeTheoLoai`, `timLuongCaoNhat`, `menuThongKe`) |
