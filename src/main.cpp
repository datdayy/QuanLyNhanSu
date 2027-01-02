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

using namespace std;
static string chuyenChuThuong(const string& s) {
    string kq = s;
    for (size_t i = 0; i < kq.length(); i++) {
        if (kq[i] >= 'A' && kq[i] <= 'Z') {
            kq[i] = static_cast<char>(kq[i] + ('a' - 'A'));
        }
    }
    return kq;
}

static int docSoNguyen(const string& loiNhac) {
    string dong;
    while (true) {
        cout << loiNhac;
        if (!getline(cin, dong)) {
            return 0;
        }
        istringstream iss(dong);
        int val = 0;
        char du = '\0';
        if ((iss >> val) && !(iss >> du)) {
            return val;
        }
        cout << "  [Loi] Vui long nhap mot so nguyen hop le (khong kem so le/ky tu la).\n";
    }
}

static double docSoThuc(const string& loiNhac) {
    string dong;
    while (true) {
        cout << loiNhac;
        if (!getline(cin, dong)) {
            return 0.0;
        }
        string chuThuong = chuyenChuThuong(NhanVien::trim(dong));
        if (chuThuong.find("nan") == string::npos &&
            chuThuong.find("inf") == string::npos) {
            istringstream iss(chuThuong);
            double val = 0.0;
            char du = '\0';
            if ((iss >> val) && !(iss >> du)) {
                return val;
            }
        }
        cout << "  [Loi] Vui long nhap mot so thuc hop le.\n";
    }
}

static int docThang(const string& loiNhac) {
    while (true) {
        int thang = docSoNguyen(loiNhac);
        if (!cin) {
            return 0;
        }
        if (NhanVien::laThangHopLe(thang)) {
            return thang;
        }
        cout << "  [Loi] Thang khong hop le. Vui long nhap tu 1 den 12.\n";
    }
}

static string docChuoi(const string& loiNhac) {
    string s;
    cout << loiNhac;
    if (!getline(cin, s)) {
        return "";
    }
    return NhanVien::lamSachChuoiCSV(s);
}

static bool fileTonTai(const string& path) {
    ifstream f(path.c_str());
    return f.is_open();
}

static void inTieuDeBang() {
    cout << left
              << setw(8) << "Ma NV"
              << setw(20) << "Ho va ten"
              << setw(12) << "Loai NV"
              << setw(54) << "Chi tiet tinh luong"
              << right << setw(15) << "Thuc linh (VND)" << '\n';
    cout << string(109, '-') << '\n';
}

static void inMotNhanVien(const NhanVien& nv) {
    cout << left
              << setw(8) << nv.getMaNV()
              << setw(20) << nv.getHoTen()
              << setw(12) << nv.getLoai()
              << setw(54) << nv.moTaChiTiet()
              << right << fixed << setprecision(0)
              << setw(15) << nv.tinhLuong() << '\n';
}

static void inBangLuongThang(const QuanLyNhanSu& ql, int thang) {
    vector<const NhanVien*> ds = ql.layDanhSachTheoThang(thang);
    if (ds.empty()) {
        cout << "Thang " << thang << " hien chua co du lieu nhan vien.\n";
        return;
    }
    cout << "\n>>> BANG LUONG THANG " << thang << " <<<\n";
    inTieuDeBang();
    for (size_t i = 0; i < ds.size(); i++) {
        inMotNhanVien(*ds[i]);
    }
    cout << string(109, '-') << '\n';
    cout << "So nhan vien Thang " << thang << ": " << ds.size()
              << " | Tong quy luong Thang " << thang << ": "
              << fixed << setprecision(0)
              << ql.tinhTongQuyLuong(thang) << " VND\n";
}

static void inKetQuaLoc(const vector<const NhanVien*>& ds, int thang) {
    if (ds.empty()) {
        cout << "Khong tim thay nhan vien phu hop trong Thang " << thang << ".\n";
        return;
    }
    cout << "\n>>> KET QUA LOC (THANG " << thang << ") <<<\n";
    inTieuDeBang();
    for (size_t i = 0; i < ds.size(); i++) {
        inMotNhanVien(*ds[i]);
    }
}

static void menuThemNhanVien(QuanLyNhanSu& ql, int thangDangXuLy) {
    cout << "\n--- THEM NHAN VIEN VAO THANG " << thangDangXuLy << " ---\n"
              << "1. Nhan vien Full-time\n"
              << "2. Nhan vien Part-time\n"
              << "3. Nhan vien Quan ly\n"
              << "4. Nhan vien Sale\n";
    int loai = docSoNguyen("Chon loai (1-4): ");
    if (!cin) {
        return;
    }
    if (loai < 1 || loai > 4) {
        cout << "  [Loi] Lua chon loai khong hop le.\n";
        return;
    }

    string ma = docChuoi("Ma nhan vien: ");
    if (ma.empty()) {
        cout << "  [Tu choi] Ma nhan vien khong duoc de trong!\n";
        return;
    }
    if (ql.tonTaiMaTrongThang(thangDangXuLy, ma)) {
        cout << "  [Tu choi] Ma '" << ma << "' da ton tai trong Thang "
                  << thangDangXuLy << "!\n";
        return;
    }
    string ten = docChuoi("Ho va ten: ");
    if (ten.empty()) {
        cout << "  [Tu choi] Ho va ten khong duoc de trong!\n";
        return;
    }

    try {
        NhanVien* nv = nullptr;
        int maxNgay = NhanVien::soNgayToiDaCuaThang(thangDangXuLy);
        int maxGio = maxNgay * 24;
        ostringstream ossNgay;
        ossNgay << "So ngay cong thang " << thangDangXuLy << " (0-" << maxNgay << "): ";
        ostringstream ossGio;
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
            cout << "  [OK] Da them nhan vien vao Thang " << thangDangXuLy
                      << " va ghi de '" << ql.getDuongDanCSV() << "'.\n";
        } else {
            cout << "  [Tu choi] Khong the them nhan vien (trung ma).\n";
        }
    } catch (const invalid_argument& ex) {
        cout << "  [Tu choi - Du lieu khong hop le] " << ex.what() << '\n';
    }
}

static void menuCapNhatThang(QuanLyNhanSu& ql, int thangDangXuLy) {
    cout << "\n--- CHAM CONG / DIEU CHINH LUONG (THANG " << thangDangXuLy << ") ---\n";
    string ma = docChuoi("Nhap ma nhan vien: ");
    const NhanVien* nv = ql.timTheoMaTrongThang(thangDangXuLy, ma);
    if (nv == nullptr) {
        cout << "  [Loi] Khong tim thay nhan vien '" << ma
                  << "' trong Thang " << thangDangXuLy << ".\n";
        return;
    }

    cout << "Nhan vien: " << nv->getHoTen() << " (" << nv->getLoai() << ")\n"
              << "1. Cap nhat cham cong (" << nv->getDonViChamCong() << ")\n"
              << "2. Dieu chinh muc luong co ban / don gia gio trong Thang " << thangDangXuLy << "\n";
    int loaiCN = docSoNguyen("Chon (1-2): ");
    if (!cin) {
        return;
    }

    if (loaiCN == 1) {
        double giaTri = docSoThuc("Nhap " + nv->getDonViChamCong() + ": ");
        if (!cin) {
            return;
        }
        if (ql.chamCong(thangDangXuLy, ma, giaTri)) {
            cout << "  [OK] Da cap nhat cham cong va ghi de '"
                      << ql.getDuongDanCSV() << "'.\n";
        } else {
            cout << "  [Tu choi] Gia tri cham cong khong hop le!\n";
        }
    } else if (loaiCN == 2) {
        double mucMoi = docSoThuc("Nhap muc luong co ban / don gia gio moi (VND): ");
        if (!cin) {
            return;
        }
        if (ql.dieuChinhMucLuong(thangDangXuLy, ma, mucMoi)) {
            cout << "  [OK] Da cap nhat muc luong Thang " << thangDangXuLy
                      << " va ghi de '" << ql.getDuongDanCSV() << "'.\n";
        } else {
            cout << "  [Tu choi] Muc luong phai > 0!\n";
        }
    } else {
        cout << "  [Loi] Lua chon khong hop le.\n";
    }
}

static void menuLocDanhSach(const QuanLyNhanSu& ql, int thangDangXuLy) {
    cout << "\n--- LOC DANH SACH NHAN VIEN (THANG " << thangDangXuLy << ") ---\n"
              << "1. Loc theo loai nhan vien (Full-time / Part-time / Quan ly / Sale)\n"
              << "2. Loc theo khoang luong trong Thang " << thangDangXuLy << "\n";
    int chon = docSoNguyen("Chon (1-2): ");
    if (!cin) {
        return;
    }

    if (chon == 1) {
        string loai = docChuoi("Nhap loai (Full-time / Part-time / Quan ly / Sale): ");
        inKetQuaLoc(ql.locTheoLoai(thangDangXuLy, loai), thangDangXuLy);
    } else if (chon == 2) {
        double minL = docSoThuc("Luong toi thieu (VND): ");
        double maxL = docSoThuc("Luong toi da (VND): ");
        if (!cin) {
            return;
        }
        if (minL > maxL) {
            cout << "  [Loi] Luong toi thieu khong duoc lon hon luong toi da.\n";
            return;
        }
        inKetQuaLoc(ql.locTheoKhoangLuong(thangDangXuLy, minL, maxL), thangDangXuLy);
    } else {
        cout << "  [Loi] Lua chon khong hop le.\n";
    }
}

static void menuThongKe(const QuanLyNhanSu& ql, int thangDangXuLy) {
    map<string, ThongKeLoai> tk = ql.thongKeTheoLoai(thangDangXuLy);
    if (tk.empty()) {
        cout << "Thang " << thangDangXuLy << " chua co du lieu nhan vien.\n";
        return;
    }

    cout << "\n>>> BAO CAO QUY LUONG THANG " << thangDangXuLy << " <<<\n";
    cout << left << setw(15) << "Loai NV"
              << right << setw(10) << "So luong"
              << setw(22) << "Tong quy luong (VND)" << '\n';
    cout << string(47, '-') << '\n';
    for (map<string, ThongKeLoai>::const_iterator it = tk.begin(); it != tk.end(); ++it) {
        cout << left << setw(15) << it->first
                  << right << setw(10) << it->second.soLuong
                  << fixed << setprecision(0)
                  << setw(22) << it->second.tongLuong << '\n';
    }
    cout << string(47, '-') << '\n';
    cout << "TONG QUY LUONG TOAN CONG TY (THANG " << thangDangXuLy << "): "
              << fixed << setprecision(0)
              << ql.tinhTongQuyLuong(thangDangXuLy) << " VND\n";

    const NhanVien* topNV = ql.timLuongCaoNhat(thangDangXuLy);
    if (topNV != nullptr) {
        cout << "Nhan vien luong cao nhat Thang " << thangDangXuLy << ": "
                  << topNV->getHoTen() << " (" << topNV->getMaNV()
                  << " - " << topNV->getLoai() << ") - "
                  << fixed << setprecision(0)
                  << topNV->tinhLuong() << " VND\n";
    } else {
        cout << "Chua co nhan vien phat sinh luong trong Thang "
                  << thangDangXuLy << ".\n";
    }
}

int main() {
    string fileDuLieu = "data/nhansu_2026.csv";
    string fileXuatBaoCao = "data/bang_luong_xuat.csv";
    if (!fileTonTai(fileDuLieu) && fileTonTai("QuanLyNhanSu/data/nhansu_2026.csv")) {
        fileDuLieu = "QuanLyNhanSu/data/nhansu_2026.csv";
        fileXuatBaoCao = "QuanLyNhanSu/data/bang_luong_xuat.csv";
    }

    QuanLyNhanSu ql;
    int soDongLoi = 0;
    if (ql.taiDuLieuCSV(fileDuLieu, soDongLoi)) {
        cout << "[OK] Da import " << ql.tongSoBanGhi()
                  << " ban ghi luong cua 12 thang tu '" << fileDuLieu << "'";
        if (soDongLoi > 0) {
            cout << " (bo qua " << soDongLoi << " dong loi)";
        }
        cout << ".\n";
    } else {
        ql.datDuongDanCSV(fileDuLieu);
        cout << "[Canh bao] Chua mo duoc '" << fileDuLieu
                  << "'. He thong se tao file khi co cap nhat moi.\n";
    }

    // Yeu cau nguoi dung chon thang xu ly ngay tu dau (khong mac dinh Thang 12)
    cout << "\n==========================================================\n"
              << "   CHON THANG LAM VIEC DE BAT DAU XU LY (THANG 1 - 12)\n"
              << "==========================================================\n";
    int thangDangXuLy = docThang("Nhap thang ban muon xu ly (1-12): ");
    if (!cin || thangDangXuLy == 0) {
        return 0;
    }

    int chon = -1;
    do {
        cout << "\n==========================================================\n"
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
        if (!cin) {
            break;
        }

        switch (chon) {
            case 1:
                inBangLuongThang(ql, thangDangXuLy);
                break;
            case 2: {
                int thangMoi = docThang("Nhap thang muon chuyen sang (1-12): ");
                if (cin && thangMoi != 0) {
                    thangDangXuLy = thangMoi;
                    cout << "  [OK] Da chuyen sang xu ly Thang " << thangDangXuLy << ".\n";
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
                string ma = docChuoi("Nhap ma nhan vien can xoa trong Thang "
                                          + to_string(thangDangXuLy) + ": ");
                if (ql.xoaNhanVien(thangDangXuLy, ma)) {
                    cout << "  [OK] Da xoa '" << ma << "' khoi Thang "
                              << thangDangXuLy << " va ghi de '"
                              << ql.getDuongDanCSV() << "'.\n";
                } else {
                    cout << "  [Loi] Khong tim thay '" << ma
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
                    cout << "  [OK] Da ghi de bang luong Thang " << thangDangXuLy
                              << " vao file '" << fileXuatBaoCao << "'.\n";
                } else {
                    cout << "  [Loi] Khong the ghi file '" << fileXuatBaoCao << "'.\n";
                }
                break;
            case 0:
                cout << "Tam biet!\n";
                break;
            default:
                cout << "  [Loi] Vui long chon tu 0 den 8.\n";
                break;
        }
    } while (chon != 0);

    return 0;
}
