#ifndef NVQUANLY_H
#define NVQUANLY_H

#include "NhanVien.h"

class NVQuanLy : public NhanVien {
private:
    double luongCoBan;
    int soNgayCong[SO_THANG];
    double heSoChucVu;
    double phuCapChucVu;

public:
    static const int NGAY_CONG_CHUAN = 22;

    NVQuanLy(const std::string& ma,
             const std::string& ten,
             double lcb,
             int thang,
             int ngayCong,
             double heSo,
             double pcChucVu);

    double getLuongCoBan() const;
    int getSoNgayCong(int thang) const;
    double getHeSoChucVu() const;
    double getPhuCapChucVu() const;

    bool capNhatLuongCoBan(double luongMoi);
    bool capNhatHeSoChucVu(double heSoMoi);
    bool capNhatPhuCapChucVu(double phuCapMoi);

    double tinhLuong(int thang) const override;
    std::string getLoai() const override;
    std::string moTaChiTiet(int thang) const override;
    bool capNhatChamCong(int thang, double giaTri) override;
    std::string getDonViChamCong(int thang) const override;
};

#endif // NVQUANLY_H
