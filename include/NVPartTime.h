#ifndef NVPARTTIME_H
#define NVPARTTIME_H

#include "NhanVien.h"

class NVPartTime : public NhanVien {
private:
    double soGioLam;
    double luongTheoGio;

public:
    static const int GIO_LAM_TOI_DA = 744; // 31 ngay * 24 gio

    NVPartTime(const std::string& maNV,
               const std::string& hoTen,
               double soGioLam,
               double luongTheoGio);

    double getSoGioLam() const;
    double getLuongTheoGio() const;

    bool capNhatLuongTheoGio(double donGiaMoi);

    double tinhLuong() const override;
    std::string getLoai() const override;
    std::string moTaChiTiet() const override;
    bool capNhatChamCong(double giaTri) override;
    std::string getDonViChamCong() const override;
};

#endif // NVPARTTIME_H
