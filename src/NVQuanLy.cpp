#include "NVQuanLy.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVQuanLy::NGAY_CONG_CHUAN;

NVQuanLy::NVQuanLy(const std::string& ma,
                   const std::string& ten,
                   double lcb,
                   int thang,
                   int ngayCong,
                   double heSo,
                   double pcChucVu)
    : NhanVien(ma, ten),
      luongCoBan(lcb),
      heSoChucVu(heSo),
      phuCapChucVu(pcChucVu) {
    for (int i = 0; i < SO_THANG; ++i) {
        soNgayCong[i] = 0;
    }
    if (!laThangHopLe(thang)) {
        throw std::invalid_argument("Thang phai nam trong [1, 12].");
    }
    if (!std::isfinite(luongCoBan) || luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban Quan ly phai > 0.");
    }
    int maxNgay = soNgayToiDaCuaThang(thang);
    if (ngayCong < 0 || ngayCong > maxNgay) {
        throw std::invalid_argument("So ngay cong khong hop le cho thang da chon.");
    }
    if (!std::isfinite(heSoChucVu) || heSoChucVu < 1.0) {
        throw std::invalid_argument("He so chuc vu phai >= 1.0.");
    }
    if (!std::isfinite(phuCapChucVu) || phuCapChucVu < 0.0) {
        throw std::invalid_argument("Phu cap chuc vu khong duoc am.");
    }
    soNgayCong[thang - 1] = ngayCong;
}

double NVQuanLy::getLuongCoBan() const {
    return luongCoBan;
}

int NVQuanLy::getSoNgayCong(int thang) const {
    if (!laThangHopLe(thang)) {
        return 0;
    }
    return soNgayCong[thang - 1];
}

double NVQuanLy::getHeSoChucVu() const {
    return heSoChucVu;
}

double NVQuanLy::getPhuCapChucVu() const {
    return phuCapChucVu;
}

bool NVQuanLy::capNhatLuongCoBan(double luongMoi) {
    if (!std::isfinite(luongMoi) || luongMoi <= 0.0) {
        return false;
    }
    luongCoBan = luongMoi;
    return true;
}

bool NVQuanLy::capNhatHeSoChucVu(double heSoMoi) {
    if (!std::isfinite(heSoMoi) || heSoMoi < 1.0) {
        return false;
    }
    heSoChucVu = heSoMoi;
    return true;
}

bool NVQuanLy::capNhatPhuCapChucVu(double phuCapMoi) {
    if (!std::isfinite(phuCapMoi) || phuCapMoi < 0.0) {
        return false;
    }
    phuCapChucVu = phuCapMoi;
    return true;
}

double NVQuanLy::tinhLuong(int thang) const {
    if (!laThangHopLe(thang) || soNgayCong[thang - 1] == 0) {
        return 0.0;
    }
    double tyLeCong = static_cast<double>(soNgayCong[thang - 1]) / NGAY_CONG_CHUAN;
    return luongCoBan * heSoChucVu * tyLeCong + phuCapChucVu;
}

std::string NVQuanLy::getLoai() const {
    return "Quan ly";
}

std::string NVQuanLy::moTaChiTiet(int thang) const {
    if (!laThangHopLe(thang)) {
        return "Thang khong hop le";
    }
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << "LCB: " << luongCoBan
       << " | Ngay cong T" << thang << ": " << soNgayCong[thang - 1] << "/" << NGAY_CONG_CHUAN
       << std::setprecision(2) << " | HS: " << heSoChucVu
       << std::setprecision(0) << " | PCCV: " << phuCapChucVu;
    return os.str();
}

bool NVQuanLy::capNhatChamCong(int thang, double giaTri) {
    if (!laThangHopLe(thang) || !std::isfinite(giaTri)) {
        return false;
    }
    int maxNgay = soNgayToiDaCuaThang(thang);
    if (giaTri < 0.0 || giaTri > static_cast<double>(maxNgay)) {
        return false;
    }
    int ngayNguyen = static_cast<int>(giaTri);
    if (std::fabs(giaTri - static_cast<double>(ngayNguyen)) > 1e-9) {
        return false;
    }
    soNgayCong[thang - 1] = ngayNguyen;
    return true;
}

std::string NVQuanLy::getDonViChamCong(int thang) const {
    if (!laThangHopLe(thang)) {
        return "thang khong hop le";
    }
    std::ostringstream os;
    os << "so ngay cong thang " << thang
       << " (so nguyen 0-" << soNgayToiDaCuaThang(thang) << ")";
    return os.str();
}
