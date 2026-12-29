# Đồ án OOP C++ – Hệ thống Quản lý Nhân sự & Tính lương theo tháng (Dữ liệu CSV)

Ứng dụng Console viết bằng **C++11 cơ bản, dễ đọc** (chỉ dùng các thư viện quen thuộc `iostream`, `fstream`, `sstream`, `iomanip`, `string`, `vector`, `map`, `stdexcept`), quản lý nhân sự và tính lương **theo từng tháng (`1–12`, không cần năm)** trực tiếp trên nguồn dữ liệu CSV bên ngoài.

## Tính năng chính
- **Import dữ liệu thực tế từ CSV bên ngoài (`data/nhansu_2026.csv`):** Gồm **117 bản ghi** xuyên suốt **Tháng 1 $\rightarrow$ 29/12/2026** với biến động sát thực tế giữa các tháng:
  - Biến động nhân sự: Đầu năm 8 NV $\rightarrow$ Tháng 4 tuyển thêm `FT03`, `PT03` (10 NV) $\rightarrow$ Sau tháng 7 `PT02` nghỉ việc (còn 9 NV ở Tháng 8) $\rightarrow$ Tháng 9 tuyển thêm `QL03`, `SL03` (11 NV đến cuối năm).
  - Biến động thu nhập: Thưởng Tết tháng 1, nghỉ Tết ít ngày công tháng 2, tăng lương cơ bản/đơn giá giờ/hệ số/hoa hồng giữa năm (tháng 6, 7, 10), Part-time tăng giờ làm dịp hè (tháng 6–8), doanh số Sale bùng nổ dịp Black Friday tháng 11 (`SL03` vươn lên Top 1 lương toàn công ty), và thưởng KPI cuối năm tháng 12.
- **Chọn tháng làm việc ngay từ đầu (`1–12`):** Khi vừa khởi động, chương trình yêu cầu người dùng nhập tháng muốn xử lý (`1–12`) ngay lập tức (không mặc định mở ở Tháng 12) và có thể chuyển sang tháng khác bất cứ lúc nào trên Menu.
- **Tự động ghi đè (Overwrite) không sinh file mới:** Mỗi lần Thêm NV, Chấm công, Điều chỉnh mức lương hoặc Xóa NV trong tháng, hệ thống tự động ghi đè trực tiếp vào `data/nhansu_2026.csv` qua hàm thuần ảo đa hình `xuatDongDuLieuCSV()`.
- **Đúng 3 chức năng mở rộng:**
  1. Lọc danh sách theo **loại nhân viên** và **khoảng lương** trong tháng đang chọn.
  2. Thống kê quỹ lương theo 4 loại, **tổng quỹ lương toàn công ty** và **nhân viên lương cao nhất** của tháng đang chọn.
  3. Xuất bảng lương của tháng đang chọn ghi đè ra `data/bang_luong_xuat.csv`.

## Cấu trúc thư mục

```text
QuanLyNhanSu/
├── data/
│   └── nhansu_2026.csv # Dữ liệu nhân sự gốc 12 tháng năm 2026 (117 bản ghi thực tế)
├── include/            # File header (.h) khai báo lớp (có Include Guard)
├── src/                # File cài đặt (.cpp) và giao diện Console (main.cpp)
├── tests/              # Bộ 12 kịch bản kiểm thử tự động (test_runner.cpp)
├── docs/               # Tài liệu bàn giao D1, D2 (UML), D4 (Test & Nhật ký AI)
├── .github/workflows/  # GitHub Actions CI tự động build & chạy test sanitizer
└── Makefile            # Lệnh build (-std=c++11), test, kiểm tra rò rỉ bộ nhớ (ASan/UBSan)
```

## Hướng dẫn biên dịch & chạy

```bash
cd QuanLyNhanSu
make all && ./build/quanly_nhansu   # Chạy Console (nạp CSV và hỏi tháng 1-12 ngay từ đầu)
make test                           # Chạy 12 test cases tự động
make sanitize                       # Chạy 12 test cases kèm ASan & UBSan (kiểm tra memory leak)
make clean                          # Dọn dẹp thư mục build & file báo cáo tạm
```
