# Đồ án OOP C++ – Hệ thống Quản lý Nhân sự & Tính lương

Ứng dụng Console viết bằng **C++11** (tương thích Dev-C++ và GCC/Clang) quản lý danh sách nhân viên, chấm công và xuất bảng lương, đáp ứng đầy đủ **YC1**, **YC2**, **YC3** và đúng **3 chức năng mở rộng**:
1. **Lọc danh sách** theo **loại nhân viên** (`Full-time`, `Part-time`, `Quan ly`, `Sale`) và **khoảng lương**.
2. **Thống kê & báo cáo tổng hợp**: quỹ lương từng loại, tổng quỹ lương toàn công ty và thông tin nhân viên có lương cao nhất.
3. **Xuất bảng lương ra file `.csv`** (mặc định `bang_luong.csv`).

## Cấu trúc thư mục

```text
QuanLyNhanSu/
├── include/            # File header (.h) khai báo lớp (có Include Guard)
├── src/                # File cài đặt (.cpp) và giao diện Console (main.cpp)
├── tests/              # Bộ 12 kịch bản kiểm thử tự động (test_runner.cpp)
├── docs/               # Tài liệu bàn giao D1, D2 (UML), D4 (Test & Nhật ký AI)
├── .github/workflows/  # GitHub Actions CI tự động build & chạy test sanitizer
└── Makefile            # Lệnh build (-std=c++11), test, kiểm tra rò rỉ bộ nhớ (ASan/UBSan)
```

## Hướng dẫn biên dịch & chạy

```bash
make all && ./build/quanly_nhansu   # Chạy ứng dụng Console (có 8 nhân viên mẫu)
make test                           # Chạy 12 test cases
make sanitize                       # Chạy 12 test cases kèm ASan & UBSan
make clean                          # Dọn dẹp file build & CSV
```
