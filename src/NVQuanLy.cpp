#include "NVQuanLy.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVQuanLy::NGAY_CONG_CHUAN;

NVQuanLy::NVQuanLy(int t,
                   const std::string& ma,
                   const std::string& ten,
                   double lcb,
                   int ngayCong,
                   double heSo,
                   double pcChucVu)
    : NhanVien(t, ma, ten),
      luongCoBan(lcb),
      soNgayCong(ngayCong),
      heSoChucVu(heSo),
      phuCapChucVu(pcChucVu) {
    if (!(luongCoBan > 0.0 && luongCoBan <= 1e12)) {
        throw std::invalid_argument("Luong co ban Quan ly phai > 0.");
    }
    int maxNgay = soNgayToiDaCuaThang(getThang());
    if (soNgayCong < 0 || soNgayCong > maxNgay) {
        throw std::invalid_argument("So ngay cong khong hop le cho thang da chon.");
    }
    if (!(heSoChucVu >= 1.0 && heSoChucVu <= 100.0)) {
        throw std::invalid_argument("He so chuc vu phai >= 1.0.");
    }
    if (!(phuCapChucVu >= 0.0 && phuCapChucVu <= 1e12)) {
        throw std::invalid_argument("Phu cap chuc vu khong duoc am.");
    }
}

double NVQuanLy::getLuongCoBan() const {
    return luongCoBan;
}

int NVQuanLy::getSoNgayCong() const {
    return soNgayCong;
}

double NVQuanLy::getHeSoChucVu() const {
    return heSoChucVu;
}

double NVQuanLy::getPhuCapChucVu() const {
    return phuCapChucVu;
}

bool NVQuanLy::capNhatHeSoChucVu(double heSoMoi) {
    if (!(heSoMoi >= 1.0 && heSoMoi <= 100.0)) {
        return false;
    }
    heSoChucVu = heSoMoi;
    return true;
}

bool NVQuanLy::capNhatPhuCapChucVu(double phuCapMoi) {
    if (!(phuCapMoi >= 0.0 && phuCapMoi <= 1e12)) {
        return false;
    }
    phuCapChucVu = phuCapMoi;
    return true;
}

double NVQuanLy::tinhLuong() const {
    if (soNgayCong == 0) {
        return 0.0;
    }
    double tyLeCong = static_cast<double>(soNgayCong) / NGAY_CONG_CHUAN;
    return luongCoBan * heSoChucVu * tyLeCong + phuCapChucVu;
}

std::string NVQuanLy::getLoai() const {
    return "Quan ly";
}

std::string NVQuanLy::moTaChiTiet() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << "LCB: " << luongCoBan
       << " | Cong: " << soNgayCong << "/" << NGAY_CONG_CHUAN
       << std::setprecision(2) << " | HS: " << heSoChucVu
       << std::setprecision(0) << " | PCCV: " << phuCapChucVu;
    return os.str();
}

bool NVQuanLy::capNhatChamCong(double giaTri) {
    int ngayNguyen = 0;
    if (!laSoNguyenHopLe(giaTri, 0, soNgayToiDaCuaThang(getThang()), ngayNguyen)) {
        return false;
    }
    soNgayCong = ngayNguyen;
    return true;
}

bool NVQuanLy::capNhatMucLuong(double mucMoi) {
    if (!(mucMoi > 0.0 && mucMoi <= 1e12)) {
        return false;
    }
    luongCoBan = mucMoi;
    return true;
}

std::string NVQuanLy::getDonViChamCong() const {
    std::ostringstream os;
    os << "so ngay cong thang " << getThang()
       << " (so nguyen 0-" << soNgayToiDaCuaThang(getThang()) << ")";
    return os.str();
}

std::string NVQuanLy::xuatDongDuLieuCSV() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << getThang() << "," << getLoai() << ","
       << getMaNV() << "," << getHoTen() << ","
       << luongCoBan << ","
       << std::setprecision(2) << heSoChucVu << ","
       << std::setprecision(0) << phuCapChucVu << "," << soNgayCong;
    return os.str();
}
