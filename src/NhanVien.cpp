#include "NhanVien.h"

#include <stdexcept>

NhanVien::NhanVien(const std::string& maNV, const std::string& hoTen)
    : maNV(maNV), hoTen(hoTen) {
    if (maNV.empty()) {
        throw std::invalid_argument("Ma nhan vien khong duoc de trong.");
    }
    if (hoTen.empty()) {
        throw std::invalid_argument("Ho ten nhan vien khong duoc de trong.");
    }
}

const std::string& NhanVien::getMaNV() const {
    return maNV;
}

const std::string& NhanVien::getHoTen() const {
    return hoTen;
}

bool NhanVien::capNhatHoTen(const std::string& tenMoi) {
    if (tenMoi.empty()) {
        return false;
    }
    hoTen = tenMoi;
    return true;
}
