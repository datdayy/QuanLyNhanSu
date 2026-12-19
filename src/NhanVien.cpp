#include "NhanVien.h"

#include <cctype>
#include <cstddef>
#include <stdexcept>

std::string NhanVien::trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

NhanVien::NhanVien(const std::string& ma, const std::string& ten)
    : maNV(trim(ma)), hoTen(trim(ten)) {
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
    std::string daCat = trim(tenMoi);
    if (daCat.empty()) {
        return false;
    }
    hoTen = daCat;
    return true;
}
