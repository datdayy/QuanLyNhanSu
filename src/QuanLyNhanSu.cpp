#include "QuanLyNhanSu.h"

#include "NVFullTime.h"
#include "NVPartTime.h"
#include "NVQuanLy.h"
#include "NVSale.h"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

QuanLyNhanSu::QuanLyNhanSu() : duongDanCSV(""), dangTaiCSV(false) {}

QuanLyNhanSu::~QuanLyNhanSu() {
    xoaTatCaNhanVien();
}

void QuanLyNhanSu::xoaTatCaNhanVien() {
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        delete dsNV[i]; // Goi dung destructor lop con nho virtual ~NhanVien()
    }
    dsNV.clear();
}

std::string QuanLyNhanSu::toLowerASCII(const std::string& s) {
    std::string kq = s;
    for (std::size_t i = 0; i < kq.length(); i++) {
        if (kq[i] >= 'A' && kq[i] <= 'Z') {
            kq[i] = static_cast<char>(kq[i] + ('a' - 'A'));
        }
    }
    return kq;
}

bool QuanLyNhanSu::chuyenSangSoThuc(const std::string& s, double& kq) {
    std::string sach = toLowerASCII(NhanVien::trim(s));
    if (sach.empty() || sach.find("nan") != std::string::npos ||
        sach.find("inf") != std::string::npos) {
        return false;
    }
    std::istringstream iss(sach);
    double val = 0.0;
    char du = '\0';
    if ((iss >> val) && !(iss >> du)) {
        kq = val;
        return true;
    }
    return false;
}

void QuanLyNhanSu::datDuongDanCSV(const std::string& duongDan) {
    duongDanCSV = NhanVien::trim(duongDan);
}

const std::string& QuanLyNhanSu::getDuongDanCSV() const {
    return duongDanCSV;
}

bool QuanLyNhanSu::taiDuLieuCSV(const std::string& duongDan, int& soDongLoi) {
    soDongLoi = 0;
    std::string path = NhanVien::trim(duongDan);
    if (path.empty()) {
        return false;
    }
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        return false;
    }

    xoaTatCaNhanVien();
    duongDanCSV = path;
    dangTaiCSV = true;

    std::string dong;
    int soThuTuDong = 0;
    while (std::getline(file, dong)) {
        soThuTuDong++;
        std::string dongSach = NhanVien::trim(dong);
        if (dongSach.empty()) {
            continue;
        }
        // Bo qua dong tieu de dau tien
        if (soThuTuDong == 1 && toLowerASCII(dongSach).find("thang") == 0) {
            continue;
        }

        // Tach 8 cot: Thang,LoaiNV,MaNV,HoTen,ThamSo1,ThamSo2,ThamSo3,ChamCong
        std::vector<std::string> dsCot;
        std::istringstream ss(dongSach);
        std::string cot;
        while (std::getline(ss, cot, ',')) {
            dsCot.push_back(NhanVien::trim(cot));
        }
        if (!dongSach.empty() && dongSach[dongSach.length() - 1] == ',') {
            dsCot.push_back("");
        }
        if (dsCot.size() != 8) {
            soDongLoi++;
            continue;
        }

        double thangThuc = 0.0;
        int thang = 0;
        if (!chuyenSangSoThuc(dsCot[0], thangThuc) ||
            !NhanVien::laSoNguyenHopLe(thangThuc, 1, 12, thang)) {
            soDongLoi++;
            continue;
        }

        double ts1 = 0.0;
        double ts2 = 0.0;
        double ts3 = 0.0;
        double chamCongVal = 0.0;
        if (!chuyenSangSoThuc(dsCot[4], ts1) ||
            !chuyenSangSoThuc(dsCot[5], ts2) ||
            !chuyenSangSoThuc(dsCot[6], ts3) ||
            !chuyenSangSoThuc(dsCot[7], chamCongVal)) {
            soDongLoi++;
            continue;
        }

        std::string loai = toLowerASCII(dsCot[1]);
        std::string ma = dsCot[2];
        std::string ten = dsCot[3];
        int maxNgay = NhanVien::soNgayToiDaCuaThang(thang);

        NhanVien* nv = nullptr;
        try {
            if (loai == "full-time") {
                int ngay = 0;
                if (!NhanVien::laSoNguyenHopLe(chamCongVal, 0, maxNgay, ngay)) {
                    soDongLoi++;
                    continue;
                }
                nv = new NVFullTime(thang, ma, ten, ts1, ngay, ts2, ts3);
            } else if (loai == "part-time") {
                nv = new NVPartTime(thang, ma, ten, chamCongVal, ts1);
            } else if (loai == "quan ly") {
                int ngay = 0;
                if (!NhanVien::laSoNguyenHopLe(chamCongVal, 0, maxNgay, ngay)) {
                    soDongLoi++;
                    continue;
                }
                nv = new NVQuanLy(thang, ma, ten, ts1, ngay, ts2, ts3);
            } else if (loai == "sale") {
                int ngay = 0;
                if (!NhanVien::laSoNguyenHopLe(chamCongVal, 0, maxNgay, ngay)) {
                    soDongLoi++;
                    continue;
                }
                nv = new NVSale(thang, ma, ten, ts1, ngay, ts2, ts3);
            } else {
                soDongLoi++;
                continue;
            }
        } catch (const std::invalid_argument&) {
            soDongLoi++;
            continue;
        }

        if (!themNhanVien(nv)) {
            // themNhanVien da tu delete nv neu trung ma trong cung thang
            soDongLoi++;
        }
    }

    dangTaiCSV = false;
    return true;
}

bool QuanLyNhanSu::luuDuLieuCSV() const {
    if (duongDanCSV.empty()) {
        return false;
    }
    // Mo ofstream mac dinh se GHI DE truc tiep len file cu (khong tao file moi)
    std::ofstream file(duongDanCSV.c_str());
    if (!file.is_open()) {
        return false;
    }
    file << "Thang,LoaiNV,MaNV,HoTen,ThamSo1,ThamSo2,ThamSo3,ChamCong\n";
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        file << dsNV[i]->xuatDongDuLieuCSV() << "\n"; // Goi da hinh 100%
    }
    return file.good();
}

bool QuanLyNhanSu::tonTaiMaTrongThang(int thang, const std::string& maNV) const {
    return timTheoMaTrongThang(thang, maNV) != nullptr;
}

bool QuanLyNhanSu::themNhanVien(NhanVien* nv) {
    if (nv == nullptr) {
        return false;
    }
    if (tonTaiMaTrongThang(nv->getThang(), nv->getMaNV())) {
        delete nv; // Giai phong con tro bi tu choi de khong ro ri bo nho
        return false; // Chan trung ma nhan vien trong cung thang (YC1)
    }
    dsNV.push_back(nv);
    if (!dangTaiCSV && !duongDanCSV.empty()) {
        luuDuLieuCSV(); // Tu dong ghi de ra CSV goc
    }
    return true;
}

bool QuanLyNhanSu::xoaNhanVien(int thang, const std::string& maNV) {
    if (!NhanVien::laThangHopLe(thang)) {
        return false;
    }
    std::string maXoa = NhanVien::trim(maNV);
    for (std::vector<NhanVien*>::iterator it = dsNV.begin(); it != dsNV.end(); ++it) {
        if ((*it)->getThang() == thang && (*it)->getMaNV() == maXoa) {
            delete *it; // Giai phong vung nho truoc khi xoa con tro khoi vector
            dsNV.erase(it);
            if (!dangTaiCSV && !duongDanCSV.empty()) {
                luuDuLieuCSV(); // Tu dong ghi de ra CSV goc
            }
            return true;
        }
    }
    return false;
}

bool QuanLyNhanSu::chamCong(int thang, const std::string& maNV, double giaTri) {
    NhanVien* nv = timTheoMaMutable(thang, maNV);
    if (nv == nullptr) {
        return false;
    }
    if (!nv->capNhatChamCong(giaTri)) {
        return false;
    }
    if (!dangTaiCSV && !duongDanCSV.empty()) {
        luuDuLieuCSV(); // Tu dong ghi de ra CSV goc
    }
    return true;
}

bool QuanLyNhanSu::dieuChinhMucLuong(int thang, const std::string& maNV, double mucMoi) {
    NhanVien* nv = timTheoMaMutable(thang, maNV);
    if (nv == nullptr) {
        return false;
    }
    if (!nv->capNhatMucLuong(mucMoi)) {
        return false;
    }
    if (!dangTaiCSV && !duongDanCSV.empty()) {
        luuDuLieuCSV(); // Tu dong ghi de ra CSV goc
    }
    return true;
}

std::size_t QuanLyNhanSu::tongSoBanGhi() const {
    return dsNV.size();
}

std::size_t QuanLyNhanSu::soLuongNhanVienThang(int thang) const {
    std::size_t dem = 0;
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang) {
            dem++;
        }
    }
    return dem;
}

std::vector<const NhanVien*> QuanLyNhanSu::layDanhSachTheoThang(int thang) const {
    std::vector<const NhanVien*> ketQua;
    if (!NhanVien::laThangHopLe(thang)) {
        return ketQua;
    }
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang) {
            ketQua.push_back(dsNV[i]);
        }
    }
    return ketQua;
}

const NhanVien* QuanLyNhanSu::timTheoMaTrongThang(int thang, const std::string& maNV) const {
    if (!NhanVien::laThangHopLe(thang)) {
        return nullptr;
    }
    std::string maTim = NhanVien::trim(maNV);
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang && dsNV[i]->getMaNV() == maTim) {
            return dsNV[i];
        }
    }
    return nullptr;
}

NhanVien* QuanLyNhanSu::timTheoMaMutable(int thang, const std::string& maNV) {
    if (!NhanVien::laThangHopLe(thang)) {
        return nullptr;
    }
    std::string maTim = NhanVien::trim(maNV);
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang && dsNV[i]->getMaNV() == maTim) {
            return dsNV[i];
        }
    }
    return nullptr;
}

std::vector<const NhanVien*> QuanLyNhanSu::locTheoLoai(int thang, const std::string& loai) const {
    std::vector<const NhanVien*> ketQua;
    if (!NhanVien::laThangHopLe(thang)) {
        return ketQua;
    }
    std::string target = toLowerASCII(NhanVien::trim(loai));
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang &&
            toLowerASCII(dsNV[i]->getLoai()) == target) {
            ketQua.push_back(dsNV[i]);
        }
    }
    return ketQua;
}

std::vector<const NhanVien*> QuanLyNhanSu::locTheoKhoangLuong(int thang,
                                                              double minLuong,
                                                              double maxLuong) const {
    std::vector<const NhanVien*> ketQua;
    if (!NhanVien::laThangHopLe(thang) || !(minLuong <= maxLuong)) {
        return ketQua;
    }
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang) {
            double luong = dsNV[i]->tinhLuong(); // Goi da hinh
            if (luong >= minLuong && luong <= maxLuong) {
                ketQua.push_back(dsNV[i]);
            }
        }
    }
    return ketQua;
}

double QuanLyNhanSu::tinhTongQuyLuong(int thang) const {
    if (!NhanVien::laThangHopLe(thang)) {
        return 0.0;
    }
    double tong = 0.0;
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang) {
            tong += dsNV[i]->tinhLuong(); // Da hinh thuc chat (YC3), khong dung if/switch
        }
    }
    return tong;
}

const NhanVien* QuanLyNhanSu::timLuongCaoNhat(int thang) const {
    if (!NhanVien::laThangHopLe(thang)) {
        return nullptr;
    }
    const NhanVien* maxNV = nullptr;
    double maxLuong = 0.0;
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang) {
            double luong = dsNV[i]->tinhLuong();
            if (luong > maxLuong) {
                maxLuong = luong;
                maxNV = dsNV[i];
            }
        }
    }
    return maxNV;
}

std::map<std::string, ThongKeLoai> QuanLyNhanSu::thongKeTheoLoai(int thang) const {
    std::map<std::string, ThongKeLoai> thongKe;
    if (!NhanVien::laThangHopLe(thang)) {
        return thongKe;
    }
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang) {
            ThongKeLoai& entry = thongKe[dsNV[i]->getLoai()];
            entry.soLuong += 1;
            entry.tongLuong += dsNV[i]->tinhLuong();
        }
    }
    return thongKe;
}

bool QuanLyNhanSu::xuatBangLuongCSV(int thang, const std::string& duongDan) const {
    if (!NhanVien::laThangHopLe(thang)) {
        return false;
    }
    std::string path = NhanVien::trim(duongDan);
    if (path.empty()) {
        return false;
    }
    // Ghi de truc tiep vao file bao cao CSV (khong tao nhieu ban moi)
    std::ofstream file(path.c_str());
    if (!file.is_open()) {
        return false;
    }
    file << "Thang,MaNV,HoTen,LoaiNV,ChiTiet,ThucLinh\n";
    file << std::fixed << std::setprecision(0);
    for (std::size_t i = 0; i < dsNV.size(); i++) {
        if (dsNV[i]->getThang() == thang) {
            file << thang << ","
                 << dsNV[i]->getMaNV() << ","
                 << dsNV[i]->getHoTen() << ","
                 << dsNV[i]->getLoai() << ","
                 << "\"" << dsNV[i]->moTaChiTiet() << "\","
                 << dsNV[i]->tinhLuong() << "\n";
        }
    }
    return file.good();
}
