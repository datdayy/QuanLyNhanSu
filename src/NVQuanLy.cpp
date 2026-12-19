#include "NVQuanLy.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVQuanLy::NGAY_CONG_CHUAN;

NVQuanLy::NVQuanLy(const std::string& maNV,
                   const std::string& hoTen,
                   double luongCoBan,
                   int soNgayCong,
                   double heSoChucVu,
                   double phuCapChucVu)
    : NhanVien(maNV, hoTen),
      luongCoBan(luongCoBan),
      soNgayCong(soNgayCong),
      heSoChucVu(heSoChucVu),
      phuCapChucVu(phuCapChucVu) {
    if (luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban Quan ly phai > 0.");
    }
    if (soNgayCong < 0 || soNgayCong > 31) {
        throw std::invalid_argument("So ngay cong phai nam trong [0, 31].");
    }
    if (heSoChucVu < 1.0) {
        throw std::invalid_argument("He so chuc vu phai >= 1.0.");
    }
    if (phuCapChucVu < 0.0) {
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
    if (luongMoi <= 0.0) {
        return false;
    }
    luongCoBan = luongMoi;
    return true;
}

bool NVQuanLy::capNhatHeSoChucVu(double heSoMoi) {
    if (heSoMoi < 1.0) {
        return false;
    }
    heSoChucVu = heSoMoi;
    return true;
}

bool NVQuanLy::capNhatPhuCapChucVu(double phuCapMoi) {
    if (phuCapMoi < 0.0) {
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
    if (std::floor(giaTri) != giaTri || giaTri < 0.0 || giaTri > 31.0) {
        return false;
    }
    soNgayCong = static_cast<int>(giaTri);
    return true;
}

std::string NVQuanLy::getDonViChamCong() const {
    return "so ngay cong (so nguyen 0-31)";
}
