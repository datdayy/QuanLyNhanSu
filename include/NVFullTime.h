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

    NVFullTime(const std::string& maNV,
               const std::string& hoTen,
               double luongCoBan,
               int soNgayCong,
               double phuCap,
               double thuong);

    double getLuongCoBan() const;
    int getSoNgayCong() const;
    double getPhuCap() const;
    double getThuong() const;

    bool capNhatLuongCoBan(double luongMoi);
    bool capNhatPhuCap(double phuCapMoi);
    bool capNhatThuong(double thuongMoi);

    double tinhLuong() const override;
    std::string getLoai() const override;
    std::string moTaChiTiet() const override;
    bool capNhatChamCong(double giaTri) override;
    std::string getDonViChamCong() const override;
};

#endif // NVFULLTIME_H
