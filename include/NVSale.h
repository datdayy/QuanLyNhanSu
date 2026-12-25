#ifndef NVSALE_H
#define NVSALE_H

#include "NhanVien.h"

class NVSale : public NhanVien {
private:
    double luongCoBan;
    int soNgayCong[SO_THANG];
    double doanhSo;
    double tiLeHoaHong; // [0.0, 1.0] (vi du: 0.05 = 5%)

public:
    static const int NGAY_CONG_CHUAN = 22;

    NVSale(const std::string& ma,
           const std::string& ten,
           double lcb,
           int thang,
           int ngayCong,
           double ds,
           double tiLe);

    double getLuongCoBan() const;
    int getSoNgayCong(int thang) const;
    double getDoanhSo() const;
    double getTiLeHoaHong() const;

    bool capNhatLuongCoBan(double luongMoi);
    bool capNhatDoanhSo(double doanhSoMoi);
    bool capNhatTiLeHoaHong(double tiLeMoi);

    double tinhLuong(int thang) const override;
    std::string getLoai() const override;
    std::string moTaChiTiet(int thang) const override;
    bool capNhatChamCong(int thang, double giaTri) override;
    std::string getDonViChamCong(int thang) const override;
};

#endif // NVSALE_H
