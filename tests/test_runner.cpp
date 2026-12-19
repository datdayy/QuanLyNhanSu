#include "NVFullTime.h"
#include "NVPartTime.h"
#include "NVQuanLy.h"
#include "NVSale.h"
#include "QuanLyNhanSu.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

int testsPassed = 0;
int testsFailed = 0;

bool approxEqual(double a, double b, double eps = 1e-6) {
    return std::fabs(a - b) < eps;
}

void assertTrue(bool cond, const std::string& tcId, const std::string& desc) {
    if (cond) {
        ++testsPassed;
        std::cout << "[PASS] " << tcId << ": " << desc << '\n';
    } else {
        ++testsFailed;
        std::cerr << "[FAIL] " << tcId << ": " << desc << '\n';
    }
}

} // namespace

int main() {
    // TC01: Khoi tao hop le 4 loai nhan vien va kiem tra da hinh tinhLuong() qua con tro lop cha (YC3)
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime("FT01", "An", 11000000, 22, 1500000, 1000000)); // 13,500,000
        ql.themNhanVien(new NVPartTime("PT01", "Binh", 80.0, 50000));                  //  4,000,000
        ql.themNhanVien(new NVQuanLy("QL01", "Chau", 16500000, 22, 1.5, 4000000));     // 28,750,000
        ql.themNhanVien(new NVSale("SL01", "Dung", 8800000, 22, 100000000, 0.05));     // 13,800,000

        double expectedTotal = 13500000.0 + 4000000.0 + 28750000.0 + 13800000.0;
        assertTrue(approxEqual(ql.tinhTongQuyLuong(), expectedTotal),
                   "TC01", "Tinh tong quy luong da hinh cho du 4 loai nhan vien");
    }

    // TC02: Chan trung ma nhan vien & tu dong giai phong con tro bi tu choi (YC1, zero leak)
    {
        QuanLyNhanSu ql;
        bool ok1 = ql.themNhanVien(new NVFullTime("FT01", "An", 10000000, 22, 0, 0));
        bool ok2 = ql.themNhanVien(new NVPartTime("FT01", "Trung Ma", 10.0, 50000));
        assertTrue(ok1 && !ok2 && ql.soLuongNhanVien() == 1,
                   "TC02", "Tu choi them nhan vien trung ma dinh danh va giai phong bo nho");
    }

    // TC03: Chan du lieu sai trong constructor - luong am (YC1)
    {
        bool threw = false;
        try {
            NVFullTime bad("FT02", "Loi", -5000000, 22, 0, 0);
            (void)bad;
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        assertTrue(threw, "TC03", "Constructor tu choi luong co ban am");
    }

    // TC04: Chan du lieu sai - so ngay cong > 31 hoac < 0, gio lam am, ti le hoa hong > 1 (YC1)
    {
        bool threwDay = false;
        try {
            NVQuanLy badDay("QL02", "Loi Ngay", 15000000, 35, 1.2, 0);
            (void)badDay;
        } catch (const std::invalid_argument&) {
            threwDay = true;
        }

        bool threwHour = false;
        try {
            NVPartTime badHour("PT02", "Loi Gio", -5.0, 50000);
            (void)badHour;
        } catch (const std::invalid_argument&) {
            threwHour = true;
        }

        bool threwRate = false;
        try {
            NVSale badRate("SL02", "Loi HH", 8000000, 22, 1000000, 1.5);
            (void)badRate;
        } catch (const std::invalid_argument&) {
            threwRate = true;
        }

        assertTrue(threwDay && threwHour && threwRate,
                   "TC04", "Tu choi ngay cong > 31, gio lam am, ti le hoa hong > 100%");
    }

    // TC05: Truong hop bien - so ngay cong = 0 va so gio lam = 0
    {
        NVFullTime ftZero("FT03", "Bien FT", 11000000, 0, 1000000, 0);
        NVPartTime ptZero("PT03", "Bien PT", 0.0, 50000);
        assertTrue(approxEqual(ftZero.tinhLuong(), 1000000.0) &&
                       approxEqual(ptZero.tinhLuong(), 0.0),
                   "TC05", "Xu ly dung truong hop bien ngay cong = 0 va gio lam = 0");
    }

    // TC06: Cham cong da hinh (capNhatChamCong virtual) va chan gia tri sai
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime("FT01", "An", 11000000, 20, 0, 0));
        ql.themNhanVien(new NVPartTime("PT01", "Binh", 10.0, 50000));

        bool badDayRange = ql.chamCong("FT01", 40);
        bool badDayFrac = ql.chamCong("FT01", 21.5); // Tu choi ngay cong le cho Full-time
        bool okDay = ql.chamCong("FT01", 22);
        bool badHour = ql.chamCong("PT01", -1.0);
        bool okHour = ql.chamCong("PT01", 50.5); // Cho phep gio le cho Part-time

        const NhanVien* ft = ql.timTheoMa("FT01");
        const NhanVien* pt = ql.timTheoMa("PT01");

        assertTrue(!badDayRange && !badDayFrac && okDay && !badHour && okHour &&
                       ft != nullptr && approxEqual(ft->tinhLuong(), 11000000.0) &&
                       pt != nullptr && approxEqual(pt->tinhLuong(), 2525000.0),
                   "TC06", "Cham cong da hinh cap nhat dung va chan ngay cong le/am/vuot gioi han");
    }

    // TC07: Tim kiem theo ten (khong phan biet hoa thuong) & loc theo loai / khoang luong
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        std::vector<const NhanVien*> theoTen = ql.timTheoTen("nguyen");
        std::vector<const NhanVien*> theoLoai = ql.locTheoLoai("sale");
        std::vector<const NhanVien*> theoLuong = ql.locTheoKhoangLuong(10000000.0, 20000000.0);

        assertTrue(theoTen.size() == 1 && theoLoai.size() == 2 && !theoLuong.empty(),
                   "TC07", "Tim kiem theo ten, loc theo loai va loc theo khoang luong");
    }

    // TC08: Thong ke theo loai & tim nhan vien luong cao nhat
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        std::map<std::string, ThongKeLoai> tk = ql.thongKeTheoLoai();
        const NhanVien* top = ql.timLuongCaoNhat();

        assertTrue(tk.size() == 4 && tk["Full-time"].soLuong == 2 &&
                       tk["Part-time"].soLuong == 2 && tk["Quan ly"].soLuong == 2 &&
                       tk["Sale"].soLuong == 2 && top != nullptr && top->getMaNV() == "QL01",
                   "TC08", "Thong ke du 4 loai nhan vien va tim dung NV luong cao nhat (QL01)");
    }

    // TC09: Sap xep danh sach theo luong giam dan & xoa nhan vien (co delete)
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        ql.sapXepTheoLuong(true);
        const std::vector<NhanVien*>& ds = ql.getDanhSach();
        bool sorted = true;
        for (std::size_t i = 1; i < ds.size(); ++i) {
            if (ds[i - 1]->tinhLuong() < ds[i]->tinhLuong()) {
                sorted = false;
                break;
            }
        }
        bool delOk = ql.xoaNhanVien("PT01");
        bool delMiss = ql.xoaNhanVien("KHONG_TON_TAI");
        assertTrue(sorted && delOk && !delMiss && ql.soLuongNhanVien() == 7,
                   "TC09", "Sap xep luong giam dan dung thu tu va xoa nhan vien giai phong bo nho");
    }

    // TC10: Xuat bang luong ra file CSV
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        const std::string csvPath = "test_bang_luong.csv";
        bool exported = ql.xuatBangLuongCSV(csvPath);

        std::ifstream in(csvPath.c_str());
        int lineCount = 0;
        std::string line;
        while (std::getline(in, line)) {
            ++lineCount;
        }
        in.close();
        std::remove(csvPath.c_str());

        assertTrue(exported && lineCount == 9, // 1 header + 8 nhan vien mau
                   "TC10", "Xuat file CSV thanh cong va du 9 dong (1 tieu de + 8 NV)");
    }

    // TC11: Chuan hoa khoang trang (trim) & chan chuoi toan dau cach
    {
        bool threwSpaces = false;
        try {
            NVPartTime badSpace("   ", "   ", 10.0, 50000);
            (void)badSpace;
        } catch (const std::invalid_argument&) {
            threwSpaces = true;
        }

        QuanLyNhanSu ql;
        bool ok1 = ql.themNhanVien(new NVFullTime("FT01", "  Nguyen Van A  ", 10000000, 22, 0, 0));
        bool dupWithSpaces = ql.themNhanVien(new NVPartTime("  FT01  ", "Trung Ma Space", 10.0, 50000));
        const NhanVien* foundWithSpaces = ql.timTheoMa("  FT01 ");

        assertTrue(threwSpaces && ok1 && !dupWithSpaces && foundWithSpaces != nullptr &&
                       foundWithSpaces->getHoTen() == "Nguyen Van A",
                   "TC11", "Cat khoang trang thua (trim), chan chuoi rong va bat trung ma co dau cach");
    }

    // TC12: Chan gia tri so thuc phi huu han (NaN / Infinity)
    {
        const double nanVal = std::numeric_limits<double>::quiet_NaN();
        const double infVal = std::numeric_limits<double>::infinity();

        bool threwNaN = false;
        try {
            NVPartTime badNaN("PT99", "Loi NaN", nanVal, 50000);
            (void)badNaN;
        } catch (const std::invalid_argument&) {
            threwNaN = true;
        }

        bool threwInf = false;
        try {
            NVFullTime badInf("FT99", "Loi Inf", infVal, 22, 0, 0);
            (void)badInf;
        } catch (const std::invalid_argument&) {
            threwInf = true;
        }

        QuanLyNhanSu ql;
        ql.themNhanVien(new NVPartTime("PT01", "Binh", 10.0, 50000));
        bool rejectChamCongNaN = !ql.chamCong("PT01", nanVal);
        bool rejectChamCongInf = !ql.chamCong("PT01", infVal);

        assertTrue(threwNaN && threwInf && rejectChamCongNaN && rejectChamCongInf,
                   "TC12", "Tu choi an toan moi gia tri NaN va Infinity trong constructor & cham cong");
    }

    std::cout << "\nKet qua kiem thu: " << testsPassed << " PASS, " << testsFailed << " FAIL\n";
    return testsFailed == 0 ? 0 : 1;
}
