#include "QuanLyNhanSu.h"

#include "NVFullTime.h"
#include "NVPartTime.h"
#include "NVQuanLy.h"
#include "NVSale.h"

#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>

namespace {

std::string escapeCSV(const std::string& s) {
    std::string out = "\"";
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '"') {
            out += "\"\"";
        } else {
            out += s[i];
        }
    }
    out += "\"";
    return out;
}

} // namespace

QuanLyNhanSu::~QuanLyNhanSu() {
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        delete dsNV[i]; // Goi dung destructor lop con nho virtual ~NhanVien()
    }
    dsNV.clear();
}

std::string QuanLyNhanSu::toLowerASCII(const std::string& s) {
    std::string out = s;
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
    }
    return out;
}

bool QuanLyNhanSu::tonTaiMa(const std::string& maNV) const {
    return timTheoMa(maNV) != nullptr;
}

bool QuanLyNhanSu::themNhanVien(NhanVien* nv) {
    if (nv == nullptr) {
        return false;
    }
    if (tonTaiMa(nv->getMaNV())) {
        delete nv; // Giai phong con tro bi tu choi de khong ro ri bo nho
        return false; // Chan trung ma nhan vien (YC1)
    }
    dsNV.push_back(nv);
    return true;
}

bool QuanLyNhanSu::xoaNhanVien(const std::string& maNV) {
    std::string maXoa = NhanVien::trim(maNV);
    for (std::vector<NhanVien*>::iterator it = dsNV.begin(); it != dsNV.end(); ++it) {
        if ((*it)->getMaNV() == maXoa) {
            delete *it; // Giai phong vung nho truoc khi xoa con tro khoi vector
            dsNV.erase(it);
            return true;
        }
    }
    return false;
}

bool QuanLyNhanSu::chamCong(const std::string& maNV, int thang, double giaTri) {
    if (!NhanVien::laThangHopLe(thang)) {
        return false;
    }
    NhanVien* nv = timTheoMaMutable(maNV);
    if (nv == nullptr) {
        return false;
    }
    return nv->capNhatChamCong(thang, giaTri); // Da hinh thuc chat, khong dung dynamic_cast
}

std::size_t QuanLyNhanSu::soLuongNhanVien() const {
    return dsNV.size();
}

const std::vector<NhanVien*>& QuanLyNhanSu::getDanhSach() const {
    return dsNV;
}

const NhanVien* QuanLyNhanSu::timTheoMa(const std::string& maNV) const {
    std::string maTim = NhanVien::trim(maNV);
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        if (dsNV[i]->getMaNV() == maTim) {
            return dsNV[i];
        }
    }
    return nullptr;
}

NhanVien* QuanLyNhanSu::timTheoMaMutable(const std::string& maNV) {
    std::string maTim = NhanVien::trim(maNV);
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        if (dsNV[i]->getMaNV() == maTim) {
            return dsNV[i];
        }
    }
    return nullptr;
}

std::vector<const NhanVien*> QuanLyNhanSu::locTheoLoai(const std::string& loai) const {
    std::vector<const NhanVien*> ketQua;
    std::string target = toLowerASCII(NhanVien::trim(loai));
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        if (toLowerASCII(dsNV[i]->getLoai()) == target) {
            ketQua.push_back(dsNV[i]);
        }
    }
    return ketQua;
}

std::vector<const NhanVien*> QuanLyNhanSu::locTheoKhoangLuong(int thang,
                                                              double minLuong,
                                                              double maxLuong) const {
    std::vector<const NhanVien*> ketQua;
    if (!NhanVien::laThangHopLe(thang) || !std::isfinite(minLuong) ||
        !std::isfinite(maxLuong) || minLuong > maxLuong) {
        return ketQua;
    }
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        double luong = dsNV[i]->tinhLuong(thang); // Goi da hinh theo thang
        if (luong >= minLuong && luong <= maxLuong) {
            ketQua.push_back(dsNV[i]);
        }
    }
    return ketQua;
}

double QuanLyNhanSu::tinhTongQuyLuong(int thang) const {
    if (!NhanVien::laThangHopLe(thang)) {
        return 0.0;
    }
    double tong = 0.0;
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        tong += dsNV[i]->tinhLuong(thang); // Da hinh thuc chat (YC3), khong dung if/switch
    }
    return tong;
}

const NhanVien* QuanLyNhanSu::timLuongCaoNhat(int thang) const {
    if (!NhanVien::laThangHopLe(thang) || dsNV.empty()) {
        return nullptr;
    }
    const NhanVien* maxNV = nullptr;
    double maxLuong = 0.0;
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        double luong = dsNV[i]->tinhLuong(thang);
        if (luong > maxLuong) {
            maxLuong = luong;
            maxNV = dsNV[i];
        }
    }
    return maxNV;
}

std::map<std::string, ThongKeLoai> QuanLyNhanSu::thongKeTheoLoai(int thang) const {
    std::map<std::string, ThongKeLoai> thongKe;
    if (!NhanVien::laThangHopLe(thang)) {
        return thongKe;
    }
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        ThongKeLoai& entry = thongKe[dsNV[i]->getLoai()];
        entry.soLuong += 1;
        entry.tongLuong += dsNV[i]->tinhLuong(thang);
    }
    return thongKe;
}

bool QuanLyNhanSu::xuatBangLuongCSV(int thang, const std::string& duongDan) const {
    if (!NhanVien::laThangHopLe(thang)) {
        return false;
    }
    std::string path = NhanVien::trim(duongDan);
    if (path.empty()) {
        return false;
    }
    std::ofstream file(path.c_str());
    if (!file.is_open()) {
        return false;
    }
    file << "Thang,MaNV,HoTen,LoaiNV,ChiTiet,ThucLinh\n";
    file << std::fixed << std::setprecision(0);
    for (std::size_t i = 0; i < dsNV.size(); ++i) {
        file << thang << ","
             << escapeCSV(dsNV[i]->getMaNV()) << ","
             << escapeCSV(dsNV[i]->getHoTen()) << ","
             << escapeCSV(dsNV[i]->getLoai()) << ","
             << escapeCSV(dsNV[i]->moTaChiTiet(thang)) << ","
             << dsNV[i]->tinhLuong(thang) << "\n";
    }
    return file.good();
}

void QuanLyNhanSu::khoiTaoDuLieuMau() {
    // Khoi tao 8 nhan vien mau voi du lieu cham cong Thang 1
    themNhanVien(new NVFullTime("FT01", "Nguyen Van An", 11000000, 1, 22, 1500000, 1000000));
    themNhanVien(new NVFullTime("FT02", "Tran Thi Binh", 13200000, 1, 20, 1200000, 500000));
    themNhanVien(new NVPartTime("PT01", "Le Minh Chau", 1, 80.0, 50000));
    themNhanVien(new NVPartTime("PT02", "Pham Quoc Dung", 1, 65.5, 60000));
    themNhanVien(new NVQuanLy("QL01", "Vo Hoang Em", 16500000, 1, 22, 1.5, 4000000));
    themNhanVien(new NVQuanLy("QL02", "Dang Thu Giang", 15400000, 1, 21, 1.3, 3000000));
    themNhanVien(new NVSale("SL01", "Bui Gia Huy", 8800000, 1, 22, 120000000, 0.05));
    themNhanVien(new NVSale("SL02", "Do Ngoc Khanh", 8800000, 1, 20, 85000000, 0.04));

    // Cham cong mau Thang 2 (QL02 co ngay cong cao hon -> top luong khac Thang 1)
    chamCong("FT01", 2, 18);
    chamCong("FT02", 2, 20);
    chamCong("PT01", 2, 95.0);
    chamCong("PT02", 2, 48.0);
    chamCong("QL01", 2, 15);
    chamCong("QL02", 2, 26);
    chamCong("SL01", 2, 19);
    chamCong("SL02", 2, 22);

    // Cham cong mau Thang 3
    chamCong("FT01", 3, 24);
    chamCong("FT02", 3, 22);
    chamCong("PT01", 3, 72.5);
    chamCong("PT02", 3, 88.0);
    chamCong("QL01", 3, 22);
    chamCong("QL02", 3, 22);
    chamCong("SL01", 3, 23);
    chamCong("SL02", 3, 21);
}
