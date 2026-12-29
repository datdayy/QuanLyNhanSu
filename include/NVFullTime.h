#ifndef NVFULLTIME_H
#define NVFULLTIME_H

#include "NhanVien.h"

class NVFullTime : public NhanVien {
private:
    double luongCoBan;
    int soNgayCong;
    double phuCap;
    double thuong;

public:
    static const int NGAY_CONG_CHUAN = 22;

    NVFullTime(int t,
               const std::string& ma,
               const std::string& ten,
               double lcb,
               int ngayCong,
               double pc,
               double mucThuong);

    double getLuongCoBan() const;
    int getSoNgayCong() const;
    double getPhuCap() const;
    double getThuong() const;

    bool capNhatPhuCap(double phuCapMoi);
    bool capNhatThuong(double thuongMoi);

    double tinhLuong() const override;
    std::string getLoai() const override;
    std::string moTaChiTiet() const override;
    bool capNhatChamCong(double giaTri) override;
    bool capNhatMucLuong(double mucMoi) override;
    std::string getDonViChamCong() const override;
    std::string xuatDongDuLieuCSV() const override;
};

#endif // NVFULLTIME_H
