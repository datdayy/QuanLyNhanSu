#include "NVFullTime.h"
#include "NVPartTime.h"
#include "NVQuanLy.h"
#include "NVSale.h"
#include "QuanLyNhanSu.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

static std::string chuyenChuThuong(const std::string& s) {
    std::string kq = s;
    for (std::size_t i = 0; i < kq.length(); i++) {
        if (kq[i] >= 'A' && kq[i] <= 'Z') {
            kq[i] = static_cast<char>(kq[i] + ('a' - 'A'));
        }
    }
    return kq;
}

static int docSoNguyen(const std::string& loiNhac) {
    std::string dong;
    while (true) {
        std::cout << loiNhac;
        if (!std::getline(std::cin, dong)) {
            return 0;
        }
        std::istringstream iss(dong);
        int val = 0;
        char du = '\0';
        if ((iss >> val) && !(iss >> du)) {
            return val;
        }
        std::cout << "  [Loi] Vui long nhap mot so nguyen hop le (khong kem so le/ky tu la).\n";
    }
}

static double docSoThuc(const std::string& loiNhac) {
    std::string dong;
    while (true) {
        std::cout << loiNhac;
        if (!std::getline(std::cin, dong)) {
            return 0.0;
        }
        std::string chuThuong = chuyenChuThuong(NhanVien::trim(dong));
        if (chuThuong.find("nan") == std::string::npos &&
            chuThuong.find("inf") == std::string::npos) {
            std::istringstream iss(chuThuong);
            double val = 0.0;
            char du = '\0';
            if ((iss >> val) && !(iss >> du)) {
                return val;
            }
        }
        std::cout << "  [Loi] Vui long nhap mot so thuc hop le.\n";
    }
}

static int docThang(const std::string& loiNhac) {
    while (true) {
        int thang = docSoNguyen(loiNhac);
        if (!std::cin) {
            return 0;
        }
        if (NhanVien::laThangHopLe(thang)) {
            return thang;
        }
        std::cout << "  [Loi] Thang khong hop le. Vui long nhap tu 1 den 12.\n";
    }
}

static std::string docChuoi(const std::string& loiNhac) {
    std::string s;
    std::cout << loiNhac;
    if (!std::getline(std::cin, s)) {
        return "";
    }
    return NhanVien::lamSachChuoiCSV(s);
}

static bool fileTonTai(const std::string& path) {
    std::ifstream f(path.c_str());
    return f.is_open();
}

static void inTieuDeBang() {
    std::cout << std::left
              << std::setw(8) << "Ma NV"
              << std::setw(20) << "Ho va ten"
              << std::setw(12) << "Loai NV"
              << std::setw(54) << "Chi tiet tinh luong"
              << std::right << std::setw(15) << "Thuc linh (VND)" << '\n';
    std::cout << std::string(109, '-') << '\n';
}

static void inMotNhanVien(const NhanVien& nv) {
    std::cout << std::left
              << std::setw(8) << nv.getMaNV()
              << std::setw(20) << nv.getHoTen()
              << std::setw(12) << nv.getLoai()
              << std::setw(54) << nv.moTaChiTiet()
              << std::right << std::fixed << std::setprecision(0)
              << std::setw(15) << nv.tinhLuong() << '\n';
}

static void inBangLuongThang(const QuanLyNhanSu& ql, int thang) {
    std::vector<const NhanVien*> ds = ql.layDanhSachTheoThang(thang);
    if (ds.empty()) {
        std::cout << "Thang " << thang << " hien chua co du lieu nhan vien.\n";
        return;
    }
    std::cout << "\n>>> BANG LUONG THANG " << thang << " <<<\n";
    inTieuDeBang();
    for (std::size_t i = 0; i < ds.size(); i++) {
        inMotNhanVien(*ds[i]);
    }
    std::cout << std::string(109, '-') << '\n';
    std::cout << "So nhan vien Thang " << thang << ": " << ds.size()
              << " | Tong quy luong Thang " << thang << ": "
              << std::fixed << std::setprecision(0)
              << ql.tinhTongQuyLuong(thang) << " VND\n";
}

static void inKetQuaLoc(const std::vector<const NhanVien*>& ds, int thang) {
    if (ds.empty()) {
        std::cout << "Khong tim thay nhan vien phu hop trong Thang " << thang << ".\n";
        return;
    }
    std::cout << "\n>>> KET QUA LOC (THANG " << thang << ") <<<\n";
    inTieuDeBang();
    for (std::size_t i = 0; i < ds.size(); i++) {
        inMotNhanVien(*ds[i]);
    }
}

static void menuThemNhanVien(QuanLyNhanSu& ql, int thangDangXuLy) {
    std::cout << "\n--- THEM NHAN VIEN VAO THANG " << thangDangXuLy << " ---\n"
              << "1. Nhan vien Full-time\n"
              << "2. Nhan vien Part-time\n"
              << "3. Nhan vien Quan ly\n"
              << "4. Nhan vien Sale\n";
    int loai = docSoNguyen("Chon loai (1-4): ");
    if (!std::cin) {
        return;
    }
    if (loai < 1 || loai > 4) {
        std::cout << "  [Loi] Lua chon loai khong hop le.\n";
        return;
    }

    std::string ma = docChuoi("Ma nhan vien: ");
    if (ma.empty()) {
        std::cout << "  [Tu choi] Ma nhan vien khong duoc de trong!\n";
        return;
    }
    if (ql.tonTaiMaTrongThang(thangDangXuLy, ma)) {
        std::cout << "  [Tu choi] Ma '" << ma << "' da ton tai trong Thang "
                  << thangDangXuLy << "!\n";
        return;
    }
    std::string ten = docChuoi("Ho va ten: ");
    if (ten.empty()) {
        std::cout << "  [Tu choi] Ho va ten khong duoc de trong!\n";
        return;
    }

    try {
        NhanVien* nv = nullptr;
        int maxNgay = NhanVien::soNgayToiDaCuaThang(thangDangXuLy);
        int maxGio = maxNgay * 24;
        std::ostringstream ossNgay;
        ossNgay << "So ngay cong thang " << thangDangXuLy << " (0-" << maxNgay << "): ";
        std::ostringstream ossGio;
        ossGio << "So gio lam thang " << thangDangXuLy << " (0-" << maxGio << "): ";

        if (loai == 1) {
            double lcb = docSoThuc("Luong co ban (VND): ");
            int ngay = docSoNguyen(ossNgay.str());
            double pc = docSoThuc("Phu cap (VND): ");
            double thuong = docSoThuc("Thuong (VND): ");
            nv = new NVFullTime(thangDangXuLy, ma, ten, lcb, ngay, pc, thuong);
        } else if (loai == 2) {
            double gio = docSoThuc(ossGio.str());
            double donGia = docSoThuc("Luong theo gio (VND): ");
            nv = new NVPartTime(thangDangXuLy, ma, ten, gio, donGia);
        } else if (loai == 3) {
            double lcb = docSoThuc("Luong co ban (VND): ");
            int ngay = docSoNguyen(ossNgay.str());
            double heSo = docSoThuc("He so chuc vu (>= 1.0): ");
            double pcCV = docSoThuc("Phu cap chuc vu (VND): ");
            nv = new NVQuanLy(thangDangXuLy, ma, ten, lcb, ngay, heSo, pcCV);
        } else {
            double lcb = docSoThuc("Luong co ban (VND): ");
            int ngay = docSoNguyen(ossNgay.str());
            double doanhSo = docSoThuc("Doanh so thang (VND): ");
            double tiLe = docSoThuc("Ti le hoa hong (0.0 - 1.0, VD 0.05 = 5%): ");
            nv = new NVSale(thangDangXuLy, ma, ten, lcb, ngay, doanhSo, tiLe);
        }

        if (ql.themNhanVien(nv)) {
            std::cout << "  [OK] Da them nhan vien vao Thang " << thangDangXuLy
                      << " va ghi de '" << ql.getDuongDanCSV() << "'.\n";
        } else {
            std::cout << "  [Tu choi] Khong the them nhan vien (trung ma).\n";
        }
    } catch (const std::invalid_argument& ex) {
        std::cout << "  [Tu choi - Du lieu khong hop le] " << ex.what() << '\n';
    }
}

static void menuCapNhatThang(QuanLyNhanSu& ql, int thangDangXuLy) {
    std::cout << "\n--- CHAM CONG / DIEU CHINH LUONG (THANG " << thangDangXuLy << ") ---\n";
    std::string ma = docChuoi("Nhap ma nhan vien: ");
    const NhanVien* nv = ql.timTheoMaTrongThang(thangDangXuLy, ma);
    if (nv == nullptr) {
        std::cout << "  [Loi] Khong tim thay nhan vien '" << ma
                  << "' trong Thang " << thangDangXuLy << ".\n";
        return;
    }

    std::cout << "Nhan vien: " << nv->getHoTen() << " (" << nv->getLoai() << ")\n"
              << "1. Cap nhat cham cong (" << nv->getDonViChamCong() << ")\n"
              << "2. Dieu chinh muc luong co ban / don gia gio trong Thang " << thangDangXuLy << "\n";
    int loaiCN = docSoNguyen("Chon (1-2): ");
    if (!std::cin) {
        return;
    }

    if (loaiCN == 1) {
        double giaTri = docSoThuc("Nhap " + nv->getDonViChamCong() + ": ");
        if (!std::cin) {
            return;
        }
        if (ql.chamCong(thangDangXuLy, ma, giaTri)) {
            std::cout << "  [OK] Da cap nhat cham cong va ghi de '"
                      << ql.getDuongDanCSV() << "'.\n";
        } else {
            std::cout << "  [Tu choi] Gia tri cham cong khong hop le!\n";
        }
    } else if (loaiCN == 2) {
        double mucMoi = docSoThuc("Nhap muc luong co ban / don gia gio moi (VND): ");
        if (!std::cin) {
            return;
        }
        if (ql.dieuChinhMucLuong(thangDangXuLy, ma, mucMoi)) {
            std::cout << "  [OK] Da cap nhat muc luong Thang " << thangDangXuLy
                      << " va ghi de '" << ql.getDuongDanCSV() << "'.\n";
        } else {
            std::cout << "  [Tu choi] Muc luong phai > 0!\n";
        }
    } else {
        std::cout << "  [Loi] Lua chon khong hop le.\n";
    }
}

static void menuLocDanhSach(const QuanLyNhanSu& ql, int thangDangXuLy) {
    std::cout << "\n--- LOC DANH SACH NHAN VIEN (THANG " << thangDangXuLy << ") ---\n"
              << "1. Loc theo loai nhan vien (Full-time / Part-time / Quan ly / Sale)\n"
              << "2. Loc theo khoang luong trong Thang " << thangDangXuLy << "\n";
    int chon = docSoNguyen("Chon (1-2): ");
    if (!std::cin) {
        return;
    }

    if (chon == 1) {
        std::string loai = docChuoi("Nhap loai (Full-time / Part-time / Quan ly / Sale): ");
        inKetQuaLoc(ql.locTheoLoai(thangDangXuLy, loai), thangDangXuLy);
    } else if (chon == 2) {
        double minL = docSoThuc("Luong toi thieu (VND): ");
        double maxL = docSoThuc("Luong toi da (VND): ");
        if (!std::cin) {
            return;
        }
        if (minL > maxL) {
            std::cout << "  [Loi] Luong toi thieu khong duoc lon hon luong toi da.\n";
            return;
        }
        inKetQuaLoc(ql.locTheoKhoangLuong(thangDangXuLy, minL, maxL), thangDangXuLy);
    } else {
        std::cout << "  [Loi] Lua chon khong hop le.\n";
    }
}

static void menuThongKe(const QuanLyNhanSu& ql, int thangDangXuLy) {
    std::map<std::string, ThongKeLoai> tk = ql.thongKeTheoLoai(thangDangXuLy);
    if (tk.empty()) {
        std::cout << "Thang " << thangDangXuLy << " chua co du lieu nhan vien.\n";
        return;
    }

    std::cout << "\n>>> BAO CAO QUY LUONG THANG " << thangDangXuLy << " <<<\n";
    std::cout << std::left << std::setw(15) << "Loai NV"
              << std::right << std::setw(10) << "So luong"
              << std::setw(22) << "Tong quy luong (VND)" << '\n';
    std::cout << std::string(47, '-') << '\n';
    for (std::map<std::string, ThongKeLoai>::const_iterator it = tk.begin(); it != tk.end(); ++it) {
        std::cout << std::left << std::setw(15) << it->first
                  << std::right << std::setw(10) << it->second.soLuong
                  << std::fixed << std::setprecision(0)
                  << std::setw(22) << it->second.tongLuong << '\n';
    }
    std::cout << std::string(47, '-') << '\n';
    std::cout << "TONG QUY LUONG TOAN CONG TY (THANG " << thangDangXuLy << "): "
              << std::fixed << std::setprecision(0)
              << ql.tinhTongQuyLuong(thangDangXuLy) << " VND\n";

    const NhanVien* topNV = ql.timLuongCaoNhat(thangDangXuLy);
    if (topNV != nullptr) {
        std::cout << "Nhan vien luong cao nhat Thang " << thangDangXuLy << ": "
                  << topNV->getHoTen() << " (" << topNV->getMaNV()
                  << " - " << topNV->getLoai() << ") - "
                  << std::fixed << std::setprecision(0)
                  << topNV->tinhLuong() << " VND\n";
    } else {
        std::cout << "Chua co nhan vien phat sinh luong trong Thang "
                  << thangDangXuLy << ".\n";
    }
}

int main() {
    std::string fileDuLieu = "data/nhansu_2026.csv";
    std::string fileXuatBaoCao = "data/bang_luong_xuat.csv";
    if (!fileTonTai(fileDuLieu) && fileTonTai("QuanLyNhanSu/data/nhansu_2026.csv")) {
        fileDuLieu = "QuanLyNhanSu/data/nhansu_2026.csv";
        fileXuatBaoCao = "QuanLyNhanSu/data/bang_luong_xuat.csv";
    }

    QuanLyNhanSu ql;
    int soDongLoi = 0;
    if (ql.taiDuLieuCSV(fileDuLieu, soDongLoi)) {
        std::cout << "[OK] Da import " << ql.tongSoBanGhi()
                  << " ban ghi luong cua 12 thang tu '" << fileDuLieu << "'";
        if (soDongLoi > 0) {
            std::cout << " (bo qua " << soDongLoi << " dong loi)";
        }
        std::cout << ".\n";
    } else {
        ql.datDuongDanCSV(fileDuLieu);
        std::cout << "[Canh bao] Chua mo duoc '" << fileDuLieu
                  << "'. He thong se tao file khi co cap nhat moi.\n";
    }

    // Yeu cau nguoi dung chon thang xu ly ngay tu dau (khong mac dinh Thang 12)
    std::cout << "\n==========================================================\n"
              << "   CHON THANG LAM VIEC DE BAT DAU XU LY (THANG 1 - 12)\n"
              << "==========================================================\n";
    int thangDangXuLy = docThang("Nhap thang ban muon xu ly (1-12): ");
    if (!std::cin || thangDangXuLy == 0) {
        return 0;
    }

    int chon = -1;
    do {
        std::cout << "\n==========================================================\n"
                  << "   HE THONG QUAN LY NHAN SU & TINH LUONG\n"
                  << "   [Thang dang xu ly: Thang " << thangDangXuLy
                  << " (" << ql.soLuongNhanVienThang(thangDangXuLy) << " NV)]" << "\n"
                  << ""
                  << "==========================================================\n"
                  << "1. Xem bang luong Thang " << thangDangXuLy << "\n"
                  << "2. Doi sang thang xu ly khac (1 - 12)\n"
                  << "3. Them nhan vien vao Thang " << thangDangXuLy << "\n"
                  << "4. Cham cong / Dieu chinh luong Thang " << thangDangXuLy << "\n"
                  << "5. Xoa nhan vien khoi Thang " << thangDangXuLy << " \n"
                  << "6. Loc danh sach Thang " << thangDangXuLy << "\n"
                  << "7. Thong ke & bao cao quy luong Thang " << thangDangXuLy << "\n"
                  << "8. Xuat bang luong Thang " << thangDangXuLy << " ra CSV (ghi de '" << fileXuatBaoCao << "')\n"
                  << "0. Thoat chuong trinh\n"
                  << "----------------------------------------------------------\n";

        chon = docSoNguyen("Chon chuc nang (0-8): ");
        if (!std::cin) {
            break;
        }

        switch (chon) {
            case 1:
                inBangLuongThang(ql, thangDangXuLy);
                break;
            case 2: {
                int thangMoi = docThang("Nhap thang muon chuyen sang (1-12): ");
                if (std::cin && thangMoi != 0) {
                    thangDangXuLy = thangMoi;
                    std::cout << "  [OK] Da chuyen sang xu ly Thang " << thangDangXuLy << ".\n";
                }
                break;
            }
            case 3:
                menuThemNhanVien(ql, thangDangXuLy);
                break;
            case 4:
                menuCapNhatThang(ql, thangDangXuLy);
                break;
            case 5: {
                std::string ma = docChuoi("Nhap ma nhan vien can xoa trong Thang "
                                          + std::to_string(thangDangXuLy) + ": ");
                if (ql.xoaNhanVien(thangDangXuLy, ma)) {
                    std::cout << "  [OK] Da xoa '" << ma << "' khoi Thang "
                              << thangDangXuLy << " va ghi de '"
                              << ql.getDuongDanCSV() << "'.\n";
                } else {
                    std::cout << "  [Loi] Khong tim thay '" << ma
                              << "' trong Thang " << thangDangXuLy << ".\n";
                }
                break;
            }
            case 6:
                menuLocDanhSach(ql, thangDangXuLy);
                break;
            case 7:
                menuThongKe(ql, thangDangXuLy);
                break;
            case 8:
                if (ql.xuatBangLuongCSV(thangDangXuLy, fileXuatBaoCao)) {
                    std::cout << "  [OK] Da ghi de bang luong Thang " << thangDangXuLy
                              << " vao file '" << fileXuatBaoCao << "'.\n";
                } else {
                    std::cout << "  [Loi] Khong the ghi file '" << fileXuatBaoCao << "'.\n";
                }
                break;
            case 0:
                std::cout << "Tam biet!\n";
                break;
            default:
                std::cout << "  [Loi] Vui long chon tu 0 den 8.\n";
                break;
        }
    } while (chon != 0);

    return 0;
}
