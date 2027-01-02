# D1 – Phiếu đăng ký đề tài & Phân tích yêu cầu

- **Học phần:** Lập trình Hướng đối tượng (C++)
- **Giảng viên phụ trách:** Nguyễn Thị Ngọc
- **Đề tài (Lĩnh vực 6):** Quản lý Nhân sự & Tính lương hằng tháng từ nguồn dữ liệu CSV (Console C++11)
- **Quy mô nhóm:** 3 sinh viên *(1 Leader + 2 thành viên)*

---

## 1. Mô tả ngắn bài toán
Xây dựng phần mềm quản lý nhân sự, chấm công, điều chỉnh lương và xuất bảng lương **theo từng tháng (tháng 1 đến tháng 12, không cần năm)** trên giao diện Console với cú pháp C++11 cơ bản, dễ đọc.
- Dữ liệu nhân sự cả năm 2026 (**117 bản ghi từ Tháng 1 đến 29/12/2026**) được **import trực tiếp từ file `data/nhansu_2026.csv`** khi khởi động, phản ánh sát biến động thực tế qua từng tháng: tuyển mới (`FT03`, `PT03` tháng 4; `QL03`, `SL03` tháng 9), nghỉ việc (`PT02` sau tháng 7), thưởng Tết (tháng 1), nghỉ Tết ít ngày công (tháng 2), tăng lương & nâng hệ số/hoa hồng giữa năm (tháng 6, 7, 10), Part-time tăng giờ hè (tháng 6–8), bùng nổ doanh số Black Friday (tháng 11) và thưởng KPI cuối năm (tháng 12).
- Ngay khi mở chương trình, hệ thống **yêu cầu người dùng chọn tháng làm việc (`1–12`) ngay từ đầu** (không mặc định in Tháng 12), đồng thời cho phép chuyển sang tháng khác bất cứ lúc nào trên Menu.
- Mọi thao tác Thêm / Chấm công / Điều chỉnh mức lương / Xóa đều **tự động ghi đè (overwrite)** trực tiếp vào `data/nhansu_2026.csv` (không sinh file mới).

---

## 2. Đáp ứng 3 yêu cầu cốt lõi (YC1 – YC3)

| Yêu cầu | Cách hiện thực trong đồ án |
| :--- | :--- |
| **YC1 – Đóng gói & Hợp lệ** | Toàn bộ thuộc tính để `private`, không viết setter tràn lan (đã lược bỏ 6 setter thừa không dùng tới ở 3 lớp con). Mỗi đối tượng `NhanVien` đại diện cho bản ghi lương của một nhân viên tại một `thang` (`1–12`), giữ `thang`, `maNV`, `hoTen`; các lớp con giữ thuộc tính lương và chấm công đơn giản (không cần mảng 12 phần tử). Kiểm tra chặt cả khi nhập tay lẫn khi import CSV: chuẩn hóa `trim`, mã không rỗng & không trùng trong cùng một tháng (`tonTaiMaTrongThang`), `thang` thuộc `[1, 12]`, số ngày công nguyên trong `[0, soNgayToiDaCuaThang(thang)]` (T2 tối đa 29, T4/6/9/11 tối đa 30, còn lại 31), số giờ làm trong `[0, soNgayToiDa * 24]`, lương/phụ cấp/thưởng/doanh số không âm, `heSoChucVu >= 1.0`, `tiLeHoaHong` thuộc `[0.0, 1.0]`. Dòng CSV lỗi bị bỏ qua an toàn, không crash. |
| **YC2 – Quan hệ lớp & Tách nghiệp vụ** | Lớp `QuanLyNhanSu` sở hữu danh sách qua `std::vector<NhanVien*>` (Composition, cấp phát bằng `new` và giải phóng rõ ràng bằng `delete` trong `xoaTatCaNhanVien()`/`~QuanLyNhanSu()`, `xoaNhanVien()`, và `themNhanVien()` khi trùng mã trong tháng). Toàn bộ nghiệp vụ & đọc/ghi CSV nằm trong class; `main.cpp` chỉ yêu cầu người dùng chọn `thangDangXuLy` lúc khởi động và hiển thị menu Console. |
| **YC3 – Kế thừa & Đa hình thực chất** | Lớp cơ sở trừu tượng `NhanVien` có **7 hàm thuần ảo** (`tinhLuong()`, `getLoai()`, `moTaChiTiet()`, `capNhatChamCong(giaTri)`, `capNhatMucLuong(mucMoi)`, `getDonViChamCong()`, `xuatDongDuLieuCSV()`) và `virtual ~NhanVien() = default`. Bốn lớp con `NVFullTime`, `NVPartTime`, `NVQuanLy`, `NVSale` kế thừa `public` và ghi đè bằng `override`. Không dùng `if/switch` kiểm tra loại khi xử lý danh sách và không dùng `dynamic_cast`. |

---

## 3. Đúng 3 chức năng mở rộng đã chốt
1. **Lọc danh sách trong tháng đang chọn (`1–12`):** Lọc theo **loại nhân viên** (`Full-time`, `Part-time`, `Quan ly`, `Sale`) và theo **khoảng lương**.
2. **Thống kê & Báo cáo tổng hợp theo tháng đang chọn (`1–12`):** Quỹ lương & số lượng của từng loại (`Full-time`, `Part-time`, `Quan ly`, `Sale`), **tổng quỹ lương toàn công ty**, và **thông tin nhân viên có lương cao nhất** trong tháng.
3. **Đọc/Ghi đè dữ liệu CSV & Xuất báo cáo bảng lương tháng ra `.csv`:** Tự động import & ghi đè `data/nhansu_2026.csv` khi cập nhật; xuất bảng lương tháng đang chọn ghi đè vào `data/bang_luong_xuat.csv`.

---

## 4. Bảng phân công 3 thành viên

| STT | Thành viên | Class & File sở hữu (`D3`) | Chức năng mở rộng & Kiểm thử phụ trách |
| :---: | :--- | :--- | :--- |
| 1 | **Nguyễn Văn Minh Đạt** *(26810020 – Nhóm trưởng)* | `NhanVien` (`NhanVien.h/.cpp`), lõi `QuanLyNhanSu` (`themNhanVien`, `xoaNhanVien`, `~QuanLyNhanSu`, `chamCong`, `dieuChinhMucLuong`, `taiDuLieuCSV`, `luuDuLieuCSV`), khung `main.cpp` (chọn tháng ngay khi khởi động), `data/nhansu_2026.csv` & `Makefile` | **CN3:** Import/Ghi đè `data/nhansu_2026.csv` & Xuất báo cáo bảng lương tháng ghi đè `data/bang_luong_xuat.csv`.<br>**Test (`tests/test_runner.cpp`):** Khung test (`xapXiBang`, `kiemTra`, `timFileDuLieuCSV`) & `TC01, TC02, TC07, TC08, TC09, TC12`. |
| 2 | **Lê Đình Nghĩa** *(26810046)* | `NVFullTime` (`NVFullTime.h/.cpp`), `NVQuanLy` (`NVQuanLy.h/.cpp`) | **CN1:** Lọc danh sách theo loại NV & khoảng lương tháng đang chọn (`toLowerASCII`, `locTheoLoai`, `locTheoKhoangLuong`, `inKetQuaLoc`, `menuLocDanhSach`).<br>**Test (`tests/test_runner.cpp`):** `TC03, TC04, TC10`. |
| 3 | **........................ Thiện** *(MSSV: ................)* | `NVPartTime` (`NVPartTime.h/.cpp`), `NVSale` (`NVSale.h/.cpp`), `struct ThongKeLoai` | **CN2:** Thống kê & báo cáo quỹ lương theo 4 loại, tổng toàn công ty & NV lương cao nhất theo tháng (`tinhTongQuyLuong`, `thongKeTheoLoai`, `timLuongCaoNhat`, `menuThongKe`).<br>**Test (`tests/test_runner.cpp`):** `TC05, TC06, TC11`. |
