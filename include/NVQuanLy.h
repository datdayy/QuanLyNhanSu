#ifndef NVQUANLY_H
#define NVQUANLY_H

#include "NhanVien.h"

class NVQuanLy : public NhanVien {
private:
    double luongCoBan;
    int soNgayCong;
    double heSoChucVu;
    double phuCapChucVu;

public:
    static const int NGAY_CONG_CHUAN = 22;

    NVQuanLy(const std::string& ma,
             const std::string& ten,
             double lcb,
             int ngayCong,
             double heSo,
             double pcChucVu);

    double getLuongCoBan() const;
    int getSoNgayCong() const;
    double getHeSoChucVu() const;
    double getPhuCapChucVu() const;

    bool capNhatLuongCoBan(double luongMoi);
    bool capNhatHeSoChucVu(double heSoMoi);
    bool capNhatPhuCapChucVu(double phuCapMoi);

    double tinhLuong() const override;
    std::string getLoai() const override;
    std::string moTaChiTiet() const override;
    bool capNhatChamCong(double giaTri) override;
    std::string getDonViChamCong() const override;
};

#endif // NVQUANLY_H
