#include "NVFullTime.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVFullTime::NGAY_CONG_CHUAN;

NVFullTime::NVFullTime(const std::string& ma,
                       const std::string& ten,
                       double lcb,
                       int thang,
                       int ngayCong,
                       double pc,
                       double mucThuong)
    : NhanVien(ma, ten),
      luongCoBan(lcb),
      phuCap(pc),
      thuong(mucThuong) {
    for (int i = 0; i < SO_THANG; ++i) {
        soNgayCong[i] = 0;
    }
    if (!laThangHopLe(thang)) {
        throw std::invalid_argument("Thang phai nam trong [1, 12].");
    }
    if (!std::isfinite(luongCoBan) || luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban NV Full-time phai > 0.");
    }
    int maxNgay = soNgayToiDaCuaThang(thang);
    if (ngayCong < 0 || ngayCong > maxNgay) {
        throw std::invalid_argument("So ngay cong khong hop le cho thang da chon.");
    }
    if (!std::isfinite(phuCap) || phuCap < 0.0) {
        throw std::invalid_argument("Phu cap khong duoc am.");
    }
    if (!std::isfinite(thuong) || thuong < 0.0) {
        throw std::invalid_argument("Thuong khong duoc am.");
    }
    soNgayCong[thang - 1] = ngayCong;
}

double NVFullTime::getLuongCoBan() const {
    return luongCoBan;
}

int NVFullTime::getSoNgayCong(int thang) const {
    if (!laThangHopLe(thang)) {
        return 0;
    }
    return soNgayCong[thang - 1];
}

double NVFullTime::getPhuCap() const {
    return phuCap;
}

double NVFullTime::getThuong() const {
    return thuong;
}

bool NVFullTime::capNhatLuongCoBan(double luongMoi) {
    if (!std::isfinite(luongMoi) || luongMoi <= 0.0) {
        return false;
    }
    luongCoBan = luongMoi;
    return true;
}

bool NVFullTime::capNhatPhuCap(double phuCapMoi) {
    if (!std::isfinite(phuCapMoi) || phuCapMoi < 0.0) {
        return false;
    }
    phuCap = phuCapMoi;
    return true;
}

bool NVFullTime::capNhatThuong(double thuongMoi) {
    if (!std::isfinite(thuongMoi) || thuongMoi < 0.0) {
        return false;
    }
    thuong = thuongMoi;
    return true;
}

double NVFullTime::tinhLuong(int thang) const {
    if (!laThangHopLe(thang) || soNgayCong[thang - 1] == 0) {
        return 0.0;
    }
    double luongTheoNgay = luongCoBan * (static_cast<double>(soNgayCong[thang - 1]) / NGAY_CONG_CHUAN);
    return luongTheoNgay + phuCap + thuong;
}

std::string NVFullTime::getLoai() const {
    return "Full-time";
}

std::string NVFullTime::moTaChiTiet(int thang) const {
    if (!laThangHopLe(thang)) {
        return "Thang khong hop le";
    }
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << "LCB: " << luongCoBan
       << " | Ngay cong T" << thang << ": " << soNgayCong[thang - 1] << "/" << NGAY_CONG_CHUAN
       << " | PC: " << phuCap
       << " | Thuong: " << thuong;
    return os.str();
}

bool NVFullTime::capNhatChamCong(int thang, double giaTri) {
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

std::string NVFullTime::getDonViChamCong(int thang) const {
    if (!laThangHopLe(thang)) {
        return "thang khong hop le";
    }
    std::ostringstream os;
    os << "so ngay cong thang " << thang
       << " (so nguyen 0-" << soNgayToiDaCuaThang(thang) << ")";
    return os.str();
}
