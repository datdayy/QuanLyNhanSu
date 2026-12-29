#ifndef NVPARTTIME_H
#define NVPARTTIME_H

#include "NhanVien.h"

class NVPartTime : public NhanVien {
private:
    double soGioLam;
    double luongTheoGio;

public:
    NVPartTime(int t,
               const std::string& ma,
               const std::string& ten,
               double gioLam,
               double donGiaGio);

    double getSoGioLam() const;
    double getLuongTheoGio() const;

    double tinhLuong() const override;
    std::string getLoai() const override;
    std::string moTaChiTiet() const override;
    bool capNhatChamCong(double giaTri) override;
    bool capNhatMucLuong(double mucMoi) override;
    std::string getDonViChamCong() const override;
    std::string xuatDongDuLieuCSV() const override;
};

#endif // NVPARTTIME_H
