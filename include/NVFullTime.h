#ifndef NVFULLTIME_H
#define NVFULLTIME_H

#include "NhanVien.h"

class NVFullTime : public NhanVien {
private:
    double luongCoBan;
    int soNgayCong[SO_THANG];
    double phuCap;
    double thuong;

public:
    static const int NGAY_CONG_CHUAN = 22;

    NVFullTime(const std::string& ma,
               const std::string& ten,
               double lcb,
               int thang,
               int ngayCong,
               double pc,
               double mucThuong);

    double getLuongCoBan() const;
    int getSoNgayCong(int thang) const;
    double getPhuCap() const;
    double getThuong() const;

    bool capNhatLuongCoBan(double luongMoi);
    bool capNhatPhuCap(double phuCapMoi);
    bool capNhatThuong(double thuongMoi);

    double tinhLuong(int thang) const override;
    std::string getLoai() const override;
    std::string moTaChiTiet(int thang) const override;
    bool capNhatChamCong(int thang, double giaTri) override;
    std::string getDonViChamCong(int thang) const override;
};

#endif // NVFULLTIME_H
