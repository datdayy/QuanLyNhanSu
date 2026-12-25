#ifndef NHANVIEN_H
#define NHANVIEN_H

#include <string>

class NhanVien {
private:
    std::string maNV;
    std::string hoTen;

public:
    static std::string trim(const std::string& s);

    NhanVien(const std::string& ma, const std::string& ten);
    virtual ~NhanVien() = default;

    // Getters (const)
    const std::string& getMaNV() const;
    const std::string& getHoTen() const;

    // Cap nhat co kiem tra hop le (YC1)
    bool capNhatHoTen(const std::string& tenMoi);

    // Cac ham thuan ao cho da hinh thuc chat (YC3)
    virtual double tinhLuong() const = 0;
    virtual std::string getLoai() const = 0;
    virtual std::string moTaChiTiet() const = 0;
    virtual bool capNhatChamCong(double giaTri) = 0;
    virtual std::string getDonViChamCong() const = 0;
};

#endif // NHANVIEN_H
