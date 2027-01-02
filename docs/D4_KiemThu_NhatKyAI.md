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
| **TC07** | Import CSV 2026 & Biến động tổng quát | Tự dò CSV qua `timFileDuLieuCSV()`, gọi `taiDuLieuCSV(csvPath, soLoi)`, duyệt 12 tháng kiểm tra sĩ số & quỹ lương (không khóa cứng số lượng) | `okLoad == true`, `soLoi == 0`, `tongSoBanGhi() > 0`, đủ 12 tháng đều có NV (`sl > 0`) và có biến động sĩ số hoặc quỹ lương | **PASS** |
| **TC08** | Tự động Ghi đè (Overwrite) CSV | Nạp CSV tạm, Thêm `PT09`, Chấm công & Tăng lương `FT01` ở T5 rồi đọc lại bằng `QuanLyNhanSu` mới; Xóa `PT09` rồi đọc lại | Mọi thay đổi đều ghi đè trực tiếp vào file CSV gốc (không tạo file mới), đọc lại khớp 100% | **PASS** |
| **TC09** | Chống crash khi CSV bên ngoài bị lỗi | Đọc file CSV chứa 1 dòng đúng + 3 dòng lỗi (trùng mã cùng tháng, ngày T2=30, thiếu cột) | Nạp đúng `1` bản ghi hợp lệ, báo `soDongLoi == 3`, không crash, 0 memory leak | **PASS** |
| **TC10** | Chức năng mở rộng 1 – Lọc linh hoạt | Lấy mẫu động từ `dsT12[0]`, gọi `locTheoLoai(12, loaiMau)`, `locTheoKhoangLuong(12, luongMau ± 1)` và thử `min > max` | Lọc đúng loại, đúng khoảng lương và trả rỗng khi `min > max` (chạy được ngay cả khi thay đổi CSV) | **PASS** |
| **TC11** | Chức năng mở rộng 2 – Thống kê tổng quát | Với T1, T11, T12 tự tính `maxLuong` thực tế để đối chiếu `timLuongCaoNhat`; cộng tổng `thongKeTheoLoai(12)` | `timLuongCaoNhat` khớp max thực tế ở T1/T11/T12; tổng số lượng & quỹ lương 4 loại khớp T12 | **PASS** |
| **TC12** | Chức năng mở rộng 3 – Ghi đè báo cáo CSV | Xuất báo cáo Tháng 2 rồi xuất Tháng 12 ghi đè vào cùng 1 file `test_bao_cao.csv`, kiểm tra `trim` mã mẫu `dsT12[0]` | File bị ghi đè đúng `dsT12.size() + 1` dòng (1 tiêu đề + NV T12), dòng 2 bắt đầu bằng `12,`, `trim` đúng | **PASS** |

- **Kết quả kiểm chứng:** Code C++11 cơ bản (không mảng lồng phức tạp, không hàm nâng cao), biên dịch **0 warning** kể cả với `-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wfloat-equal -Wnon-virtual-dtor -Woverloaded-virtual -Wold-style-cast -Wcast-qual -Wnull-dereference -Wformat=2 -Werror`; chạy `make sanitize` (ASan + UBSan) và chạy `./test_runner` từ `build/`: **12 PASS, 0 FAIL, 0 memory leak**.

---

## 2. Nhật ký sử dụng công cụ AI (Minh bạch theo Mục 9.2)

| Ngày | Công cụ AI | Phần việc đã dùng AI hỗ trợ | Cách sinh viên kiểm tra / chỉnh sửa & tự chủ kiến thức |
| :--- | :--- | :--- | :--- |
| 2026-12-19 | Antigravity (Gemini) | Thiết kế cấu trúc tách file `.h`/`.cpp`, C++11 (`NhanVien*` + `delete`), viết `Makefile` và bộ test cơ bản | Đọc hiểu mã nguồn, kiểm tra giải phóng bộ nhớ và cơ chế `virtual`/`override`. |
| 2026-12-25 | Antigravity (Gemini) | Bổ sung quản lý chấm công & bảng lương theo từng tháng (`1–12`), tinh gọn đúng 3 chức năng mở rộng | Chạy test và kiểm tra kết quả từng tháng trên Console. |
| 2026-12-29 | Antigravity (Gemini) | Thiết kế dữ liệu `data/nhansu_2026.csv` 8 cột sát thực tế qua 12 tháng (biến động nhân sự, tăng lương, mùa sale), bắt buộc chọn tháng ngay khi khởi động và ghi đè CSV | Kiểm tra đối chiếu chênh lệch lương/sĩ số giữa các tháng 1–12, chạy thử luồng chọn tháng từ đầu trên Console và 12 test cases dưới ASan. |
| 2027-01-02 | Antigravity (Gemini) | Sửa `tests/test_runner.cpp` sang kiểm thử linh hoạt (thêm `timFileDuLieuCSV()`), rà soát xóa 6 setter thừa ở 3 lớp con, tạo sơ đồ UML/Draw.io và xuất báo cáo chuẩn học thuật `.docx` cho bản `QuanLyNhanSu(1)` | Xác nhận biên dịch 0 cảnh báo (`-Werror`), chạy `make test` và `make sanitize` đạt `12 PASS, 0 FAIL, 0 leak`, kiểm tra đối chiếu mã nguồn với UML và tài liệu. |
