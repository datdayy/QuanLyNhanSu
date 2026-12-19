#include "NVFullTime.h"
#include "NVPartTime.h"
#include "NVQuanLy.h"
#include "NVSale.h"
#include "QuanLyNhanSu.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

int docSoNguyen(const std::string& loiNhac) {
    std::string line;
    while (true) {
        std::cout << loiNhac;
        if (!std::getline(std::cin, line)) {
            return 0; // Ket thuc luong nhap (EOF) an toan
        }
        std::istringstream iss(line);
        int val = 0;
        char extra = '\0';
        if ((iss >> val) && !(iss >> extra)) {
            return val;
        }
        std::cout << "  [Loi] Vui long nhap mot so nguyen hop le (khong kem so le/ky tu la).\n";
    }
}

double docSoThuc(const std::string& loiNhac) {
    std::string line;
    while (true) {
        std::cout << loiNhac;
        if (!std::getline(std::cin, line)) {
            return 0.0; // Ket thuc luong nhap (EOF) an toan
        }
        std::istringstream iss(line);
        double val = 0.0;
        char extra = '\0';
        if ((iss >> val) && !(iss >> extra) && std::isfinite(val)) {
            return val;
        }
        std::cout << "  [Loi] Vui long nhap mot so thuc huu han hop le.\n";
    }
}

std::string docChuoi(const std::string& loiNhac) {
    std::string s;
    std::cout << loiNhac;
    if (!std::getline(std::cin, s)) {
        return "";
    }
    return NhanVien::trim(s);
}

void inTieuDeBang() {
    std::cout << std::left
              << std::setw(8) << "Ma NV"
              << std::setw(20) << "Ho va ten"
              << std::setw(12) << "Loai NV"
              << std::setw(54) << "Chi tiet tinh luong"
              << std::right << std::setw(15) << "Thuc linh (VND)" << '\n';
    std::cout << std::string(109, '-') << '\n';
}

void inMotNhanVien(const NhanVien& nv) {
    std::cout << std::left
              << std::setw(8) << nv.getMaNV()
              << std::setw(20) << nv.getHoTen()
              << std::setw(12) << nv.getLoai()
              << std::setw(54) << nv.moTaChiTiet()
              << std::right << std::fixed << std::setprecision(0)
              << std::setw(15) << nv.tinhLuong() << '\n';
}

void inDanhSach(const QuanLyNhanSu& ql) {
    const std::vector<NhanVien*>& ds = ql.getDanhSach();
    if (ds.empty()) {
        std::cout << "Danh sach nhan vien dang trong.\n";
        return;
    }
    inTieuDeBang();
    for (const NhanVien* nv : ds) {
        inMotNhanVien(*nv);
    }
    std::cout << std::string(109, '-') << '\n';
    std::cout << "Tong so nhan vien: " << ds.size()
              << " | Tong quy luong: " << std::fixed << std::setprecision(0)
              << ql.tinhTongQuyLuong() << " VND\n";
}

void inKetQuaLoc(const std::vector<const NhanVien*>& ds) {
    if (ds.empty()) {
        std::cout << "Khong tim thay nhan vien phu hop.\n";
        return;
    }
    inTieuDeBang();
    for (const NhanVien* nv : ds) {
        inMotNhanVien(*nv);
    }
}

void menuThemNhanVien(QuanLyNhanSu& ql) {
    std::cout << "\n--- THEM NHAN VIEN MOI ---\n"
              << "1. Nhan vien Full-time\n"
              << "2. Nhan vien Part-time\n"
              << "3. Nhan vien Quan ly\n"
              << "4. Nhan vien Sale\n";
    int loai = docSoNguyen("Chon loai (1-4): ");
    if (loai < 1 || loai > 4) {
        std::cout << "  [Loi] Lua chon loai khong hop le.\n";
        return;
    }

    std::string ma = docChuoi("Ma nhan vien: ");
    if (ma.empty()) {
        std::cout << "  [Tu choi] Ma nhan vien khong duoc de trong!\n";
        return;
    }
    if (ql.tonTaiMa(ma)) {
        std::cout << "  [Tu choi] Ma nhan vien '" << ma << "' da ton tai!\n";
        return;
    }
    std::string ten = docChuoi("Ho va ten: ");
    if (ten.empty()) {
        std::cout << "  [Tu choi] Ho va ten khong duoc de trong!\n";
        return;
    }

    try {
        NhanVien* nv = nullptr;
        if (loai == 1) {
            double lcb = docSoThuc("Luong co ban (VND): ");
            int ngay = docSoNguyen("So ngay cong (0-31): ");
            double pc = docSoThuc("Phu cap (VND): ");
            double thuong = docSoThuc("Thuong (VND): ");
            nv = new NVFullTime(ma, ten, lcb, ngay, pc, thuong);
        } else if (loai == 2) {
            double gio = docSoThuc("So gio lam (0-744): ");
            double donGia = docSoThuc("Luong theo gio (VND): ");
            nv = new NVPartTime(ma, ten, gio, donGia);
        } else if (loai == 3) {
            double lcb = docSoThuc("Luong co ban (VND): ");
            int ngay = docSoNguyen("So ngay cong (0-31): ");
            double heSo = docSoThuc("He so chuc vu (>= 1.0): ");
            double pcCV = docSoThuc("Phu cap chuc vu (VND): ");
            nv = new NVQuanLy(ma, ten, lcb, ngay, heSo, pcCV);
        } else {
            double lcb = docSoThuc("Luong co ban (VND): ");
            int ngay = docSoNguyen("So ngay cong (0-31): ");
            double doanhSo = docSoThuc("Doanh so thang (VND): ");
            double tiLe = docSoThuc("Ti le hoa hong (0.0 - 1.0, VD 0.05 = 5%): ");
            nv = new NVSale(ma, ten, lcb, ngay, doanhSo, tiLe);
        }

        if (ql.themNhanVien(nv)) {
            std::cout << "  [OK] Da them nhan vien thanh cong.\n";
        } else {
            std::cout << "  [Tu choi] Khong the them nhan vien (trung ma).\n";
        }
    } catch (const std::invalid_argument& ex) {
        std::cout << "  [Tu choi - Du lieu khong hop le] " << ex.what() << '\n';
    }
}

void menuChamCong(QuanLyNhanSu& ql) {
    std::cout << "\n--- CHAM CONG NHAN VIEN ---\n";
    std::string ma = docChuoi("Nhap ma nhan vien: ");
    const NhanVien* nv = ql.timTheoMa(ma);
    if (nv == nullptr) {
        std::cout << "  [Loi] Khong tim thay nhan vien co ma '" << ma << "'.\n";
        return;
    }

    std::string prompt = "Nhan vien " + nv->getHoTen() + " (" + nv->getLoai()
                       + ") - Nhap " + nv->getDonViChamCong() + ": ";
    double giaTri = docSoThuc(prompt);
    if (ql.chamCong(ma, giaTri)) {
        std::cout << "  [OK] Da cap nhat cham cong thanh cong.\n";
    } else {
        std::cout << "  [Tu choi] Gia tri cham cong khong hop le (" << nv->getDonViChamCong() << ")!\n";
    }
}

void menuTimKiemLoc(const QuanLyNhanSu& ql) {
    std::cout << "\n--- TIM KIEM & LOC NHAN VIEN ---\n"
              << "1. Tim theo ma nhan vien\n"
              << "2. Tim theo ten nhan vien\n"
              << "3. Loc theo loai nhan vien (Full-time / Part-time / Quan ly / Sale)\n"
              << "4. Loc theo khoang luong\n";
    int chon = docSoNguyen("Chon (1-4): ");

    if (chon == 1) {
        std::string ma = docChuoi("Nhap ma nhan vien: ");
        const NhanVien* nv = ql.timTheoMa(ma);
        if (nv == nullptr) {
            std::cout << "Khong tim thay nhan vien.\n";
        } else {
            inTieuDeBang();
            inMotNhanVien(*nv);
        }
    } else if (chon == 2) {
        std::string ten = docChuoi("Nhap tu khoa ten: ");
        inKetQuaLoc(ql.timTheoTen(ten));
    } else if (chon == 3) {
        std::string loai = docChuoi("Nhap loai (Full-time / Part-time / Quan ly / Sale): ");
        inKetQuaLoc(ql.locTheoLoai(loai));
    } else if (chon == 4) {
        double minL = docSoThuc("Luong toi thieu (VND): ");
        double maxL = docSoThuc("Luong toi da (VND): ");
        inKetQuaLoc(ql.locTheoKhoangLuong(minL, maxL));
    } else {
        std::cout << "  [Loi] Lua chon khong hop le.\n";
    }
}

void menuThongKe(const QuanLyNhanSu& ql) {
    std::cout << "\n--- THONG KE BANG LUONG THANG ---\n";
    std::map<std::string, ThongKeLoai> tk = ql.thongKeTheoLoai();
    if (tk.empty()) {
        std::cout << "Chua co du lieu nhan vien.\n";
        return;
    }

    std::cout << std::left << std::setw(15) << "Loai NV"
              << std::right << std::setw(10) << "So luong"
              << std::setw(20) << "Tong luong (VND)" << '\n';
    std::cout << std::string(45, '-') << '\n';
    for (std::map<std::string, ThongKeLoai>::const_iterator it = tk.begin(); it != tk.end(); ++it) {
        std::cout << std::left << std::setw(15) << it->first
                  << std::right << std::setw(10) << it->second.soLuong
                  << std::fixed << std::setprecision(0)
                  << std::setw(20) << it->second.tongLuong << '\n';
    }
    std::cout << std::string(45, '-') << '\n';
    std::cout << "TONG QUY LUONG TOAN CONG TY: " << std::fixed << std::setprecision(0)
              << ql.tinhTongQuyLuong() << " VND\n";

    const NhanVien* topNV = ql.timLuongCaoNhat();
    if (topNV != nullptr) {
        std::cout << "Nhan vien luong cao nhat: " << topNV->getHoTen()
                  << " (" << topNV->getMaNV() << " - " << topNV->getLoai() << ") - "
                  << std::fixed << std::setprecision(0) << topNV->tinhLuong() << " VND\n";
    }
}

} // namespace

int main() {
    QuanLyNhanSu ql;
    ql.khoiTaoDuLieuMau();

    int chon = -1;
    do {
        std::cout << "\n=============================================\n"
                  << "   HE THONG QUAN LY NHAN SU & TINH LUONG\n"
                  << "=============================================\n"
                  << "1. Hien thi danh sach & bang luong\n"
                  << "2. Them nhan vien moi\n"
                  << "3. Cham cong nhan vien\n"
                  << "4. Xoa nhan vien theo ma\n"
                  << "5. Tim kiem & loc nhan vien\n"
                  << "6. Thong ke quy luong & nhan vien luong cao nhat\n"
                  << "7. Sap xep danh sach theo luong giam dan\n"
                  << "8. Xuat bang luong ra file CSV\n"
                  << "0. Thoat chuong trinh\n"
                  << "---------------------------------------------\n";

        chon = docSoNguyen("Chon chuc nang (0-8): ");
        if (!std::cin) {
            break;
        }

        switch (chon) {
            case 1:
                inDanhSach(ql);
                break;
            case 2:
                menuThemNhanVien(ql);
                break;
            case 3:
                menuChamCong(ql);
                break;
            case 4: {
                std::string ma = docChuoi("Nhap ma nhan vien can xoa: ");
                if (ql.xoaNhanVien(ma)) {
                    std::cout << "  [OK] Da xoa nhan vien '" << ma << "'.\n";
                } else {
                    std::cout << "  [Loi] Khong tim thay nhan vien '" << ma << "'.\n";
                }
                break;
            }
            case 5:
                menuTimKiemLoc(ql);
                break;
            case 6:
                menuThongKe(ql);
                break;
            case 7:
                ql.sapXepTheoLuong(true);
                std::cout << "  [OK] Da sap xep danh sach theo luong giam dan:\n";
                inDanhSach(ql);
                break;
            case 8: {
                std::string path = docChuoi("Nhap ten file CSV (VD: bang_luong.csv): ");
                if (path.empty()) {
                    path = "bang_luong.csv";
                }
                if (ql.xuatBangLuongCSV(path)) {
                    std::cout << "  [OK] Da xuat bang luong ra file '" << path << "'.\n";
                } else {
                    std::cout << "  [Loi] Khong the ghi file '" << path << "'.\n";
                }
                break;
            }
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
