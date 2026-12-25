# D1 – Phiếu đăng ký đề tài & Phân tích yêu cầu

- **Học phần:** Lập trình Hướng đối tượng (C++)
- **Giảng viên phụ trách:** Nguyễn Thị Ngọc
- **Đề tài (Lĩnh vực 6):** Quản lý Nhân sự & Tính lương (Console C++11)
- **Quy mô nhóm:** 3 sinh viên *(1 Leader + 2 thành viên)*

---

## 1. Mô tả ngắn bài toán
Xây dựng phần mềm quản lý nhân sự, chấm công và tính lương trên giao diện Console. Hệ thống quản lý 4 loại nhân viên (Full-time, Part-time, Quản lý, Sale), đảm bảo kiểm tra hợp lệ dữ liệu đầu vào (không trùng mã nhân viên, không âm lương/giờ làm/ngày công/doanh số), hỗ trợ lọc danh sách, thống kê báo cáo quỹ lương và xuất bảng lương ra file `.csv`.

---

## 2. Đáp ứng 3 yêu cầu cốt lõi (YC1 – YC3)

| Yêu cầu | Cách hiện thực trong đồ án |
| :--- | :--- |
| **YC1 – Đóng gói & Hợp lệ** | Toàn bộ thuộc tính để `private`. `NhanVien` chỉ giữ `maNV`, `hoTen`; các lớp con giữ riêng thuộc tính chấm công (`soNgayCong` hoặc `soGioLam`) và thuộc tính đặc thù. Kiểm tra chặt: `trim` khoảng trắng, mã không rỗng & không trùng, số ngày công là số nguyên trong `[0, 31]`, số giờ làm trong `[0, 744]`, lương/phụ cấp/thưởng/doanh số hữu hạn & không âm, `heSoChucVu >= 1.0`, `tiLeHoaHong` thuộc `[0.0, 1.0]`. |
| **YC2 – Quan hệ lớp & Tách nghiệp vụ** | Lớp `QuanLyNhanSu` chứa danh sách nhân viên qua `std::vector<NhanVien*>` (Composition, cấp phát bằng `new` và giải phóng rõ ràng bằng `delete` trong `~QuanLyNhanSu()`, `xoaNhanVien()`, và khi từ chối trùng mã ở `themNhanVien()`). Toàn bộ nghiệp vụ nằm trong class; `main.cpp` chỉ xử lý hiển thị menu và đọc/in Console. |
| **YC3 – Kế thừa & Đa hình thực chất** | Lớp cơ sở trừu tượng `NhanVien` có 5 hàm thuần ảo (`tinhLuong() const = 0`, `getLoai() const = 0`, `moTaChiTiet() const = 0`, `capNhatChamCong(double giaTri) = 0`, `getDonViChamCong() const = 0`) và `virtual ~NhanVien() = default`. Bốn lớp con `NVFullTime`, `NVPartTime`, `NVQuanLy`, `NVSale` kế thừa `public` và ghi đè bằng `override`. Không dùng `if/switch` kiểm tra loại và không dùng `dynamic_cast`. |

---

## 3. Đúng 3 chức năng mở rộng đã chốt
1. **Lọc danh sách:** Lọc theo **loại nhân viên** (`Full-time`, `Part-time`, `Quan ly`, `Sale`) và theo **khoảng lương**.
2. **Thống kê & Báo cáo tổng hợp:** Quỹ lương của từng loại (`Full-time`, `Part-time`, `Quan ly`, `Sale`), **tổng quỹ lương toàn công ty**, và **thông tin nhân viên có lương cao nhất**.
3. **Xuất bảng lương ra file `.csv`:** Xuất toàn bộ bảng lương ra file `bang_luong.csv` (hoặc tên tùy chọn).

---

## 4. Bảng phân công 3 thành viên

| STT | Thành viên | Class & File sở hữu (`D3`) | Chức năng mở rộng phụ trách |
| :---: | :--- | :--- | :--- |
| 1 | **TV1 – Leader** | `NhanVien` (`NhanVien.h/.cpp`), lõi `QuanLyNhanSu` (`them`, `xoa`, `~QuanLyNhanSu`, `chamCong`, `khoiTaoDuLieuMau`), khung `main.cpp` & `Makefile` | **CN3:** Xuất bảng lương ra file `.csv` (`xuatBangLuongCSV`, `escapeCSV`) |
| 2 | **TV2** | `NVFullTime` (`NVFullTime.h/.cpp`), `NVQuanLy` (`NVQuanLy.h/.cpp`) | **CN1:** Lọc danh sách theo loại NV & khoảng lương (`locTheoLoai`, `locTheoKhoangLuong`, `menuLocDanhSach`) |
| 3 | **TV3** | `NVPartTime` (`NVPartTime.h/.cpp`), `NVSale` (`NVSale.h/.cpp`), `struct ThongKeLoai` | **CN2:** Thống kê & báo cáo quỹ lương theo 4 loại, tổng toàn công ty & NV lương cao nhất (`tinhTongQuyLuong`, `thongKeTheoLoai`, `timLuongCaoNhat`, `menuThongKe`) |
