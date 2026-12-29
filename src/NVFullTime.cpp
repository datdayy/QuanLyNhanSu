#include "NVFullTime.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVFullTime::NGAY_CONG_CHUAN;

NVFullTime::NVFullTime(int t,
                       const std::string& ma,
                       const std::string& ten,
                       double lcb,
                       int ngayCong,
                       double pc,
                       double mucThuong)
    : NhanVien(t, ma, ten),
      luongCoBan(lcb),
      soNgayCong(ngayCong),
      phuCap(pc),
      thuong(mucThuong) {
    if (!(luongCoBan > 0.0 && luongCoBan <= 1e12)) {
        throw std::invalid_argument("Luong co ban NV Full-time phai > 0.");
    }
    int maxNgay = soNgayToiDaCuaThang(getThang());
    if (soNgayCong < 0 || soNgayCong > maxNgay) {
        throw std::invalid_argument("So ngay cong khong hop le cho thang da chon.");
    }
    if (!(phuCap >= 0.0 && phuCap <= 1e12)) {
        throw std::invalid_argument("Phu cap khong duoc am.");
    }
    if (!(thuong >= 0.0 && thuong <= 1e12)) {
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

bool NVFullTime::capNhatPhuCap(double phuCapMoi) {
    if (!(phuCapMoi >= 0.0 && phuCapMoi <= 1e12)) {
        return false;
    }
    phuCap = phuCapMoi;
    return true;
}

bool NVFullTime::capNhatThuong(double thuongMoi) {
    if (!(thuongMoi >= 0.0 && thuongMoi <= 1e12)) {
        return false;
    }
    thuong = thuongMoi;
    return true;
}

double NVFullTime::tinhLuong() const {
    if (soNgayCong == 0) {
        return 0.0;
    }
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
       << " | Cong: " << soNgayCong << "/" << NGAY_CONG_CHUAN
       << " | PC: " << phuCap
       << " | Thuong: " << thuong;
    return os.str();
}

bool NVFullTime::capNhatChamCong(double giaTri) {
    int ngayNguyen = 0;
    if (!laSoNguyenHopLe(giaTri, 0, soNgayToiDaCuaThang(getThang()), ngayNguyen)) {
        return false;
    }
    soNgayCong = ngayNguyen;
    return true;
}

bool NVFullTime::capNhatMucLuong(double mucMoi) {
    if (!(mucMoi > 0.0 && mucMoi <= 1e12)) {
        return false;
    }
    luongCoBan = mucMoi;
    return true;
}

std::string NVFullTime::getDonViChamCong() const {
    std::ostringstream os;
    os << "so ngay cong thang " << getThang()
       << " (so nguyen 0-" << soNgayToiDaCuaThang(getThang()) << ")";
    return os.str();
}

std::string NVFullTime::xuatDongDuLieuCSV() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << getThang() << "," << getLoai() << ","
       << getMaNV() << "," << getHoTen() << ","
       << luongCoBan << "," << phuCap << "," << thuong << "," << soNgayCong;
    return os.str();
}
