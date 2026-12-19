#include "NVFullTime.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVFullTime::NGAY_CONG_CHUAN;

NVFullTime::NVFullTime(const std::string& maNV,
                       const std::string& hoTen,
                       double luongCoBan,
                       int soNgayCong,
                       double phuCap,
                       double thuong)
    : NhanVien(maNV, hoTen),
      luongCoBan(luongCoBan),
      soNgayCong(soNgayCong),
      phuCap(phuCap),
      thuong(thuong) {
    if (luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban NV Full-time phai > 0.");
    }
    if (soNgayCong < 0 || soNgayCong > 31) {
        throw std::invalid_argument("So ngay cong phai nam trong [0, 31].");
    }
    if (phuCap < 0.0) {
        throw std::invalid_argument("Phu cap khong duoc am.");
    }
    if (thuong < 0.0) {
        throw std::invalid_argument("Thuong khong duoc am.");
    }
}

double NVFullTime::getLuongCoBan() const {
    return luongCoBan;
}

int NVFullTime::getSoNgayCong() const {
    return soNgayCong;
}

double NVFullTime::getPhuCap() const {
    return phuCap;
}

double NVFullTime::getThuong() const {
    return thuong;
}

bool NVFullTime::capNhatLuongCoBan(double luongMoi) {
    if (luongMoi <= 0.0) {
        return false;
    }
    luongCoBan = luongMoi;
    return true;
}

bool NVFullTime::capNhatPhuCap(double phuCapMoi) {
    if (phuCapMoi < 0.0) {
        return false;
    }
    phuCap = phuCapMoi;
    return true;
}

bool NVFullTime::capNhatThuong(double thuongMoi) {
    if (thuongMoi < 0.0) {
        return false;
    }
    thuong = thuongMoi;
    return true;
}

double NVFullTime::tinhLuong() const {
    double luongTheoNgay = luongCoBan * (static_cast<double>(soNgayCong) / NGAY_CONG_CHUAN);
    return luongTheoNgay + phuCap + thuong;
}

std::string NVFullTime::getLoai() const {
    return "Full-time";
}

std::string NVFullTime::moTaChiTiet() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << "LCB: " << luongCoBan
       << " | Ngay cong: " << soNgayCong << "/" << NGAY_CONG_CHUAN
       << " | Phu cap: " << phuCap
       << " | Thuong: " << thuong;
    return os.str();
}

bool NVFullTime::capNhatChamCong(double giaTri) {
    if (std::floor(giaTri) != giaTri || giaTri < 0.0 || giaTri > 31.0) {
        return false;
    }
    soNgayCong = static_cast<int>(giaTri);
    return true;
}

std::string NVFullTime::getDonViChamCong() const {
    return "so ngay cong (so nguyen 0-31)";
}
