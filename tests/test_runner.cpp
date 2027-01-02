#include "NVFullTime.h"
#include "NVPartTime.h"
#include "NVQuanLy.h"
#include "NVSale.h"
#include "QuanLyNhanSu.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

static int testsPassed = 0;
static int testsFailed = 0;

static bool xapXiBang(double a, double b) {
    double hieu = a - b;
    if (hieu < 0.0) {
        hieu = -hieu;
    }
    return hieu < 0.001;
}

static void kiemTra(bool dieuKien, const std::string& maTC, const std::string& moTa) {
    if (dieuKien) {
        testsPassed++;
        std::cout << "[PASS] " << maTC << ": " << moTa << '\n';
    } else {
        testsFailed++;
        std::cerr << "[FAIL] " << maTC << ": " << moTa << '\n';
    }
}

static std::string timFileDuLieuCSV() {
    const char* ungVien[] = {
        "data/nhansu_2026.csv",
        "../data/nhansu_2026.csv",
        "QuanLyNhanSu(1)/data/nhansu_2026.csv"
    };
    for (std::size_t i = 0; i < 3; i++) {
        std::ifstream f(ungVien[i]);
        if (f.is_open()) {
            return ungVien[i];
        }
    }
    return "data/nhansu_2026.csv";
}

int main() {
    const std::string csvPath = timFileDuLieuCSV();
    // TC01: Tinh tong quy luong da hinh thang 1 cho du 4 loai nhan vien (YC3)
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime(1, "FT01", "An", 11000000, 22, 1500000, 1000000)); // 13,500,000
        ql.themNhanVien(new NVPartTime(1, "PT01", "Binh", 80.0, 50000));                  //  4,000,000
        ql.themNhanVien(new NVQuanLy(1, "QL01", "Chau", 16500000, 22, 1.5, 4000000));     // 28,750,000
        ql.themNhanVien(new NVSale(1, "SL01", "Dung", 8800000, 22, 100000000, 0.05));     // 13,800,000

        double tongMongDoi = 13500000.0 + 4000000.0 + 28750000.0 + 13800000.0;
        kiemTra(xapXiBang(ql.tinhTongQuyLuong(1), tongMongDoi),
                "TC01", "Tinh tong quy luong da hinh cho du 4 loai nhan vien");
    }

    // TC02: Chan trung ma trong cung thang nhung cho phep cung ma o thang khac (YC1)
    {
        QuanLyNhanSu ql;
        bool okT1 = ql.themNhanVien(new NVFullTime(1, "FT01", "An", 11000000, 22, 0, 0));
        bool trungT1 = ql.themNhanVien(new NVPartTime(1, "FT01", "Trung T1", 10.0, 50000));
        bool okT7 = ql.themNhanVien(new NVFullTime(7, "FT01", "An", 12500000, 22, 0, 0)); // Tang luong T7

        kiemTra(okT1 && !trungT1 && okT7 &&
                    ql.soLuongNhanVienThang(1) == 1 && ql.soLuongNhanVienThang(7) == 1,
                "TC02", "Chan trung ma cung thang, cho phep luu luong moi o thang khac");
    }

    // TC03: Chan du lieu sai trong constructor - luong am & thang ngoai [1, 12]
    {
        bool batLuongAm = false;
        try {
            NVFullTime bad(1, "FT02", "Loi", -5000000, 22, 0, 0);
            (void)bad;
        } catch (const std::invalid_argument&) {
            batLuongAm = true;
        }

        bool batThang0 = false;
        try {
            NVPartTime badM0(0, "PT02", "Loi T0", 10.0, 50000);
            (void)badM0;
        } catch (const std::invalid_argument&) {
            batThang0 = true;
        }

        bool batThang13 = false;
        try {
            NVQuanLy badM13(13, "QL02", "Loi T13", 15000000, 20, 1.2, 0);
            (void)badM13;
        } catch (const std::invalid_argument&) {
            batThang13 = true;
        }

        kiemTra(batLuongAm && batThang0 && batThang13,
                "TC03", "Constructor tu choi luong co ban am va thang ngoai [1, 12]");
    }

    // TC04: Chan gioi han ngay cong theo tung thang, gio lam am, hoa hong > 100%
    {
        bool batT2 = false;
        try {
            NVQuanLy badFeb(2, "QL02", "Loi T2", 15000000, 30, 1.2, 0);
            (void)badFeb;
        } catch (const std::invalid_argument&) {
            batT2 = true;
        }

        bool batT4 = false;
        try {
            NVFullTime badApr(4, "FT02", "Loi T4", 12000000, 31, 0, 0);
            (void)badApr;
        } catch (const std::invalid_argument&) {
            batT4 = true;
        }

        bool batGioAm = false;
        try {
            NVPartTime badHour(1, "PT02", "Loi Gio", -5.0, 50000);
            (void)badHour;
        } catch (const std::invalid_argument&) {
            batGioAm = true;
        }

        bool batHoaHong = false;
        try {
            NVSale badRate(1, "SL02", "Loi HH", 8000000, 22, 1000000, 1.5);
            (void)badRate;
        } catch (const std::invalid_argument&) {
            batHoaHong = true;
        }

        kiemTra(batT2 && batT4 && batGioAm && batHoaHong,
                "TC04", "Tu choi 30 ngay T2, 31 ngay T4, gio lam am, hoa hong > 100%");
    }

    // TC05: Truong hop bien - ngay cong = 0 / thang chua co du lieu -> luong = 0
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime(1, "FT03", "Nghi Khong Luong", 11000000, 0, 1000000, 500000));
        ql.themNhanVien(new NVPartTime(1, "PT03", "Bien PT", 0.0, 50000));

        kiemTra(xapXiBang(ql.tinhTongQuyLuong(1), 0.0) &&
                    ql.timLuongCaoNhat(1) == nullptr &&
                    xapXiBang(ql.tinhTongQuyLuong(6), 0.0),
                "TC05", "Ngay cong = 0 hoac thang chua co du lieu thi luong = 0");
    }

    // TC06: Cham cong & dieu chinh muc luong da hinh
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime(7, "FT01", "An", 11000000, 20, 0, 0));
        ql.themNhanVien(new NVPartTime(7, "PT01", "Binh", 10.0, 50000));

        bool saiNgayLe = ql.chamCong(7, "FT01", 21.5);
        bool okNgay = ql.chamCong(7, "FT01", 22);
        bool okTangLuong = ql.dieuChinhMucLuong(7, "FT01", 12500000);
        bool okGio = ql.chamCong(7, "PT01", 100.0);
        bool okTangGiaGio = ql.dieuChinhMucLuong(7, "PT01", 58000);

        const NhanVien* ft = ql.timTheoMaTrongThang(7, "FT01");
        const NhanVien* pt = ql.timTheoMaTrongThang(7, "PT01");

        kiemTra(!saiNgayLe && okNgay && okTangLuong && okGio && okTangGiaGio &&
                    ft != nullptr && xapXiBang(ft->tinhLuong(), 12500000.0) &&
                    pt != nullptr && xapXiBang(pt->tinhLuong(), 5800000.0),
                "TC06", "Cham cong va dieu chinh luong/don gia gio da hinh chinh xac");
    }

    // TC07: Import data/nhansu_2026.csv & kiem tra tong quat du lieu 12 thang
    {
        QuanLyNhanSu ql;
        int soLoi = -1;
        bool okLoad = ql.taiDuLieuCSV(csvPath, soLoi);

        bool du12Thang = true;
        std::size_t minNV = ql.soLuongNhanVienThang(1);
        std::size_t maxNV = ql.soLuongNhanVienThang(1);
        double minQuy = ql.tinhTongQuyLuong(1);
        double maxQuy = ql.tinhTongQuyLuong(1);
        for (int t = 1; t <= 12; t++) {
            std::size_t sl = ql.soLuongNhanVienThang(t);
            double quy = ql.tinhTongQuyLuong(t);
            if (sl == 0) {
                du12Thang = false;
            }
            if (sl < minNV) {
                minNV = sl;
            }
            if (sl > maxNV) {
                maxNV = sl;
            }
            if (quy < minQuy) {
                minQuy = quy;
            }
            if (quy > maxQuy) {
                maxQuy = quy;
            }
        }
        bool coBienDong = (minNV < maxNV) || !xapXiBang(minQuy, maxQuy);

        kiemTra(okLoad && soLoi == 0 && ql.tongSoBanGhi() > 0 && du12Thang && coBienDong,
                "TC07", "Import CSV 2026 du 12 thang, 0 dong loi va co bien dong si so/quy luong");
    }

    // TC08: Tu dong GHI DE (overwrite) vao CSV khi Them / Cham cong / Dieu chinh luong / Xoa
    {
        const std::string tempCSV = "test_autosave.csv";
        {
            std::ofstream seed(tempCSV.c_str());
            seed << "Thang,LoaiNV,MaNV,HoTen,ThamSo1,ThamSo2,ThamSo3,ChamCong\n"
                 << "5,Full-time,FT01,Nguyen Van An,11000000,1500000,1000000,20\n";
        }

        QuanLyNhanSu ql1;
        int soLoi1 = 0;
        ql1.taiDuLieuCSV(tempCSV, soLoi1);
        ql1.themNhanVien(new NVPartTime(5, "PT09", "Le Thi Moi", 60.0, 50000));
        ql1.chamCong(5, "FT01", 22);
        ql1.dieuChinhMucLuong(5, "FT01", 12000000);

        QuanLyNhanSu ql2;
        int soLoi2 = 0;
        bool okReload = ql2.taiDuLieuCSV(tempCSV, soLoi2);
        std::size_t soLuongTruocXoa = ql2.soLuongNhanVienThang(5);
        const NhanVien* ft = ql2.timTheoMaTrongThang(5, "FT01");
        const NhanVien* pt = ql2.timTheoMaTrongThang(5, "PT09");
        double luongFT = (ft != nullptr) ? ft->tinhLuong() : -1.0;
        double luongPT = (pt != nullptr) ? pt->tinhLuong() : -1.0;

        ql2.xoaNhanVien(5, "PT09");
        QuanLyNhanSu ql3;
        int soLoi3 = 0;
        ql3.taiDuLieuCSV(tempCSV, soLoi3);

        std::remove(tempCSV.c_str());

        kiemTra(okReload && soLoi2 == 0 && soLuongTruocXoa == 2 &&
                    xapXiBang(luongFT, 14500000.0) &&
                    xapXiBang(luongPT, 3000000.0) &&
                    ql3.soLuongNhanVienThang(5) == 1,
                "TC08", "Tu dong ghi de CSV khi Them, Cham cong, Tang luong, Xoa va doc lai khop 100%");
    }

    // TC09: Chong crash khi file CSV bi sua sai ben ngoai (bo qua dong loi, 0 leak)
    {
        const std::string badCSV = "test_corrupt.csv";
        {
            std::ofstream f(badCSV.c_str());
            f << "Thang,LoaiNV,MaNV,HoTen,ThamSo1,ThamSo2,ThamSo3,ChamCong\n"
              << "2,Full-time,FT01,Hop Le,11000000,0,0,20\n"
              << "2,Full-time,FT01,Trung Ma Cung Thang,11000000,0,0,20\n"
              << "2,Full-time,FT02,Sai Ngay T2,11000000,0,0,30\n"
              << "DongThieuCot,PT01,Binh\n";
        }

        QuanLyNhanSu ql;
        int soLoi = 0;
        bool ok = ql.taiDuLieuCSV(badCSV, soLoi);
        std::remove(badCSV.c_str());

        kiemTra(ok && ql.tongSoBanGhi() == 1 && soLoi == 3,
                "TC09", "Bo qua an toan 3 dong CSV loi (trung ma, T2=30, thieu cot) khong crash/leak");
    }

    // TC10: Loc theo loai NV & khoang luong tong quat (lay mau truc tiep tu du lieu T12)
    {
        QuanLyNhanSu ql;
        int soLoi = 0;
        ql.taiDuLieuCSV(csvPath, soLoi);
        std::vector<const NhanVien*> dsT12 = ql.layDanhSachTheoThang(12);
        bool okLoc = !dsT12.empty();

        if (okLoc) {
            std::string loaiMau = dsT12[0]->getLoai();
            double luongMau = dsT12[0]->tinhLuong();

            std::vector<const NhanVien*> dsTheoLoai = ql.locTheoLoai(12, loaiMau);
            if (dsTheoLoai.empty()) {
                okLoc = false;
            }
            for (std::size_t i = 0; i < dsTheoLoai.size(); i++) {
                if (dsTheoLoai[i]->getLoai() != loaiMau) {
                    okLoc = false;
                }
            }

            double minL = luongMau - 1.0;
            double maxL = luongMau + 1.0;
            std::vector<const NhanVien*> dsTheoLuong = ql.locTheoKhoangLuong(12, minL, maxL);
            if (dsTheoLuong.empty()) {
                okLoc = false;
            }
            for (std::size_t i = 0; i < dsTheoLuong.size(); i++) {
                double luong = dsTheoLuong[i]->tinhLuong();
                if (!(luong >= minL && luong <= maxL)) {
                    okLoc = false;
                }
            }

            if (!ql.locTheoKhoangLuong(12, 20000000.0, 10000000.0).empty()) {
                okLoc = false;
            }
        }

        kiemTra(okLoc,
                "TC10", "Loc theo loai NV va khoang luong chinh xac, chan khoang min > max");
    }

    // TC11: Thong ke theo loai khop tong quy luong & timLuongCaoNhat dung max thuc te
    {
        QuanLyNhanSu ql;
        int soLoi = 0;
        ql.taiDuLieuCSV(csvPath, soLoi);

        int cacThang[] = {1, 11, 12};
        bool okTop = true;
        for (int idx = 0; idx < 3; idx++) {
            int t = cacThang[idx];
            std::vector<const NhanVien*> ds = ql.layDanhSachTheoThang(t);
            double maxLuong = 0.0;
            for (std::size_t i = 0; i < ds.size(); i++) {
                double l = ds[i]->tinhLuong();
                if (l > maxLuong) {
                    maxLuong = l;
                }
            }
            const NhanVien* top = ql.timLuongCaoNhat(t);
            if (maxLuong > 0.0) {
                if (top == nullptr || !xapXiBang(top->tinhLuong(), maxLuong)) {
                    okTop = false;
                }
            } else {
                if (top != nullptr) {
                    okTop = false;
                }
            }
        }

        std::map<std::string, ThongKeLoai> tk12 = ql.thongKeTheoLoai(12);
        int tongSL = 0;
        double tongTien = 0.0;
        for (std::map<std::string, ThongKeLoai>::const_iterator it = tk12.begin(); it != tk12.end(); ++it) {
            tongSL += it->second.soLuong;
            tongTien += it->second.tongLuong;
        }
        bool okThongKe = (static_cast<std::size_t>(tongSL) == ql.soLuongNhanVienThang(12)) &&
                         xapXiBang(tongTien, ql.tinhTongQuyLuong(12));

        kiemTra(okTop && okThongKe,
                "TC11", "Thong ke theo loai khop tong quy luong T12 va timLuongCaoNhat dung max T1/T11/T12");
    }

    // TC12: Ghi de file bao cao CSV khi xuat bang luong thang & chuan hoa khoang trang
    {
        QuanLyNhanSu ql;
        int soLoi = 0;
        ql.taiDuLieuCSV(csvPath, soLoi);
        const std::string outCSV = "test_bao_cao.csv";

        // Xuat thang 2 truoc, sau do xuat thang 12 GHI DE len cung 1 file outCSV
        bool ok2 = ql.xuatBangLuongCSV(2, outCSV);
        bool ok12 = ql.xuatBangLuongCSV(12, outCSV);
        std::vector<const NhanVien*> dsT12 = ql.layDanhSachTheoThang(12);
        int soDongMongDoi = static_cast<int>(dsT12.size()) + 1; // 1 tieu de + so NV T12

        std::ifstream in(outCSV.c_str());
        int soDong = 0;
        std::string dongDau;
        std::string dongHai;
        std::string dong;
        while (std::getline(in, dong)) {
            if (soDong == 0) {
                dongDau = dong;
            } else if (soDong == 1) {
                dongHai = dong;
            }
            soDong++;
        }
        in.close();
        std::remove(outCSV.c_str());

        bool okTrim = !dsT12.empty() &&
                      ql.timTheoMaTrongThang(12, "  " + dsT12[0]->getMaNV() + " ") != nullptr;

        kiemTra(ok2 && ok12 && soDong == soDongMongDoi &&
                    dongDau == "Thang,MaNV,HoTen,LoaiNV,ChiTiet,ThucLinh" &&
                    (dsT12.empty() || dongHai.find("12,") == 0) && okTrim,
                "TC12", "Ghi de file bao cao CSV Thang 12 (dong = 1 tieu de + so NV T12) va trim khoang trang");
    }

    std::cout << "\nKet qua kiem thu: " << testsPassed << " PASS, " << testsFailed << " FAIL\n";
    return testsFailed == 0 ? 0 : 1;
}
