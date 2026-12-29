#ifndef NVSALE_H
#define NVSALE_H

#include "NhanVien.h"

class NVSale : public NhanVien {
private:
    double luongCoBan;
    int soNgayCong;
    double doanhSo;
    double tiLeHoaHong; // [0.0, 1.0] (vi du: 0.05 = 5%)

public:
    static const int NGAY_CONG_CHUAN = 22;

    NVSale(int t,
           const std::string& ma,
           const std::string& ten,
           double lcb,
           int ngayCong,
           double ds,
           double tiLe);

    double getLuongCoBan() const;
    int getSoNgayCong() const;
    double getDoanhSo() const;
    double getTiLeHoaHong() const;

    bool capNhatDoanhSo(double doanhSoMoi);
    bool capNhatTiLeHoaHong(double tiLeMoi);

    double tinhLuong() const override;
    std::string getLoai() const override;
    std::string moTaChiTiet() const override;
    bool capNhatChamCong(double giaTri) override;
    bool capNhatMucLuong(double mucMoi) override;
    std::string getDonViChamCong() const override;
    std::string xuatDongDuLieuCSV() const override;
};

#endif // NVSALE_H
