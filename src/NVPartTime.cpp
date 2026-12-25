#include "NVPartTime.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

NVPartTime::NVPartTime(const std::string& ma,
                       const std::string& ten,
                       int thang,
                       double gioLam,
                       double donGiaGio)
    : NhanVien(ma, ten),
      luongTheoGio(donGiaGio) {
    for (int i = 0; i < SO_THANG; ++i) {
        soGioLam[i] = 0.0;
    }
    if (!laThangHopLe(thang)) {
        throw std::invalid_argument("Thang phai nam trong [1, 12].");
    }
    double maxGio = static_cast<double>(soNgayToiDaCuaThang(thang) * 24);
    if (!std::isfinite(gioLam) || gioLam < 0.0 || gioLam > maxGio) {
        throw std::invalid_argument("So gio lam khong hop le cho thang da chon.");
    }
    if (!std::isfinite(luongTheoGio) || luongTheoGio <= 0.0) {
        throw std::invalid_argument("Luong theo gio phai > 0.");
    }
    soGioLam[thang - 1] = gioLam;
}

double NVPartTime::getSoGioLam(int thang) const {
    if (!laThangHopLe(thang)) {
        return 0.0;
    }
    return soGioLam[thang - 1];
}

double NVPartTime::getLuongTheoGio() const {
    return luongTheoGio;
}

bool NVPartTime::capNhatLuongTheoGio(double donGiaMoi) {
    if (!std::isfinite(donGiaMoi) || donGiaMoi <= 0.0) {
        return false;
    }
    luongTheoGio = donGiaMoi;
    return true;
}

double NVPartTime::tinhLuong(int thang) const {
    if (!laThangHopLe(thang)) {
        return 0.0;
    }
    return soGioLam[thang - 1] * luongTheoGio;
}

std::string NVPartTime::getLoai() const {
    return "Part-time";
}

std::string NVPartTime::moTaChiTiet(int thang) const {
    if (!laThangHopLe(thang)) {
        return "Thang khong hop le";
    }
    std::ostringstream os;
    os << std::fixed << std::setprecision(1)
       << "So gio T" << thang << ": " << soGioLam[thang - 1]
       << std::setprecision(0)
       << " | Don gia/gio: " << luongTheoGio;
    return os.str();
}

bool NVPartTime::capNhatChamCong(int thang, double giaTri) {
    if (!laThangHopLe(thang) || !std::isfinite(giaTri)) {
        return false;
    }
    double maxGio = static_cast<double>(soNgayToiDaCuaThang(thang) * 24);
    if (giaTri < 0.0 || giaTri > maxGio) {
        return false;
    }
    soGioLam[thang - 1] = giaTri;
    return true;
}

std::string NVPartTime::getDonViChamCong(int thang) const {
    if (!laThangHopLe(thang)) {
        return "thang khong hop le";
    }
    std::ostringstream os;
    os << "so gio lam thang " << thang
       << " (0-" << (soNgayToiDaCuaThang(thang) * 24) << ")";
    return os.str();
}
