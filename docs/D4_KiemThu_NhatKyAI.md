# D4 – Tài liệu Kiểm thử (Test Cases) & Nhật ký sử dụng AI

## 1. Bảng kịch bản kiểm thử (12 Test Cases tự động – `tests/test_runner.cpp`)

| Mã TC | Nhóm kiểm thử | Đầu vào / Thao tác | Kết quả mong đợi | Kết quả thực tế |
| :---: | :--- | :--- | :--- | :---: |
| **TC01** | Hợp lệ & Đa hình (YC3) | Thêm đủ 4 loại NV (`FT01`, `PT01`, `QL01`, `SL01`) bằng `new` vào `QuanLyNhanSu` và gọi `tinhTongQuyLuong()` | Tổng quỹ lương = `60,050,000` VND (gọi đúng công thức từng lớp con qua `NhanVien*`) | **PASS** |
| **TC02** | Nhập sai – Trùng mã & Giải phóng bộ nhớ (YC1) | Thêm `FT01` lần 1, sau đó thêm `new NVPartTime("FT01", ...)` trùng mã | Lần 1 `true`, lần 2 trả về `false`, `themNhanVien` tự `delete` con trỏ bị từ chối, số lượng vẫn là `1`, 0 memory leak | **PASS** |
| **TC03** | Nhập sai – Lương âm (YC1) | Khởi tạo `NVFullTime` với `luongCoBan = -5,000,000` | Constructor ném ngoại lệ `std::invalid_argument`, không tạo đối tượng lỗi | **PASS** |
| **TC04** | Nhập sai – Giới hạn (YC1) | Tạo `NVQuanLy` với `soNgayCong = 35`; `NVPartTime` với `soGioLam = -5`; `NVSale` với `tiLeHoaHong = 1.5` | Cả 3 đều bị từ chối bằng `std::invalid_argument` | **PASS** |
| **TC05** | Trường hợp biên | `NVFullTime` có `soNgayCong = 0` (`phuCap = 1,000,000`); `NVPartTime` có `soGioLam = 0` | Lương Full-time = `1,000,000`; Lương Part-time = `0` | **PASS** |
| **TC06** | Nghiệp vụ chấm công đa hình | Gọi `chamCong("FT01", 40)` (vượt giới hạn), `chamCong("FT01", 21.5)` (ngày công lẻ), `chamCong("FT01", 22)` (hợp lệ); `chamCong("PT01", -1.0)` (âm), `chamCong("PT01", 50.5)` (giờ lẻ hợp lệ) | Các ca sai trả về `false`; các ca đúng trả về `true` và cập nhật đúng lương (`FT01 = 11,000,000`, `PT01 = 2,525,000`) | **PASS** |
| **TC07** | Tìm kiếm & Lọc | Tìm tên `"nguyen"` (chữ thường), lọc loại `"sale"`, lọc khoảng lương `[10M, 20M]` trên 8 NV mẫu | Tìm tên ra 1 NV, lọc Sale ra 2 NV, lọc khoảng lương ra đúng danh sách | **PASS** |
| **TC08** | Thống kê & Top lương | Gọi `thongKeTheoLoai()` và `timLuongCaoNhat()` trên 8 NV mẫu | Đủ 4 loại (mỗi loại 2 NV), NV lương cao nhất là `QL01` | **PASS** |
| **TC09** | Sắp xếp & Xóa (có `delete`) | Sắp xếp lương giảm dần (hàm `static` so sánh), xóa `PT01` (tồn tại, gọi `delete *it`) và `"KHONG_TON_TAI"` | Danh sách giảm dần theo `tinhLuong()`; xóa đúng trả `true`, xóa sai trả `false`, còn 7 NV, 0 memory leak | **PASS** |
| **TC10** | Xuất file CSV | Gọi `xuatBangLuongCSV("test_bang_luong.csv")` trên 8 NV mẫu | Ghi file thành công, có đúng 9 dòng (1 dòng tiêu đề + 8 dòng NV), escape chuỗi chuẩn CSV | **PASS** |
| **TC11** | Chuẩn hóa khoảng trắng (`trim`) | Tạo NV mã/tên toàn dấu cách `"   "`, thêm trùng mã có dấu cách `"  FT01  "`, tìm mã `"  FT01 "` | Từ chối chuỗi toàn dấu cách, tự cắt khoảng trắng dư, bắt trúng mã trùng và giải phóng bộ nhớ | **PASS** |
| **TC12** | Chặn số thực phi hữu hạn (`NaN`/`Inf`) | Truyền `quiet_NaN()` và `infinity()` vào constructor và `chamCong()` | Từ chối hoàn toàn mọi giá trị `NaN` và `Infinity` | **PASS** |

- **Kiểm tra an toàn bộ nhớ & chuẩn C++11 nghiêm ngặt:** Biên dịch và chạy toàn bộ 12 test cases với cờ `-std=c++11 -Wall -Wextra -Wpedantic -Wshadow -Wfloat-equal -fsanitize=address,undefined` $\rightarrow$ **0 warning, 0 lỗi bộ nhớ, 0 memory leak**.

---

## 2. Nhật ký sử dụng công cụ AI (Minh bạch theo Mục 9.2)

| Ngày | Công cụ AI | Phần việc đã dùng AI hỗ trợ | Cách sinh viên kiểm tra / chỉnh sửa & tự chủ kiến thức |
| :--- | :--- | :--- | :--- |
| 2026-12-19 | Antigravity (Gemini) | Gợi ý cấu trúc tách file `.h`/`.cpp`, khung thiết kế 4 lớp con kế thừa `NhanVien`, refactor sang chuẩn C++11 (`NhanVien*` + `delete`, chấm công đa hình), viết `Makefile` và bộ test kiểm tra biên/đa hình | Đọc lại toàn bộ mã nguồn từng lớp, đối chiếu với Rubric và Sơ đồ lớp D2, kiểm tra kỹ 3 chỗ giải phóng bộ nhớ (`~QuanLyNhanSu()`, `xoaNhanVien()`, `themNhanVien()`), cơ chế `virtual`/`override` và `virtual ~NhanVien()`. |
| 2026-12-20 | Antigravity (Gemini) | Rà soát lỗi biên nhập liệu (cắt khoảng trắng `trim`, chặn `22.5`/`22abc` khi nhập số nguyên, chặn `NaN`/`Inf`) | Bổ sung `TC11`–`TC12`, chạy lại `make sanitize` và test nhập sai trực tiếp trên Console để đảm bảo chương trình không nhận dữ liệu lỗi. |
