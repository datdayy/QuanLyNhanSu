# D4 – Tài liệu Kiểm thử (Test Cases) & Nhật ký sử dụng AI

## 1. Bảng kịch bản kiểm thử (12 Test Cases tự động – `tests/test_runner.cpp`)

| Mã TC | Nhóm kiểm thử | Đầu vào / Thao tác | Kết quả mong đợi | Kết quả thực tế |
| :---: | :--- | :--- | :--- | :---: |
| **TC01** | Hợp lệ & Đa hình (YC3) | Thêm đủ 4 loại NV (`FT01`, `PT01`, `QL01`, `SL01`) ở tháng 1 và gọi `tinhTongQuyLuong(1)` | Tổng quỹ lương tháng 1 = `60,050,000` VND (gọi đúng công thức từng lớp con qua `NhanVien*`) | **PASS** |
| **TC02** | Khóa `(thang, maNV)` & Giải phóng bộ nhớ (YC1) | Thêm `FT01` ở T1, thêm tiếp `NVPartTime` trùng mã `FT01` ở T1, sau đó thêm `FT01` ở T7 với lương mới `12.5M` | Trùng mã cùng T1 bị từ chối & tự `delete` con trỏ (0 leak); khác tháng (T7) cho phép lưu mức lương mới | **PASS** |
| **TC03** | Nhập sai – Lương âm & Tháng sai (YC1) | Tạo `NVFullTime` với `lcb = -5,000,000`; `NVPartTime` tháng `0`; `NVQuanLy` tháng `13` | Cả 3 đều ném ngoại lệ `std::invalid_argument` | **PASS** |
| **TC04** | Nhập sai – Giới hạn theo tháng (YC1) | Tạo `NVQuanLy` ngày `30` tháng 2; `NVFullTime` ngày `31` tháng 4; `NVPartTime` giờ `-5`; `NVSale` hoa hồng `1.5` | Cả 4 đều bị từ chối bằng `std::invalid_argument` | **PASS** |
| **TC05** | Trường hợp biên – Công = 0 / Tháng trống | Tạo `FT03` (`ngayCong = 0`), `PT03` (`gioLam = 0`) ở T1; kiểm tra `tinhTongQuyLuong(1)`, `timLuongCaoNhat(1)` và T6 trống | Nghỉ không lương (`soNgayCong = 0`) có lương = `0`, `timLuongCaoNhat(1) == nullptr`, quỹ lương T6 = `0` | **PASS** |
| **TC06** | Chấm công & Điều chỉnh lương đa hình | Ở T7: chấm công `FT01` (`21.5` bị chặn, `22` hợp lệ), tăng LCB lên `12.5M`; chấm công `PT01` `100h`, tăng giá giờ `58k` | Cập nhật đa hình chính xác: lương `FT01` = `12,500,000` VND, lương `PT01` = `5,800,000` VND | **PASS** |
| **TC07** | Import CSV 2026 & Biến động thực tế | Gọi `taiDuLieuCSV("data/nhansu_2026.csv", soLoi)`, kiểm tra sĩ số T1/T4/T8/T12 và mức lương `FT01` giữa T1 và T7 | Nạp `117` bản ghi (`0` dòng lỗi); sĩ số biến động `T1=8 -> T4=10 -> T8=9 -> T12=11`; lương `FT01` T7 khác T1 do tăng lương | **PASS** |
| **TC08** | Tự động Ghi đè (Overwrite) CSV | Nạp CSV tạm, Thêm `PT09`, Chấm công & Tăng lương `FT01` ở T5 rồi đọc lại bằng `QuanLyNhanSu` mới; Xóa `PT09` rồi đọc lại | Mọi thay đổi đều ghi đè trực tiếp vào file CSV gốc (không tạo file mới), đọc lại khớp 100% | **PASS** |
| **TC09** | Chống crash khi CSV bên ngoài bị lỗi | Đọc file CSV chứa 1 dòng đúng + 3 dòng lỗi (trùng mã cùng tháng, ngày T2=30, thiếu cột) | Nạp đúng `1` bản ghi hợp lệ, báo `soDongLoi == 3`, không crash, 0 memory leak | **PASS** |
| **TC10** | Chức năng mở rộng 1 – Lọc theo tháng | `locTheoLoai(1, "sale")`, `locTheoLoai(12, "sale")` và `locTheoKhoangLuong(12, 15M, 25M)` trên CSV 2026 | T1 lọc ra `2` Sale, T12 lọc ra `3` Sale (do tuyển thêm `SL03` từ T9), lọc đúng khoảng lương T12 | **PASS** |
| **TC11** | Chức năng mở rộng 2 – Top 1 thay đổi theo tháng | Gọi `timLuongCaoNhat` ở Tháng 1, Tháng 11 (Black Friday) và Tháng 12 | Top 1 thay đổi sát thực tế: T1 là `QL01`, T11 mùa sale là `SL03` (`34.5M` vượt Quản lý), T12 là `QL03` | **PASS** |
| **TC12** | Chức năng mở rộng 3 – Ghi đè báo cáo CSV | Xuất báo cáo Tháng 2 (`8` NV) rồi xuất Tháng 12 (`11` NV) vào cùng 1 file `test_bao_cao.csv` | File bị ghi đè thành báo cáo Tháng 12 (đúng `12` dòng: 1 tiêu đề + 11 NV), hỗ trợ `trim` mã có khoảng trắng | **PASS** |

- **Kết quả kiểm chứng:** Code C++11 cơ bản (không mảng lồng phức tạp, không hàm nâng cao), biên dịch **0 warning** kể cả với `-Wall -Wextra -Wpedantic -Wshadow -Wfloat-equal -Werror`; chạy `make sanitize` (ASan + UBSan): **12 PASS, 0 FAIL, 0 memory leak**.

---

## 2. Nhật ký sử dụng công cụ AI (Minh bạch theo Mục 9.2)

| Ngày | Công cụ AI | Phần việc đã dùng AI hỗ trợ | Cách sinh viên kiểm tra / chỉnh sửa & tự chủ kiến thức |
| :--- | :--- | :--- | :--- |
| 2026-12-19 | Antigravity (Gemini) | Thiết kế cấu trúc tách file `.h`/`.cpp`, C++11 (`NhanVien*` + `delete`), viết `Makefile` và bộ test cơ bản | Đọc hiểu mã nguồn, kiểm tra giải phóng bộ nhớ và cơ chế `virtual`/`override`. |
| 2026-12-25 | Antigravity (Gemini) | Bổ sung quản lý chấm công & bảng lương theo từng tháng (`1–12`), tinh gọn đúng 3 chức năng mở rộng | Chạy test và kiểm tra kết quả từng tháng trên Console. |
| 2026-12-29 | Antigravity (Gemini) | Thiết kế dữ liệu `data/nhansu_2026.csv` 8 cột sát thực tế qua 12 tháng (biến động nhân sự, tăng lương, mùa sale), bắt buộc chọn tháng ngay khi khởi động và ghi đè CSV | Kiểm tra đối chiếu chênh lệch lương/sĩ số giữa các tháng 1–12, chạy thử luồng chọn tháng từ đầu trên Console và 12 test cases dưới ASan. |
