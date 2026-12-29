#ifndef NHANVIEN_H
#define NHANVIEN_H

#include <string>

class NhanVien {
private:
    int thang;
    std::string maNV;
    std::string hoTen;

public:
    static const int SO_THANG = 12;

    static std::string trim(const std::string& s);
    static std::string lamSachChuoiCSV(const std::string& s);
    static bool laThangHopLe(int t);
    static int soNgayToiDaCuaThang(int t);
    static bool laSoNguyenHopLe(double giaTri, int minVal, int maxVal, int& kqNguyen);

    NhanVien(int t, const std::string& ma, const std::string& ten);
    virtual ~NhanVien() = default;

    // Getters (const)
    int getThang() const;
    const std::string& getMaNV() const;
    const std::string& getHoTen() const;

    // Cap nhat co kiem tra hop le (YC1)
    bool capNhatHoTen(const std::string& tenMoi);

    // Cac ham thuan ao cho da hinh thuc chat (YC3)
    virtual double tinhLuong() const = 0;
    virtual std::string getLoai() const = 0;
    virtual std::string moTaChiTiet() const = 0;
    virtual bool capNhatChamCong(double giaTri) = 0;
    virtual bool capNhatMucLuong(double mucMoi) = 0;
    virtual std::string getDonViChamCong() const = 0;
    virtual std::string xuatDongDuLieuCSV() const = 0;
};

#endif // NHANVIEN_H
