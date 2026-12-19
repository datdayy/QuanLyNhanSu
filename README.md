# Đồ án OOP C++ – Hệ thống Quản lý Nhân sự & Tính lương

Ứng dụng Console viết bằng **C++11** (tương thích Dev-C++ và GCC/Clang) đáp ứng đầy đủ các tiêu chí **YC1 (Đóng gói & Hợp lệ)**, **YC2 (Quan hệ lớp & Tách nghiệp vụ)**, **YC3 (Kế thừa & Đa hình thực chất)** và 3 chức năng mở rộng (Tìm kiếm/Lọc, Thống kê/Sắp xếp, Xuất bảng lương CSV).

## Đặc điểm kỹ thuật nổi bật
- **Lớp cha `NhanVien` tinh gọn:** chỉ giữ `maNV`, `hoTen` và 5 hàm thuần ảo (`tinhLuong`, `getLoai`, `moTaChiTiet`, `capNhatChamCong`, `getDonViChamCong`) + `virtual ~NhanVien()`. Không có thuộc tính dư thừa ở `NVPartTime`.
- **Đa hình 100%:** không dùng `if/switch` kiểm tra loại nhân viên và không dùng `dynamic_cast` ở bất kỳ đâu (kể cả chấm công).
- **Quản lý bộ nhớ tường minh (`NhanVien*` + `new`/`delete`):** giải phóng bộ nhớ đầy đủ tại 3 vị trí (`~QuanLyNhanSu()`, `xoaNhanVien()`, và `themNhanVien()` khi từ chối trùng mã); cấm copy để tránh Shallow Copy / Double Free.
- **Tương thích C++11:** không dùng `unique_ptr`, `make_unique`, `constexpr` hay lambda.

## Cấu trúc thư mục

```text
QuanLyNhanSu/
├── include/            # File header (.h) khai báo lớp (có Include Guard)
├── src/                # File cài đặt (.cpp) và giao diện Console (main.cpp)
├── tests/              # Bộ 10 kịch bản kiểm thử tự động (test_runner.cpp)
├── docs/               # Tài liệu bàn giao D1, D2 (UML), D4 (Test & Nhật ký AI)
├── .github/workflows/  # GitHub Actions CI tự động build & chạy test sanitizer
└── Makefile            # Lệnh build (-std=c++11), test, kiểm tra rò rỉ bộ nhớ (ASan/UBSan)
```

## Hướng dẫn biên dịch & chạy

### 1. Biên dịch & chạy chương trình Console
```bash
make all
./build/quanly_nhansu
```
*(Chương trình khởi tạo sẵn **8 nhân viên mẫu** thuộc đủ 4 loại: Full-time, Part-time, Quản lý, Sale để tiện demo ngay.)*

### 2. Chạy bộ kiểm thử tự động (10 Test Cases)
```bash
make test
```

### 3. Chạy kiểm thử kèm kiểm tra lỗi bộ nhớ (AddressSanitizer & UBSan)
```bash
make sanitize
```

### 4. Dọn dẹp file build
```bash
make clean
```
