# D4 – Tài liệu Kiểm thử (Test Cases) & Nhật ký sử dụng AI

## 1. Bảng kịch bản kiểm thử (12 Test Cases tự động – `tests/test_runner.cpp`)

| Mã TC | Nhóm kiểm thử | Đầu vào / Thao tác | Kết quả mong đợi | Kết quả thực tế |
| :---: | :--- | :--- | :--- | :---: |
| **TC01** | Hợp lệ & Đa hình (YC3) | Thêm đủ 4 loại NV (`FT01`, `PT01`, `QL01`, `SL01`) và gọi `tinhTongQuyLuong()` | Tổng quỹ lương = `60,050,000` VND (gọi đúng công thức từng lớp con qua `NhanVien*`) | **PASS** |
| **TC02** | Nhập sai – Trùng mã & Giải phóng bộ nhớ (YC1) | Thêm `FT01`, sau đó thêm `new NVPartTime("FT01", ...)` trùng mã | Lần 1 `true`, lần 2 `false`, tự `delete` con trỏ bị từ chối, còn `1` NV, 0 memory leak | **PASS** |
| **TC03** | Nhập sai – Lương âm & Mã/tên rỗng (YC1) | Tạo `NVFullTime` với `lcb = -5,000,000`; `NVPartTime` mã rỗng `""`; `NVQuanLy` tên rỗng `""` | Cả 3 đều ném ngoại lệ `std::invalid_argument` | **PASS** |
| **TC04** | Nhập sai – Giá trị ngoài miền (YC1) | Tạo `NVQuanLy` ngày `35`; `NVPartTime` giờ `-5` và `800`; `NVQuanLy` hệ số `0.8`; `NVSale` hoa hồng `1.5` | Cả 5 đều bị từ chối bằng `std::invalid_argument` | **PASS** |
| **TC05** | Trường hợp biên – 0 ngày/giờ & DS rỗng | `NVFullTime` 0 ngày công, `NVPartTime` 0 giờ, `QuanLyNhanSu` rỗng | FT lương = `1,500,000` (`phuCap + thuong`), PT lương = `0`, DS rỗng tổng = `0` & `timLuongCaoNhat() == nullptr` | **PASS** |
| **TC06** | Chấm công đa hình | Chấm công `FT01` (`32`, `21.5`, `-1` sai; `22` đúng) và `PT01` (`-1`, `745` sai; `50.5` đúng) | Từ chối toàn bộ giá trị sai; sau cập nhật `FT01` = `11,000,000`, `PT01` = `2,525,000` | **PASS** |
| **TC07** | Chức năng mở rộng 1 – Lọc | `locTheoLoai("sale")`, `locTheoKhoangLuong(10M, 20M)`, `min > max` | Ra đúng 2 NV Sale, 4 NV trong khoảng `[10M, 20M]`; tham số sai trả rỗng | **PASS** |
| **TC08** | Chức năng mở rộng 2 – Thống kê | `thongKeTheoLoai()`, `tinhTongQuyLuong()`, `timLuongCaoNhat()` trên 8 NV mẫu | Đủ 4 loại (mỗi loại 2 NV), tổng = `112,190,000`, top lương là `QL01` | **PASS** |
| **TC09** | Xóa nhân viên (có `delete`) | Xóa `PT01` (tồn tại) và `"KHONG_TON_TAI"` trên 8 NV mẫu | Xóa đúng trả `true` (còn 7 NV, 0 leak), xóa sai trả `false` | **PASS** |
| **TC10** | Chức năng mở rộng 3 – Xuất CSV | `xuatBangLuongCSV("test_bang_luong.csv")` và đường dẫn rỗng `""` | Ghi đúng 9 dòng (`MaNV,HoTen,LoaiNV,ChiTiet,ThucLinh` + 8 NV); đường dẫn rỗng trả `false` | **PASS** |
| **TC11** | Chuẩn hóa khoảng trắng (`trim`) | Tạo NV mã/tên toàn dấu cách `"   "`, thêm trùng `"  FT01  "`, tìm `"  FT01 "` | Từ chối chuỗi rỗng, tự cắt dấu cách, bắt trùng mã và giải phóng bộ nhớ | **PASS** |
| **TC12** | Chặn số thực phi hữu hạn (`NaN`/`Inf`) | Truyền `NaN` / `Infinity` vào constructor, `chamCong`, và `locTheoKhoangLuong` | Từ chối hoàn toàn mọi giá trị `NaN` và `Infinity` | **PASS** |

- **Kết quả kiểm chứng:** Biên dịch sạch với `-std=c++11 -Wall -Wextra -Wpedantic -Wshadow -Wfloat-equal -Wnon-virtual-dtor -Woverloaded-virtual -Wold-style-cast -Werror`, chạy `make sanitize` (ASan + UBSan): **12 PASS, 0 FAIL, 0 memory leak**.

---

## 2. Nhật ký sử dụng công cụ AI (Minh bạch theo Mục 9.2)

| Ngày | Công cụ AI | Phần việc đã dùng AI hỗ trợ | Cách sinh viên kiểm tra / chỉnh sửa & tự chủ kiến thức |
| :--- | :--- | :--- | :--- |
| 2026-12-19 | Antigravity (Gemini) | Thiết kế cấu trúc tách file `.h`/`.cpp`, refactor C++11 (`NhanVien*` + `delete`), viết `Makefile` và bộ test cơ bản | Đọc lại toàn bộ mã nguồn, kiểm tra 3 vị trí `delete` và cơ chế `virtual`/`override`. |
| 2026-12-20 | Antigravity (Gemini) | Rà soát lỗi biên (`trim`, đọc số theo dòng nghiêm ngặt, chặn `NaN`/`Inf`) | Bổ sung test và chạy lại ASan/UBSan đạt 0 warning, 0 leak. |
| 2026-12-25 | Antigravity (Gemini) | Gỡ bỏ phần quản lý theo tháng (`1–12`), giữ gọn đúng 3 chức năng mở rộng (lọc, thống kê, xuất CSV) và bảng phân công 3 thành viên | Cập nhật lại 12 test cases, tài liệu D1/D2/D4, chạy `make sanitize` và kiểm tra Console/CSV. |
