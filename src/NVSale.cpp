#include "NVSale.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

const int NVSale::NGAY_CONG_CHUAN;

NVSale::NVSale(int t,
               const std::string& ma,
               const std::string& ten,
               double lcb,
               int ngayCong,
               double ds,
               double tiLe)
    : NhanVien(t, ma, ten),
      luongCoBan(lcb),
      soNgayCong(ngayCong),
      doanhSo(ds),
      tiLeHoaHong(tiLe) {
    if (!(luongCoBan > 0.0 && luongCoBan <= 1e12)) {
        throw std::invalid_argument("Luong co ban NV Sale phai > 0.");
    }
    int maxNgay = soNgayToiDaCuaThang(getThang());
    if (soNgayCong < 0 || soNgayCong > maxNgay) {
        throw std::invalid_argument("So ngay cong khong hop le cho thang da chon.");
    }
    if (!(doanhSo >= 0.0 && doanhSo <= 1e13)) {
        throw std::invalid_argument("Doanh so khong duoc am.");
    }
    if (!(tiLeHoaHong >= 0.0 && tiLeHoaHong <= 1.0)) {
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

bool NVSale::capNhatDoanhSo(double doanhSoMoi) {
    if (!(doanhSoMoi >= 0.0 && doanhSoMoi <= 1e13)) {
        return false;
    }
    doanhSo = doanhSoMoi;
    return true;
}

bool NVSale::capNhatTiLeHoaHong(double tiLeMoi) {
    if (!(tiLeMoi >= 0.0 && tiLeMoi <= 1.0)) {
        return false;
    }
    tiLeHoaHong = tiLeMoi;
    return true;
}

double NVSale::tinhLuong() const {
    if (soNgayCong == 0) {
        return 0.0;
    }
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
       << " | Cong: " << soNgayCong << "/" << NGAY_CONG_CHUAN
       << " | DS: " << doanhSo
       << std::setprecision(1) << " | HH: " << (tiLeHoaHong * 100.0) << "%";
    return os.str();
}

bool NVSale::capNhatChamCong(double giaTri) {
    int ngayNguyen = 0;
    if (!laSoNguyenHopLe(giaTri, 0, soNgayToiDaCuaThang(getThang()), ngayNguyen)) {
        return false;
    }
    soNgayCong = ngayNguyen;
    return true;
}

bool NVSale::capNhatMucLuong(double mucMoi) {
    if (!(mucMoi > 0.0 && mucMoi <= 1e12)) {
        return false;
    }
    luongCoBan = mucMoi;
    return true;
}

std::string NVSale::getDonViChamCong() const {
    std::ostringstream os;
    os << "so ngay cong thang " << getThang()
       << " (so nguyen 0-" << soNgayToiDaCuaThang(getThang()) << ")";
    return os.str();
}

std::string NVSale::xuatDongDuLieuCSV() const {
    std::ostringstream os;
    os << std::fixed << std::setprecision(0)
       << getThang() << "," << getLoai() << ","
       << getMaNV() << "," << getHoTen() << ","
       << luongCoBan << "," << doanhSo << ","
       << std::setprecision(4) << tiLeHoaHong << ","
       << std::setprecision(0) << soNgayCong;
    return os.str();
}
