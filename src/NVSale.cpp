#include "NVSale.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVSale::NGAY_CONG_CHUAN;

NVSale::NVSale(const std::string& ma,
               const std::string& ten,
               double lcb,
               int thang,
               int ngayCong,
               double ds,
               double tiLe)
    : NhanVien(ma, ten),
      luongCoBan(lcb),
      doanhSo(ds),
      tiLeHoaHong(tiLe) {
    for (int i = 0; i < SO_THANG; ++i) {
        soNgayCong[i] = 0;
    }
    if (!laThangHopLe(thang)) {
        throw std::invalid_argument("Thang phai nam trong [1, 12].");
    }
    if (!std::isfinite(luongCoBan) || luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban NV Sale phai > 0.");
    }
    int maxNgay = soNgayToiDaCuaThang(thang);
    if (ngayCong < 0 || ngayCong > maxNgay) {
        throw std::invalid_argument("So ngay cong khong hop le cho thang da chon.");
    }
    if (!std::isfinite(doanhSo) || doanhSo < 0.0) {
        throw std::invalid_argument("Doanh so khong duoc am.");
    }
    if (!std::isfinite(tiLeHoaHong) || tiLeHoaHong < 0.0 || tiLeHoaHong > 1.0) {
        throw std::invalid_argument("Ti le hoa hong phai nam trong [0.0, 1.0].");
    }
    soNgayCong[thang - 1] = ngayCong;
}

double NVSale::getLuongCoBan() const {
    return luongCoBan;
}

int NVSale::getSoNgayCong(int thang) const {
    if (!laThangHopLe(thang)) {
        return 0;
    }
    return soNgayCong[thang - 1];
}

double NVSale::getDoanhSo() const {
    return doanhSo;
}

double NVSale::getTiLeHoaHong() const {
    return tiLeHoaHong;
}

bool NVSale::capNhatLuongCoBan(double luongMoi) {
    if (!std::isfinite(luongMoi) || luongMoi <= 0.0) {
        return false;
    }
    luongCoBan = luongMoi;
    return true;
}

bool NVSale::capNhatDoanhSo(double doanhSoMoi) {
    if (!std::isfinite(doanhSoMoi) || doanhSoMoi < 0.0) {
        return false;
    }
    doanhSo = doanhSoMoi;
    return true;
}

bool NVSale::capNhatTiLeHoaHong(double tiLeMoi) {
    if (!std::isfinite(tiLeMoi) || tiLeMoi < 0.0 || tiLeMoi > 1.0) {
        return false;
    }
    tiLeHoaHong = tiLeMoi;
    return true;
}

double NVSale::tinhLuong(int thang) const {
    if (!laThangHopLe(thang) || soNgayCong[thang - 1] == 0) {
        return 0.0;
    }
    double luongCung = luongCoBan * (static_cast<double>(soNgayCong[thang - 1]) / NGAY_CONG_CHUAN);
    return luongCung + doanhSo * tiLeHoaHong;
}

std::string NVSale::getLoai() const {
    return "Sale";
}

std::string NVSale::moTaChiTiet(int thang) const {
    if (!laThangHopLe(thang)) {
        return "Thang khong hop le";
    }
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << "LCB: " << luongCoBan
       << " | Ngay cong T" << thang << ": " << soNgayCong[thang - 1] << "/" << NGAY_CONG_CHUAN
       << " | DS: " << doanhSo
       << std::setprecision(1) << " | HH: " << (tiLeHoaHong * 100.0) << "%";
    return os.str();
}

bool NVSale::capNhatChamCong(int thang, double giaTri) {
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

std::string NVSale::getDonViChamCong(int thang) const {
    if (!laThangHopLe(thang)) {
        return "thang khong hop le";
    }
    std::ostringstream os;
    os << "so ngay cong thang " << thang
       << " (so nguyen 0-" << soNgayToiDaCuaThang(thang) << ")";
    return os.str();
}
