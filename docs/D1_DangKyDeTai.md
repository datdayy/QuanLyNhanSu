# D1 – Phiếu đăng ký đề tài & Phân tích yêu cầu

- **Học phần:** Lập trình Hướng đối tượng (C++)
- **Giảng viên phụ trách:** Nguyễn Thị Ngọc
- **Đề tài (Lĩnh vực 6):** Quản lý Nhân sự & Tính lương (Console C++11)
- **Tên nhóm:** *(Điền tên nhóm)*

---

## 1. Mô tả ngắn bài toán
Xây dựng phần mềm quản lý nhân sự và tính lương hằng tháng trên giao diện Console. Hệ thống quản lý nhiều loại nhân viên khác nhau (Full-time, Part-time, Quản lý, Sale), đảm bảo kiểm tra hợp lệ dữ liệu đầu vào (không trùng mã nhân viên, không âm lương/giờ làm/ngày công/doanh số), hỗ trợ chấm công đa hình, tính quỹ lương đa hình, tìm kiếm, thống kê, sắp xếp và xuất bảng lương ra file CSV.

---

## 2. Đáp ứng 3 yêu cầu cốt lõi (YC1 – YC3)

| Yêu cầu | Cách hiện thực trong đồ án |
| :--- | :--- |
| **YC1 – Đóng gói & Hợp lệ** | Toàn bộ thuộc tính để `private`. Lớp cơ sở `NhanVien` chỉ giữ thuộc tính dùng chung (`maNV`, `hoTen`); các lớp con giữ riêng thuộc tính đặc thù (`luongCoBan`, `soNgayCong` chỉ nằm ở Full-time/Quản lý/Sale, không dư thừa ở Part-time). Constructor và các phương thức cập nhật (`capNhat...`, `capNhatChamCong`) kiểm tra chặt điều kiện: `maNV` không rỗng & không trùng; `hoTen` không rỗng; `luongCoBan > 0`; `soNgayCong` là số nguyên trong `[0, 31]`; `soGioLam` thuộc `[0, 744]`; `luongTheoGio > 0`; `heSoChucVu >= 1.0`; `tiLeHoaHong` thuộc `[0.0, 1.0]`. Khi nhập sai, hệ thống từ chối an toàn, không gán dữ liệu rác. |
| **YC2 – Quan hệ lớp & Tách nghiệp vụ** | Lớp `QuanLyNhanSu` chứa danh sách nhân viên qua `std::vector<NhanVien*>` (Composition, cấp phát bằng `new` và giải phóng rõ ràng bằng `delete` trong `~QuanLyNhanSu()`, `xoaNhanVien()`, và khi từ chối trùng mã ở `themNhanVien()`). Toàn bộ quy tắc kiểm tra trùng mã, chấm công, tính tổng quỹ lương, tìm kiếm, thống kê, sắp xếp, xuất CSV nằm trong lớp nghiệp vụ; `main.cpp` chỉ xử lý hiển thị menu và đọc/in Console. |
| **YC3 – Kế thừa & Đa hình thực chất** | Lớp cơ sở trừu tượng `NhanVien` có 5 hàm thuần ảo (`tinhLuong() const = 0`, `getLoai() const = 0`, `moTaChiTiet() const = 0`, `capNhatChamCong(double) = 0`, `getDonViChamCong() const = 0`) và `virtual ~NhanVien() = default`. Bốn lớp con `NVFullTime`, `NVPartTime`, `NVQuanLy`, `NVSale` kế thừa `public` và ghi đè bằng `override`. Mọi hàm tính quỹ lương, chấm công, thống kê, sắp xếp, xuất CSV gọi đa hình qua con trỏ lớp cha, **không dùng `if/switch` kiểm tra loại và không dùng `dynamic_cast`**. |

---

## 3. Các chức năng mở rộng tự chọn (3 chức năng)
1. **Tìm kiếm & Lọc danh sách:** Tìm theo mã nhân viên, tìm theo tên (không phân biệt hoa thường), lọc theo loại nhân viên, lọc theo khoảng lương.
2. **Thống kê & Sắp xếp bảng lương:** Thống kê số lượng & tổng lương theo từng loại nhân viên, tìm nhân viên lương cao nhất, sắp xếp danh sách theo lương giảm dần/tăng dần.
3. **Xuất bảng lương ra file CSV:** Xuất toàn bộ bảng lương tháng ra file `.csv` mở được bằng Excel/LibreOffice Calc.

---

## 4. Bảng phân công thành viên (Mẫu cho nhóm 4–5 sinh viên)

| STT | Thành viên | Class phụ trách sở hữu | Chức năng phụ trách |
| :---: | :--- | :--- | :--- |
| 1 | *(Thành viên 1)* | `NhanVien`, `QuanLyNhanSu` (core) | Khung hệ thống, quản lý danh sách `NhanVien*`, giải phóng bộ nhớ, kiểm tra trùng mã, chấm công đa hình |
| 2 | *(Thành viên 2)* | `NVFullTime` | Công thức tính lương Full-time + Chức năng Tìm kiếm & Lọc |
| 3 | *(Thành viên 3)* | `NVPartTime` | Công thức tính lương Part-time + Chức năng Xuất CSV |
| 4 | *(Thành viên 4)* | `NVQuanLy` | Công thức tính lương Quản lý + Chức năng Thống kê & Tìm lương cao nhất |
| 5 | *(Thành viên 5 – nếu có)* | `NVSale`, `main.cpp`, `test_runner.cpp` | Công thức tính lương Sale + Giao diện Console + Kiểm thử 10 test cases |
