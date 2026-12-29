#include "NVPartTime.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

NVPartTime::NVPartTime(int t,
                       const std::string& ma,
                       const std::string& ten,
                       double gioLam,
                       double donGiaGio)
    : NhanVien(t, ma, ten),
      soGioLam(gioLam),
      luongTheoGio(donGiaGio) {
    double maxGio = static_cast<double>(soNgayToiDaCuaThang(getThang()) * 24);
    if (!(soGioLam >= 0.0 && soGioLam <= maxGio)) {
        throw std::invalid_argument("So gio lam khong hop le cho thang da chon.");
    }
    if (!(luongTheoGio > 0.0 && luongTheoGio <= 1e12)) {
        throw std::invalid_argument("Luong theo gio phai > 0.");
    }
}

double NVPartTime::getSoGioLam() const {
    return soGioLam;
}

double NVPartTime::getLuongTheoGio() const {
    return luongTheoGio;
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
    double maxGio = static_cast<double>(soNgayToiDaCuaThang(getThang()) * 24);
    if (!(giaTri >= 0.0 && giaTri <= maxGio)) {
        return false;
    }
    soGioLam = giaTri;
    return true;
}

bool NVPartTime::capNhatMucLuong(double mucMoi) {
    if (!(mucMoi > 0.0 && mucMoi <= 1e12)) {
        return false;
    }
    luongTheoGio = mucMoi;
    return true;
}

std::string NVPartTime::getDonViChamCong() const {
    std::ostringstream os;
    os << "so gio lam thang " << getThang()
       << " (0-" << (soNgayToiDaCuaThang(getThang()) * 24) << ")";
    return os.str();
}

std::string NVPartTime::xuatDongDuLieuCSV() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << getThang() << "," << getLoai() << ","
       << getMaNV() << "," << getHoTen() << ","
       << luongTheoGio << ",0,0,"
       << std::setprecision(1) << soGioLam;
    return os.str();
}
