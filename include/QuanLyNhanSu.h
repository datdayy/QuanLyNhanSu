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
    bool chamCong(const std::string& maNV, int thang, double giaTri);

    std::size_t soLuongNhanVien() const;
    const std::vector<NhanVien*>& getDanhSach() const;
    const NhanVien* timTheoMa(const std::string& maNV) const;
    NhanVien* timTheoMaMutable(const std::string& maNV);

    // Chuc nang mo rong 1: Loc theo loai nhan vien va khoang luong theo thang
    std::vector<const NhanVien*> locTheoLoai(const std::string& loai) const;
    std::vector<const NhanVien*> locTheoKhoangLuong(int thang, double minLuong, double maxLuong) const;

    // Chuc nang mo rong 2: Thong ke & bao cao quy luong theo thang (goi da hinh)
    double tinhTongQuyLuong(int thang) const;
    const NhanVien* timLuongCaoNhat(int thang) const;
    std::map<std::string, ThongKeLoai> thongKeTheoLoai(int thang) const;

    // Chuc nang mo rong 3: Xuat bang luong hang thang ra file CSV
    bool xuatBangLuongCSV(int thang, const std::string& duongDan) const;

    // Khoi tao 8 nhan vien mau co du lieu cham cong mau cho thang 1, 2, 3
    void khoiTaoDuLieuMau();
};

#endif // QUANLYNHANSU_H
