#ifndef NHANVIEN_H
#define NHANVIEN_H

#include <string>

using namespace std;
class NhanVien {
private:
    int thang;
    string maNV;
    string hoTen;

public:
    static const int SO_THANG = 12;

    static string trim(const string& s);
    static string lamSachChuoiCSV(const string& s);
    static bool laThangHopLe(int t);
    static int soNgayToiDaCuaThang(int t);
    static bool laSoNguyenHopLe(double giaTri, int minVal, int maxVal, int& kqNguyen);

    NhanVien(int t, const string& ma, const string& ten);
    virtual ~NhanVien() = default;

    // Getters (const)
    int getThang() const;
    const string& getMaNV() const;
    const string& getHoTen() const;

    // Cap nhat co kiem tra hop le (YC1)
    bool capNhatHoTen(const string& tenMoi);

    // Cac ham thuan ao cho da hinh thuc chat (YC3)
    virtual double tinhLuong() const = 0;
    virtual string getLoai() const = 0;
    virtual string moTaChiTiet() const = 0;
    virtual bool capNhatChamCong(double giaTri) = 0;
    virtual bool capNhatMucLuong(double mucMoi) = 0;
    virtual string getDonViChamCong() const = 0;
    virtual string xuatDongDuLieuCSV() const = 0;
};

#endif // NHANVIEN_H
