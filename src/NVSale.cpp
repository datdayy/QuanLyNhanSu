#include "NVSale.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVSale::NGAY_CONG_CHUAN;

NVSale::NVSale(const std::string& ma,
               const std::string& ten,
               double lcb,
               int ngayCong,
               double ds,
               double tiLe)
    : NhanVien(ma, ten),
      luongCoBan(lcb),
      soNgayCong(ngayCong),
      doanhSo(ds),
      tiLeHoaHong(tiLe) {
    if (!std::isfinite(luongCoBan) || luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban NV Sale phai > 0.");
    }
    if (soNgayCong < 0 || soNgayCong > 31) {
        throw std::invalid_argument("So ngay cong phai nam trong [0, 31].");
    }
    if (!std::isfinite(doanhSo) || doanhSo < 0.0) {
        throw std::invalid_argument("Doanh so khong duoc am.");
    }
    if (!std::isfinite(tiLeHoaHong) || tiLeHoaHong < 0.0 || tiLeHoaHong > 1.0) {
        throw std::invalid_argument("Ti le hoa hong phai nam trong [0.0, 1.0].");
    }
}

double NVSale::getLuongCoBan() const {
    return luongCoBan;
}

int NVSale::getSoNgayCong() const {
    return soNgayCong;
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

double NVSale::tinhLuong() const {
    double luongCung = luongCoBan * (static_cast<double>(soNgayCong) / NGAY_CONG_CHUAN);
    return luongCung + doanhSo * tiLeHoaHong;
}

std::string NVSale::getLoai() const {
    return "Sale";
}

std::string NVSale::moTaChiTiet() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << "LCB: " << luongCoBan
       << " | Ngay cong: " << soNgayCong << "/" << NGAY_CONG_CHUAN
       << " | Doanh so: " << doanhSo
       << std::setprecision(1) << " | Hoa hong: " << (tiLeHoaHong * 100.0) << "%";
    return os.str();
}

bool NVSale::capNhatChamCong(double giaTri) {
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

std::string NVSale::getDonViChamCong() const {
    return "so ngay cong (so nguyen 0-31)";
}
