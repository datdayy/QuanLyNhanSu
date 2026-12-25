#include "NVPartTime.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVPartTime::GIO_LAM_TOI_DA;

NVPartTime::NVPartTime(const std::string& ma,
                       const std::string& ten,
                       double gioLam,
                       double donGiaGio)
    : NhanVien(ma, ten),
      soGioLam(gioLam),
      luongTheoGio(donGiaGio) {
    if (!std::isfinite(soGioLam) || soGioLam < 0.0 ||
        soGioLam > static_cast<double>(GIO_LAM_TOI_DA)) {
        throw std::invalid_argument("So gio lam phai nam trong [0, 744].");
    }
    if (!std::isfinite(luongTheoGio) || luongTheoGio <= 0.0) {
        throw std::invalid_argument("Luong theo gio phai > 0.");
    }
}

double NVPartTime::getSoGioLam() const {
    return soGioLam;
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

double NVPartTime::tinhLuong() const {
    return soGioLam * luongTheoGio;
}

std::string NVPartTime::getLoai() const {
    return "Part-time";
}

std::string NVPartTime::moTaChiTiet() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(1)
       << "So gio: " << soGioLam
       << std::setprecision(0)
       << " | Don gia/gio: " << luongTheoGio;
    return os.str();
}

bool NVPartTime::capNhatChamCong(double giaTri) {
    if (!std::isfinite(giaTri) || giaTri < 0.0 ||
        giaTri > static_cast<double>(GIO_LAM_TOI_DA)) {
        return false;
    }
    soGioLam = giaTri;
    return true;
}

std::string NVPartTime::getDonViChamCong() const {
    return "so gio lam (0-744)";
}
