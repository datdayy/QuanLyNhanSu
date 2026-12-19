#include "NVSale.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVSale::NGAY_CONG_CHUAN;

NVSale::NVSale(const std::string& maNV,
               const std::string& hoTen,
               double luongCoBan,
               int soNgayCong,
               double doanhSo,
               double tiLeHoaHong)
    : NhanVien(maNV, hoTen),
      luongCoBan(luongCoBan),
      soNgayCong(soNgayCong),
      doanhSo(doanhSo),
      tiLeHoaHong(tiLeHoaHong) {
    if (luongCoBan <= 0.0) {
        throw std::invalid_argument("Luong co ban NV Sale phai > 0.");
    }
    if (soNgayCong < 0 || soNgayCong > 31) {
        throw std::invalid_argument("So ngay cong phai nam trong [0, 31].");
    }
    if (doanhSo < 0.0) {
        throw std::invalid_argument("Doanh so khong duoc am.");
    }
    if (tiLeHoaHong < 0.0 || tiLeHoaHong > 1.0) {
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
    if (luongMoi <= 0.0) {
        return false;
    }
    luongCoBan = luongMoi;
    return true;
}

bool NVSale::capNhatDoanhSo(double doanhSoMoi) {
    if (doanhSoMoi < 0.0) {
        return false;
    }
    doanhSo = doanhSoMoi;
    return true;
}

bool NVSale::capNhatTiLeHoaHong(double tiLeMoi) {
    if (tiLeMoi < 0.0 || tiLeMoi > 1.0) {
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
    if (std::floor(giaTri) != giaTri || giaTri < 0.0 || giaTri > 31.0) {
        return false;
    }
    soNgayCong = static_cast<int>(giaTri);
    return true;
}

std::string NVSale::getDonViChamCong() const {
    return "so ngay cong (so nguyen 0-31)";
}
