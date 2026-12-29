#include "NhanVien.h"

#include <cstddef>
#include <stdexcept>

const int NhanVien::SO_THANG;

std::string NhanVien::trim(const std::string& s) {
    std::size_t dau = 0;
    while (dau < s.length() &&
           (s[dau] == ' ' || s[dau] == '\t' || s[dau] == '\r' || s[dau] == '\n')) {
        dau++;
    }
    std::size_t cuoi = s.length();
    while (cuoi > dau &&
           (s[cuoi - 1] == ' ' || s[cuoi - 1] == '\t' || s[cuoi - 1] == '\r' || s[cuoi - 1] == '\n')) {
        cuoi--;
    }
    return s.substr(dau, cuoi - dau);
}

std::string NhanVien::lamSachChuoiCSV(const std::string& s) {
    std::string kq = trim(s);
    for (std::size_t i = 0; i < kq.length(); i++) {
        if (kq[i] == ',') {
            kq[i] = ' ';
        }
    }
    return trim(kq);
}

bool NhanVien::laThangHopLe(int t) {
    return t >= 1 && t <= SO_THANG;
}

int NhanVien::soNgayToiDaCuaThang(int t) {
    if (t == 2) {
        return 29;
    }
    if (t == 4 || t == 6 || t == 9 || t == 11) {
        return 30;
    }
    if (t == 1 || t == 3 || t == 5 || t == 7 ||
        t == 8 || t == 10 || t == 12) {
        return 31;
    }
    return 0;
}

bool NhanVien::laSoNguyenHopLe(double giaTri, int minVal, int maxVal, int& kqNguyen) {
    if (!(giaTri >= static_cast<double>(minVal) && giaTri <= static_cast<double>(maxVal))) {
        return false;
    }
    int nguyen = static_cast<int>(giaTri);
    double saiSo = giaTri - static_cast<double>(nguyen);
    if (saiSo < 0.0) {
        saiSo = -saiSo;
    }
    if (saiSo > 0.000001) {
        return false;
    }
    kqNguyen = nguyen;
    return true;
}

NhanVien::NhanVien(int t, const std::string& ma, const std::string& ten)
    : thang(t), maNV(lamSachChuoiCSV(ma)), hoTen(lamSachChuoiCSV(ten)) {
    if (!laThangHopLe(thang)) {
        throw std::invalid_argument("Thang phai tu 1 den 12.");
    }
    if (maNV.empty()) {
        throw std::invalid_argument("Ma nhan vien khong duoc de trong.");
    }
    if (hoTen.empty()) {
        throw std::invalid_argument("Ho ten nhan vien khong duoc de trong.");
    }
}

int NhanVien::getThang() const {
    return thang;
}

const std::string& NhanVien::getMaNV() const {
    return maNV;
}

const std::string& NhanVien::getHoTen() const {
    return hoTen;
}

bool NhanVien::capNhatHoTen(const std::string& tenMoi) {
    std::string daCat = lamSachChuoiCSV(tenMoi);
    if (daCat.empty()) {
        return false;
    }
    hoTen = daCat;
    return true;
}
