#ifndef QUANLYNHANSU_H
#define QUANLYNHANSU_H

#include "NhanVien.h"

#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct ThongKeLoai {
    int soLuong;
    double tongLuong;

    ThongKeLoai() : soLuong(0), tongLuong(0.0) {}
};

class QuanLyNhanSu {
private:
    std::vector<NhanVien*> dsNV;

    static std::string toLowerASCII(const std::string& s);
    static bool soSanhLuongGiam(const NhanVien* a, const NhanVien* b);
    static bool soSanhLuongTang(const NhanVien* a, const NhanVien* b);

public:
    QuanLyNhanSu() = default;
    ~QuanLyNhanSu();

    // Khong cho phep copy truc tiep (tranh Shallow Copy -> Double Free)
    QuanLyNhanSu(const QuanLyNhanSu&) = delete;
    QuanLyNhanSu& operator=(const QuanLyNhanSu&) = delete;

    // Quan ly danh sach & nghiep vu cot loi (YC1, YC2, YC3)
    bool tonTaiMa(const std::string& maNV) const;
    bool themNhanVien(NhanVien* nv); // Nhan quyen so huu con tro; tu delete neu trung ma
    bool xoaNhanVien(const std::string& maNV);
    bool chamCong(const std::string& maNV, double giaTri);

    std::size_t soLuongNhanVien() const;
    const std::vector<NhanVien*>& getDanhSach() const;

    // Chuc nang mo rong 1: Tim kiem & Loc
    const NhanVien* timTheoMa(const std::string& maNV) const;
    NhanVien* timTheoMaMutable(const std::string& maNV);
    std::vector<const NhanVien*> timTheoTen(const std::string& tuKhoa) const;
    std::vector<const NhanVien*> locTheoLoai(const std::string& loai) const;
    std::vector<const NhanVien*> locTheoKhoangLuong(double minLuong, double maxLuong) const;

    // Chuc nang mo rong 2: Thong ke & Sap xep (goi da hinh tinhLuong / getLoai)
    double tinhTongQuyLuong() const;
    const NhanVien* timLuongCaoNhat() const;
    std::map<std::string, ThongKeLoai> thongKeTheoLoai() const;
    void sapXepTheoLuong(bool giamDan = true);

    // Chuc nang mo rong 3: Xuat bang luong ra file CSV
    bool xuatBangLuongCSV(const std::string& duongDan) const;

    // Khoi tao 8 nhan vien mau thuoc du 4 loai de demo nhanh
    void khoiTaoDuLieuMau();
};

#endif // QUANLYNHANSU_H
