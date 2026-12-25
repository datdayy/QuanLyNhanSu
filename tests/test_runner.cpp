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
    // TC01: Khoi tao hop le 4 loai nhan vien va kiem tra da hinh tinhLuong(thang) qua con tro lop cha (YC3)
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime("FT01", "An", 11000000, 1, 22, 1500000, 1000000)); // 13,500,000
        ql.themNhanVien(new NVPartTime("PT01", "Binh", 1, 80.0, 50000));                  //  4,000,000
        ql.themNhanVien(new NVQuanLy("QL01", "Chau", 16500000, 1, 22, 1.5, 4000000));     // 28,750,000
        ql.themNhanVien(new NVSale("SL01", "Dung", 8800000, 1, 22, 100000000, 0.05));     // 13,800,000

        double expectedTotal = 13500000.0 + 4000000.0 + 28750000.0 + 13800000.0;
        assertTrue(approxEqual(ql.tinhTongQuyLuong(1), expectedTotal),
                   "TC01", "Tinh tong quy luong da hinh thang 1 cho du 4 loai nhan vien");
    }

    // TC02: Chan trung ma nhan vien & tu dong giai phong con tro bi tu choi (YC1, zero leak)
    {
        QuanLyNhanSu ql;
        bool ok1 = ql.themNhanVien(new NVFullTime("FT01", "An", 10000000, 1, 22, 0, 0));
        bool ok2 = ql.themNhanVien(new NVPartTime("FT01", "Trung Ma", 1, 10.0, 50000));
        assertTrue(ok1 && !ok2 && ql.soLuongNhanVien() == 1,
                   "TC02", "Tu choi them nhan vien trung ma dinh danh va giai phong bo nho");
    }

    // TC03: Chan du lieu sai trong constructor - luong am & thang khong hop le (YC1)
    {
        bool threwSalary = false;
        try {
            NVFullTime bad("FT02", "Loi", -5000000, 1, 22, 0, 0);
            (void)bad;
        } catch (const std::invalid_argument&) {
            threwSalary = true;
        }

        bool threwMonth0 = false;
        try {
            NVPartTime badM0("PT02", "Loi Thang 0", 0, 10.0, 50000);
            (void)badM0;
        } catch (const std::invalid_argument&) {
            threwMonth0 = true;
        }

        bool threwMonth13 = false;
        try {
            NVQuanLy badM13("QL02", "Loi Thang 13", 15000000, 13, 20, 1.2, 0);
            (void)badM13;
        } catch (const std::invalid_argument&) {
            threwMonth13 = true;
        }

        assertTrue(threwSalary && threwMonth0 && threwMonth13,
                   "TC03", "Constructor tu choi luong co ban am va thang ngoai [1, 12]");
    }

    // TC04: Chan gioi han ngay cong theo tung thang, gio lam am, ti le hoa hong > 1 (YC1)
    {
        bool threwFeb30 = false;
        try {
            NVQuanLy badDay("QL02", "Loi T2", 15000000, 2, 30, 1.2, 0);
            (void)badDay;
        } catch (const std::invalid_argument&) {
            threwFeb30 = true;
        }

        bool threwApr31 = false;
        try {
            NVFullTime badApr("FT02", "Loi T4", 12000000, 4, 31, 0, 0);
            (void)badApr;
        } catch (const std::invalid_argument&) {
            threwApr31 = true;
        }

        bool threwHour = false;
        try {
            NVPartTime badHour("PT02", "Loi Gio", 1, -5.0, 50000);
            (void)badHour;
        } catch (const std::invalid_argument&) {
            threwHour = true;
        }

        bool threwRate = false;
        try {
            NVSale badRate("SL02", "Loi HH", 8000000, 1, 22, 1000000, 1.5);
            (void)badRate;
        } catch (const std::invalid_argument&) {
            threwRate = true;
        }

        assertTrue(threwFeb30 && threwApr31 && threwHour && threwRate,
                   "TC04", "Tu choi 30 ngay T2, 31 ngay T4, gio lam am, hoa hong > 100%");
    }

    // TC05: Truong hop bien - thang chua cham cong (thang 6: 0 ngay / 0 gio -> luong = 0 cho ca 4 loai)
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime("FT03", "Bien FT", 11000000, 1, 22, 1000000, 500000));
        ql.themNhanVien(new NVPartTime("PT03", "Bien PT", 1, 40.0, 50000));
        ql.themNhanVien(new NVQuanLy("QL03", "Bien QL", 15000000, 1, 22, 1.5, 3000000));
        ql.themNhanVien(new NVSale("SL03", "Bien SL", 8000000, 1, 22, 50000000, 0.05));

        assertTrue(approxEqual(ql.tinhTongQuyLuong(6), 0.0) &&
                       ql.timLuongCaoNhat(6) == nullptr,
                   "TC05", "Thang chua cham cong co luong = 0 va khong co NV luong cao nhat");
    }

    // TC06: Cham cong da hinh doc lap theo tung thang va chan gia tri sai
    {
        QuanLyNhanSu ql;
        ql.themNhanVien(new NVFullTime("FT01", "An", 11000000, 1, 20, 0, 0));
        ql.themNhanVien(new NVPartTime("PT01", "Binh", 1, 10.0, 50000));

        bool badFebDay = ql.chamCong("FT01", 2, 30);
        bool badDayFrac = ql.chamCong("FT01", 1, 21.5);
        bool badMonth = ql.chamCong("FT01", 13, 20);
        bool okDayT1 = ql.chamCong("FT01", 1, 22);
        bool okDayT2 = ql.chamCong("FT01", 2, 11);
        bool badHour = ql.chamCong("PT01", 2, -1.0);
        bool okHourT2 = ql.chamCong("PT01", 2, 50.5);

        const NhanVien* ft = ql.timTheoMa("FT01");
        const NhanVien* pt = ql.timTheoMa("PT01");

        assertTrue(!badFebDay && !badDayFrac && !badMonth && okDayT1 && okDayT2 &&
                       !badHour && okHourT2 &&
                       ft != nullptr &&
                       approxEqual(ft->tinhLuong(1), 11000000.0) &&
                       approxEqual(ft->tinhLuong(2), 5500000.0) &&
                       pt != nullptr &&
                       approxEqual(pt->tinhLuong(1), 500000.0) &&
                       approxEqual(pt->tinhLuong(2), 2525000.0),
                   "TC06", "Cham cong da hinh luu doc lap thang 1/2 va chan gia tri sai");
    }

    // TC07: Loc theo loai NV & loc theo khoang luong trong thang
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        std::vector<const NhanVien*> theoLoai = ql.locTheoLoai("sale");
        std::vector<const NhanVien*> theoLuongT1 = ql.locTheoKhoangLuong(1, 10000000.0, 20000000.0);
        std::vector<const NhanVien*> badRange = ql.locTheoKhoangLuong(1, 20000000.0, 10000000.0);
        std::vector<const NhanVien*> badMonth = ql.locTheoKhoangLuong(13, 0.0, 50000000.0);

        assertTrue(theoLoai.size() == 2 && theoLuongT1.size() == 4 &&
                       badRange.empty() && badMonth.empty(),
                   "TC07", "Loc theo loai NV, loc theo khoang luong thang va chan tham so sai");
    }

    // TC08: Thong ke quy luong theo 4 loai & tim NV luong cao nhat khac nhau giua T1 va T2
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        std::map<std::string, ThongKeLoai> tkT1 = ql.thongKeTheoLoai(1);
        std::map<std::string, ThongKeLoai> tkBad = ql.thongKeTheoLoai(0);
        const NhanVien* topT1 = ql.timLuongCaoNhat(1);
        const NhanVien* topT2 = ql.timLuongCaoNhat(2);

        assertTrue(tkT1.size() == 4 && tkT1["Full-time"].soLuong == 2 &&
                       tkT1["Part-time"].soLuong == 2 && tkT1["Quan ly"].soLuong == 2 &&
                       tkT1["Sale"].soLuong == 2 && tkBad.empty() &&
                       !approxEqual(ql.tinhTongQuyLuong(1), ql.tinhTongQuyLuong(2)) &&
                       topT1 != nullptr && topT1->getMaNV() == "QL01" &&
                       topT2 != nullptr && topT2->getMaNV() == "QL02",
                   "TC08", "Thong ke du 4 loai va phan biet dung quy luong / top luong T1 vs T2");
    }

    // TC09: Xoa nhan vien an toan (co delete)
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        bool delOk = ql.xoaNhanVien("PT01");
        bool delMiss = ql.xoaNhanVien("KHONG_TON_TAI");
        assertTrue(delOk && !delMiss && ql.soLuongNhanVien() == 7,
                   "TC09", "Xoa nhan vien giai phong bo nho va xu ly ma khong ton tai");
    }

    // TC10: Xuat bang luong theo thang ra file CSV va chan thang sai
    {
        QuanLyNhanSu ql;
        ql.khoiTaoDuLieuMau();
        const std::string csvPath = "test_bang_luong_t1.csv";
        bool exported = ql.xuatBangLuongCSV(1, csvPath);
        bool badMonthExport = ql.xuatBangLuongCSV(13, "khong_ghi.csv");

        std::ifstream in(csvPath.c_str());
        int lineCount = 0;
        std::string firstLine;
        std::string line;
        while (std::getline(in, line)) {
            if (lineCount == 0) {
                firstLine = line;
            }
            ++lineCount;
        }
        in.close();
        std::remove(csvPath.c_str());

        assertTrue(exported && !badMonthExport && lineCount == 9 &&
                       firstLine == "Thang,MaNV,HoTen,LoaiNV,ChiTiet,ThucLinh",
                   "TC10", "Xuat CSV thang 1 dung 9 dong, co cot Thang va chan thang 13");
    }

    // TC11: Chuan hoa khoang trang (trim) & chan chuoi toan dau cach
    {
        bool threwSpaces = false;
        try {
            NVPartTime badSpace("   ", "   ", 1, 10.0, 50000);
            (void)badSpace;
        } catch (const std::invalid_argument&) {
            threwSpaces = true;
        }

        QuanLyNhanSu ql;
        bool ok1 = ql.themNhanVien(new NVFullTime("FT01", "  Nguyen Van A  ", 10000000, 1, 22, 0, 0));
        bool dupWithSpaces = ql.themNhanVien(new NVPartTime("  FT01  ", "Trung Ma Space", 1, 10.0, 50000));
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
            NVPartTime badNaN("PT99", "Loi NaN", 1, nanVal, 50000);
            (void)badNaN;
        } catch (const std::invalid_argument&) {
            threwNaN = true;
        }

        bool threwInf = false;
        try {
            NVFullTime badInf("FT99", "Loi Inf", infVal, 1, 22, 0, 0);
            (void)badInf;
        } catch (const std::invalid_argument&) {
            threwInf = true;
        }

        QuanLyNhanSu ql;
        ql.themNhanVien(new NVPartTime("PT01", "Binh", 1, 10.0, 50000));
        bool rejectChamCongNaN = !ql.chamCong("PT01", 1, nanVal);
        bool rejectChamCongInf = !ql.chamCong("PT01", 1, infVal);
        bool rejectFilterNaN = ql.locTheoKhoangLuong(1, nanVal, 10000000.0).empty();

        assertTrue(threwNaN && threwInf && rejectChamCongNaN && rejectChamCongInf && rejectFilterNaN,
                   "TC12", "Tu choi an toan moi gia tri NaN va Infinity trong constructor, cham cong & loc");
    }

    std::cout << "\nKet qua kiem thu: " << testsPassed << " PASS, " << testsFailed << " FAIL\n";
    return testsFailed == 0 ? 0 : 1;
}
