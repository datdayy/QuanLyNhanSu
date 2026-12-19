#include "NVQuanLy.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVQuanLy::NGAY_CONG_CHUAN;

NVQuanLy::NVQuanLy(const std::string& ma,
                   const std::string& ten,
                   double lcb,
                   int ngayCong,
                   double heSo,
                   double pcChucVu)
    : NhanVien(ma, ten),
      luongCoBan(lcb),
      soNgayCong(ngayCong),
      heSoChucVu(heSo),
      phuCapChucVu(pcChucVu) {
    if (!std::isfinite(luongCoBan) || luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban Quan ly phai > 0.");
    }
    if (soNgayCong < 0 || soNgayCong > 31) {
        throw std::invalid_argument("So ngay cong phai nam trong [0, 31].");
    }
    if (!std::isfinite(heSoChucVu) || heSoChucVu < 1.0) {
        throw std::invalid_argument("He so chuc vu phai >= 1.0.");
    }
    if (!std::isfinite(phuCapChucVu) || phuCapChucVu < 0.0) {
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

double NVQuanLy::tinhLuong() const {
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
       << " | Ngay cong: " << soNgayCong << "/" << NGAY_CONG_CHUAN
       << std::setprecision(2) << " | He so: " << heSoChucVu
       << std::setprecision(0) << " | PC chuc vu: " << phuCapChucVu;
    return os.str();
}

bool NVQuanLy::capNhatChamCong(double giaTri) {
    if (!std::isfinite(giaTri) || giaTri < 0.0 || giaTri > 31.0) {
        return false;
    }
    int ngayNguyen = static_cast<int>(giaTri);
    if (std::fabs(giaTri - static_cast<double>(ngayNguyen)) > 1e-9) {
        return false;
    }
    soNgayCong = ngayNguyen;
    return true;
}

std::string NVQuanLy::getDonViChamCong() const {
    return "so ngay cong (so nguyen 0-31)";
}
