# D4 – Tài liệu Kiểm thử (Test Cases) & Nhật ký sử dụng AI

## 1. Bảng kịch bản kiểm thử (12 Test Cases tự động – `tests/test_runner.cpp`)

| Mã TC | Nhóm kiểm thử | Đầu vào / Thao tác | Kết quả mong đợi | Kết quả thực tế |
| :---: | :--- | :--- | :--- | :---: |
| **TC01** | Hợp lệ & Đa hình (YC3) | Thêm đủ 4 loại NV (`FT01`, `PT01`, `QL01`, `SL01`) ở tháng 1 và gọi `tinhTongQuyLuong(1)` | Tổng quỹ lương tháng 1 = `60,050,000` VND (gọi đúng công thức từng lớp con qua `NhanVien*`) | **PASS** |
| **TC02** | Nhập sai – Trùng mã & Giải phóng bộ nhớ (YC1) | Thêm `FT01`, sau đó thêm `new NVPartTime("FT01", ...)` trùng mã | Lần 1 `true`, lần 2 `false`, tự `delete` con trỏ bị từ chối, còn `1` NV, 0 memory leak | **PASS** |
| **TC03** | Nhập sai – Lương âm & Tháng sai (YC1) | Tạo `NVFullTime` với `lcb = -5,000,000`; `NVPartTime` tháng `0`; `NVQuanLy` tháng `13` | Cả 3 đều ném ngoại lệ `std::invalid_argument` | **PASS** |
| **TC04** | Nhập sai – Giới hạn theo tháng (YC1) | Tạo `NVQuanLy` ngày `30` tháng 2; `NVFullTime` ngày `31` tháng 4; `NVPartTime` giờ `-5`; `NVSale` hoa hồng `1.5` | Cả 4 đều bị từ chối bằng `std::invalid_argument` | **PASS** |
| **TC05** | Trường hợp biên – Tháng chưa chấm công | Gọi `tinhTongQuyLuong(6)` và `timLuongCaoNhat(6)` khi cả 4 NV chưa có công tháng 6 | Tổng quỹ lương tháng 6 = `0`, `timLuongCaoNhat(6) == nullptr` | **PASS** |
| **TC06** | Chấm công đa hình theo tháng | Chấm công `FT01` (T2=30 sai, T1=21.5 sai, T13=20 sai, T1=22 đúng, T2=11 đúng) và `PT01` (T2=-1 sai, T2=50.5 đúng) | Dữ liệu T1 và T2 lưu độc lập: `FT01` T1=`11M`, T2=`5.5M`; `PT01` T1=`500k`, T2=`2.525M` | **PASS** |
| **TC07** | Chức năng mở rộng 1 – Lọc | `locTheoLoai("sale")`, `locTheoKhoangLuong(1, 10M, 20M)`, `min > max`, tháng `13` | Ra đúng 2 NV Sale, 4 NV trong khoảng `[10M, 20M]` tháng 1; tham số sai trả rỗng | **PASS** |
| **TC08** | Chức năng mở rộng 2 – Thống kê tháng | `thongKeTheoLoai(1)`, `thongKeTheoLoai(0)`, so sánh quỹ lương & top lương T1 vs T2 | Đủ 4 loại (mỗi loại 2 NV), T0 trả rỗng, T1 ≠ T2, top T1 là `QL01`, top T2 là `QL02` | **PASS** |
| **TC09** | Xóa nhân viên (có `delete`) | Xóa `PT01` (tồn tại) và `"KHONG_TON_TAI"` trên 8 NV mẫu | Xóa đúng trả `true` (còn 7 NV, 0 leak), xóa sai trả `false` | **PASS** |
| **TC10** | Chức năng mở rộng 3 – Xuất CSV tháng | `xuatBangLuongCSV(1, "test_bang_luong_t1.csv")` và tháng `13` | Tháng 1 ghi đúng 9 dòng (`Thang,MaNV,HoTen,LoaiNV,ChiTiet,ThucLinh` + 8 NV); tháng 13 trả `false` | **PASS** |
| **TC11** | Chuẩn hóa khoảng trắng (`trim`) | Tạo NV mã/tên toàn dấu cách `"   "`, thêm trùng `"  FT01  "`, tìm `"  FT01 "` | Từ chối chuỗi rỗng, tự cắt dấu cách, bắt trùng mã và giải phóng bộ nhớ | **PASS** |
| **TC12** | Chặn số thực phi hữu hạn (`NaN`/`Inf`) | Truyền `NaN` / `Infinity` vào constructor, `chamCong`, và `locTheoKhoangLuong` | Từ chối hoàn toàn mọi giá trị `NaN` và `Infinity` | **PASS** |

- **Kết quả kiểm chứng:** Biên dịch sạch với `-std=c++11 -Wall -Wextra -Wpedantic -Wshadow -Wfloat-equal -Wnon-virtual-dtor -Woverloaded-virtual -Wold-style-cast -Werror`, chạy `make sanitize` (ASan + UBSan): **12 PASS, 0 FAIL, 0 memory leak**.

---

## 2. Nhật ký sử dụng công cụ AI (Minh bạch theo Mục 9.2)

| Ngày | Công cụ AI | Phần việc đã dùng AI hỗ trợ | Cách sinh viên kiểm tra / chỉnh sửa & tự chủ kiến thức |
| :--- | :--- | :--- | :--- |
| 2026-12-19 | Antigravity (Gemini) | Thiết kế cấu trúc tách file `.h`/`.cpp`, refactor C++11 (`NhanVien*` + `delete`), viết `Makefile` và bộ test cơ bản | Đọc lại toàn bộ mã nguồn, kiểm tra 3 vị trí `delete` và cơ chế `virtual`/`override`. |
| 2026-12-20 | Antigravity (Gemini) | Rà soát lỗi biên (`trim`, đọc số theo dòng nghiêm ngặt, chặn `NaN`/`Inf`) | Bổ sung test và chạy lại ASan/UBSan đạt 0 warning, 0 leak. |
| 2026-12-25 | Antigravity (Gemini) | Bổ sung quản lý chấm công & xuất bảng lương theo từng tháng (`1–12`, không cần năm); tinh gọn còn đúng 3 chức năng mở rộng (lọc, thống kê, xuất CSV) | Cập nhật 12 test cases, chạy `make sanitize`, kiểm tra trực tiếp file `bang_luong_thang_1.csv` và báo cáo tháng 1, 2, 4 trên Console. |
