#ifndef NVPARTTIME_H
#define NVPARTTIME_H

#include "NhanVien.h"

class NVPartTime : public NhanVien {
private:
    double soGioLam[SO_THANG];
    double luongTheoGio;

public:
    NVPartTime(const std::string& ma,
               const std::string& ten,
               int thang,
               double gioLam,
               double donGiaGio);

    double getSoGioLam(int thang) const;
    double getLuongTheoGio() const;

    bool capNhatLuongTheoGio(double donGiaMoi);

    double tinhLuong(int thang) const override;
    std::string getLoai() const override;
    std::string moTaChiTiet(int thang) const override;
    bool capNhatChamCong(int thang, double giaTri) override;
    std::string getDonViChamCong(int thang) const override;
};

#endif // NVPARTTIME_H
