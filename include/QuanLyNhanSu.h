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
    std::string duongDanCSV;
    bool dangTaiCSV;

    static std::string toLowerASCII(const std::string& s);
    static bool chuyenSangSoThuc(const std::string& s, double& kq);
    void xoaTatCaNhanVien();

public:
    QuanLyNhanSu();
    ~QuanLyNhanSu();

    // Khong cho phep copy truc tiep (tranh Shallow Copy -> Double Free)
    QuanLyNhanSu(const QuanLyNhanSu&) = delete;
    QuanLyNhanSu& operator=(const QuanLyNhanSu&) = delete;

    // Quan ly file du lieu CSV goc (import & tu dong ghi de khi cap nhat)
    void datDuongDanCSV(const std::string& duongDan);
    const std::string& getDuongDanCSV() const;
    bool taiDuLieuCSV(const std::string& duongDan, int& soDongLoi);
    bool luuDuLieuCSV() const;

    // Quan ly danh sach & nghiep vu cot loi theo tung thang 1-12 (YC1, YC2, YC3)
    bool tonTaiMaTrongThang(int thang, const std::string& maNV) const;
    bool themNhanVien(NhanVien* nv); // Tu delete neu trung ma trong thang; tu ghi de CSV
    bool xoaNhanVien(int thang, const std::string& maNV);
    bool chamCong(int thang, const std::string& maNV, double giaTri);
    bool dieuChinhMucLuong(int thang, const std::string& maNV, double mucMoi);

    std::size_t tongSoBanGhi() const;
    std::size_t soLuongNhanVienThang(int thang) const;
    std::vector<const NhanVien*> layDanhSachTheoThang(int thang) const;
    const NhanVien* timTheoMaTrongThang(int thang, const std::string& maNV) const;
    NhanVien* timTheoMaMutable(int thang, const std::string& maNV);

    // Chuc nang mo rong 1: Loc theo loai nhan vien va khoang luong trong thang
    std::vector<const NhanVien*> locTheoLoai(int thang, const std::string& loai) const;
    std::vector<const NhanVien*> locTheoKhoangLuong(int thang, double minLuong, double maxLuong) const;

    // Chuc nang mo rong 2: Thong ke & bao cao quy luong theo thang (goi da hinh)
    double tinhTongQuyLuong(int thang) const;
    const NhanVien* timLuongCaoNhat(int thang) const;
    std::map<std::string, ThongKeLoai> thongKeTheoLoai(int thang) const;

    // Chuc nang mo rong 3: Xuat bang luong cua thang ra file bao cao CSV (ghi de)
    bool xuatBangLuongCSV(int thang, const std::string& duongDan) const;
};

#endif // QUANLYNHANSU_H
