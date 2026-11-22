#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
using namespace std;

int nhap_so_nguyen(int min_val = 0, int max_val = 1000000000) {
    int gia_tri;
    while (true) {
        if (cin >> gia_tri && cin.peek() == '\n') {
            if (gia_tri >= min_val && gia_tri <= max_val) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return gia_tri;
            }
            cout << "Gia tri phai tu " << min_val << " den " << max_val << ". Nhap lai: ";
        }
        else {
            cout << "Loi kieu du lieu! Vui long nhap so nguyen: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

double nhap_so_thuc(double min_val = 0.0) {
    double gia_tri;
    while (true) {
        if (cin >> gia_tri && cin.peek() == '\n') {
            if (gia_tri >= min_val) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return gia_tri;
            }
            cout << "Gia tri phai >= " << min_val << ". Nhap lai: ";
        }
        else {
            cout << "Loi kieu du lieu! Vui long nhap so: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

string nhap_chuoi(const string& loi_nhac) {
    string s;
    cout << loi_nhac;
    getline(cin, s);
    return s;
}

class cua_hang {
private:
    string ten_cua_hang;
    string dia_chi;
    string dien_thoai;
    string ma_so_thue;
    string website;
    string email;

public:
    cua_hang();
    void nhap_thong_tin();
    void hien_thi_header() const;
};

cua_hang::cua_hang() {
    ten_cua_hang = "TEN DOANH NGHIEP / CUA HANG";
    dia_chi = "Quan Le Chan, Hai Phong";
    dien_thoai = "0225 3888 999";
    ma_so_thue = "0201234567";
    website = "www.cuahang.vn";
    email = "lienhe@cuahang.vn";
}

void cua_hang::nhap_thong_tin() {
    cout << "\n--- CAP NHAT THONG TIN CUA HANG ---\n";
    ten_cua_hang = nhap_chuoi("Ten doanh nghiep / cua hang: ");
    dia_chi = nhap_chuoi("Dia chi: ");
    dien_thoai = nhap_chuoi("Dien thoai: ");
    ma_so_thue = nhap_chuoi("Ma so thue (MST): ");
    website = nhap_chuoi("Website: ");
    email = nhap_chuoi("Email: ");
}

void cua_hang::hien_thi_header() const {
    cout << "====================================================================================\n";
    cout << setw(55) << right << ten_cua_hang << "\n";
    cout << "  Dia chi: " << left << setw(35) << dia_chi
        << " | DT: " << setw(15) << dien_thoai << " | MST: " << ma_so_thue << "\n";
    cout << "  Website: " << left << setw(35) << website
        << " | Email: " << email << "\n";
    cout << "====================================================================================\n";
}

class khach_hang {
private:
    string ho_ten;
    string dia_chi;
    string dien_thoai;
    string ma_so_thue;

public:
    khach_hang();
    void nhap_thong_tin();
    string lay_ho_ten() const;
    string lay_dia_chi() const;
    string lay_dien_thoai() const;
    string lay_mst() const;
};

khach_hang::khach_hang() : ho_ten(""), dia_chi(""), dien_thoai(""), ma_so_thue("") {}

void khach_hang::nhap_thong_tin() {
    ho_ten = nhap_chuoi("Ban cho (Ho ten khach hang): ");
    dia_chi = nhap_chuoi("Dia chi khach hang: ");
    dien_thoai = nhap_chuoi("Dien thoai khach hang: ");
    ma_so_thue = nhap_chuoi("MST khach hang (bo trong neu khong co): ");
}

string khach_hang::lay_ho_ten() const { return ho_ten; }
string khach_hang::lay_dia_chi() const { return dia_chi; }
string khach_hang::lay_dien_thoai() const { return dien_thoai; }
string khach_hang::lay_mst() const { return ma_so_thue; }

class mat_hang {
private:
    string ten_hang;
    string don_vi_tinh;
    int so_luong;
    double don_gia;

public:
    mat_hang();
    mat_hang(string ten, string dvt, int sl, double gia);
    void nhap_thong_tin();
    double tinh_thanh_tien() const;
    void hien_thi_dong(int stt) const;
};

mat_hang::mat_hang() : ten_hang(""), don_vi_tinh(""), so_luong(0), don_gia(0.0) {}

mat_hang::mat_hang(string ten, string dvt, int sl, double gia)
    : ten_hang(ten), don_vi_tinh(dvt), so_luong(sl), don_gia(gia) {
}

void mat_hang::nhap_thong_tin() {
    ten_hang = nhap_chuoi("  Ten hang hoa / dich vu: ");
    don_vi_tinh = nhap_chuoi("  Don vi tinh (Cai, Chiec, Bo...): ");
    cout << "  So luong: "; so_luong = nhap_so_nguyen(1);
    cout << "  Don gia (VND): "; don_gia = nhap_so_thuc(0);
}

double mat_hang::tinh_thanh_tien() const {
    return so_luong * don_gia;
}

void mat_hang::hien_thi_dong(int stt) const {
    cout << "| " << left << setw(4) << stt
        << "| " << left << setw(32) << ten_hang
        << "| " << left << setw(7) << don_vi_tinh
        << "| " << right << setw(5) << so_luong
        << " | " << right << setw(11) << fixed << setprecision(0) << don_gia
        << " | " << right << setw(12) << fixed << setprecision(0) << tinh_thanh_tien() << " |\n";
}

class hoa_don {
private:
    string so_hd;
    string ngay_lap;
    khach_hang khach;

    int suc_chua;
    int so_luong_hang;
    mat_hang** ds_hang;

    double phan_tram_gtgt;
    string hinh_thuc_thanh_toan;
    string tien_bang_chu;
    string ghi_chu;

    void mo_rong_danh_sach();

public:
    hoa_don();
    ~hoa_don();
    hoa_don(const hoa_don& khac);
    hoa_don& operator=(const hoa_don& khac);

    string lay_so_hd() const;
    void nhap_hoa_don();
    double tinh_cong_tien_hang() const;
    double tinh_tien_thue() const;
    double tinh_tong_thanh_toan() const;
    void in_hoa_don(const cua_hang& ch) const;
};

hoa_don::hoa_don() {
    so_hd = "";
    ngay_lap = "";
    suc_chua = 5;
    so_luong_hang = 0;
    ds_hang = new mat_hang * [suc_chua];
    for (int i = 0; i < suc_chua; ++i) ds_hang[i] = nullptr;
    phan_tram_gtgt = 0.0;
    hinh_thuc_thanh_toan = "Tien mat";
    tien_bang_chu = "";
    ghi_chu = "";
}

hoa_don::~hoa_don() {
    for (int i = 0; i < so_luong_hang; ++i) {
        delete ds_hang[i];
    }
    delete[] ds_hang;
}

hoa_don::hoa_don(const hoa_don& khac) {
    so_hd = khac.so_hd;
    ngay_lap = khac.ngay_lap;
    khach = khac.khach;
    suc_chua = khac.suc_chua;
    so_luong_hang = khac.so_luong_hang;
    phan_tram_gtgt = khac.phan_tram_gtgt;
    hinh_thuc_thanh_toan = khac.hinh_thuc_thanh_toan;
    tien_bang_chu = khac.tien_bang_chu;
    ghi_chu = khac.ghi_chu;

    ds_hang = new mat_hang * [suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        if (i < so_luong_hang && khac.ds_hang[i] != nullptr) {
            ds_hang[i] = new mat_hang(*(khac.ds_hang[i]));
        }
        else {
            ds_hang[i] = nullptr;
        }
    }
}

hoa_don& hoa_don::operator=(const hoa_don& khac) {
    if (this == &khac) return *this;

    for (int i = 0; i < so_luong_hang; ++i) delete ds_hang[i];
    delete[] ds_hang;

    so_hd = khac.so_hd;
    ngay_lap = khac.ngay_lap;
    khach = khac.khach;
    suc_chua = khac.suc_chua;
    so_luong_hang = khac.so_luong_hang;
    phan_tram_gtgt = khac.phan_tram_gtgt;
    hinh_thuc_thanh_toan = khac.hinh_thuc_thanh_toan;
    tien_bang_chu = khac.tien_bang_chu;
    ghi_chu = khac.ghi_chu;

    ds_hang = new mat_hang * [suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        if (i < so_luong_hang && khac.ds_hang[i] != nullptr) {
            ds_hang[i] = new mat_hang(*(khac.ds_hang[i]));
        }
        else {
            ds_hang[i] = nullptr;
        }
    }
    return *this;
}

void hoa_don::mo_rong_danh_sach() {
    int suc_chua_moi = suc_chua * 2;
    mat_hang** ds_moi = new mat_hang * [suc_chua_moi];
    for (int i = 0; i < so_luong_hang; ++i) ds_moi[i] = ds_hang[i];
    for (int i = so_luong_hang; i < suc_chua_moi; ++i) ds_moi[i] = nullptr;
    delete[] ds_hang;
    ds_hang = ds_moi;
    suc_chua = suc_chua_moi;
}

string hoa_don::lay_so_hd() const { return so_hd; }

void hoa_don::nhap_hoa_don() {
    cout << "\n--- NHAP THONG TIN HOA DON BAN HANG ---\n";
    so_hd = nhap_chuoi("So HD (VD: BH-2026-0001): ");
    ngay_lap = nhap_chuoi("Ngay lap (dd/mm/yyyy): ");
    khach.nhap_thong_tin();

    cout << "Nhap so luong mat hang trong hoa don: ";
    int n = nhap_so_nguyen(1, 50);

    for (int i = 0; i < n; ++i) {
        cout << "* Mat hang thu " << i + 1 << ":\n";
        if (so_luong_hang >= suc_chua) mo_rong_danh_sach();
        mat_hang* mh = new mat_hang();
        mh->nhap_thong_tin();
        ds_hang[so_luong_hang++] = mh;
    }

    cout << "Thue GTGT (% - nhap 0 neu khong thue): ";
    phan_tram_gtgt = nhap_so_thuc(0.0);

    cout << "Hinh thuc thanh toan (1. Tien mat | 2. Chuyen khoan | 3. Quet the | 4. Khac): ";
    int chon_tt = nhap_so_nguyen(1, 4);
    if (chon_tt == 1) hinh_thuc_thanh_toan = "[x] Tien mat  [ ] Chuyen khoan  [ ] Quet the  [ ] Khac";
    else if (chon_tt == 2) hinh_thuc_thanh_toan = "[ ] Tien mat  [x] Chuyen khoan  [ ] Quet the  [ ] Khac";
    else if (chon_tt == 3) hinh_thuc_thanh_toan = "[ ] Tien mat  [ ] Chuyen khoan  [x] Quet the  [ ] Khac";
    else hinh_thuc_thanh_toan = "[ ] Tien mat  [ ] Chuyen khoan  [ ] Quet the  [x] Khac";

    tien_bang_chu = nhap_chuoi("So tien viet bang chu: ");
    ghi_chu = nhap_chuoi("Ghi chu them: ");
}

double hoa_don::tinh_cong_tien_hang() const {
    double tong = 0.0;
    for (int i = 0; i < so_luong_hang; ++i) {
        if (ds_hang[i] != nullptr) tong += ds_hang[i]->tinh_thanh_tien();
    }
    return tong;
}

double hoa_don::tinh_tien_thue() const {
    return tinh_cong_tien_hang() * (phan_tram_gtgt / 100.0);
}

double hoa_don::tinh_tong_thanh_toan() const {
    return tinh_cong_tien_hang() + tinh_tien_thue();
}

void hoa_don::in_hoa_don(const cua_hang& ch) const {
    cout << "\n";
    ch.hien_thi_header();
    cout << "  So HD: " << left << setw(42) << so_hd << "Ngay: " << ngay_lap << "\n";
    cout << "  Ban cho: " << khach.lay_ho_ten() << "\n";
    cout << "  Dia chi: " << khach.lay_dia_chi() << "\n";
    cout << "  Dien thoai: " << left << setw(37) << khach.lay_dien_thoai()
        << "MST: " << khach.lay_mst() << "\n";
    cout << "------------------------------------------------------------------------------------\n";
    cout << "| STT | Ten hang hoa / dich vu          | DVT    |  SL   |   Don gia   |  Thanh tien  |\n";
    cout << "------------------------------------------------------------------------------------\n";

    for (int i = 0; i < so_luong_hang; ++i) {
        if (ds_hang[i] != nullptr) {
            ds_hang[i]->hien_thi_dong(i + 1);
        }
    }

    for (int i = so_luong_hang; i < 15; ++i) {
        cout << "| " << left << setw(4) << i + 1
            << "| " << setw(32) << ""
            << "| " << setw(7) << ""
            << "| " << setw(5) << ""
            << " | " << setw(11) << ""
            << " | " << setw(12) << "" << " |\n";
    }
    cout << "------------------------------------------------------------------------------------\n";

    cout << setw(68) << right << "Cong tien hang: "
        << setw(14) << right << fixed << setprecision(0) << tinh_cong_tien_hang() << "\n";
    cout << "  Thue GTGT (%): " << left << setw(33) << phan_tram_gtgt
        << setw(18) << right << "Tien thue: "
        << setw(14) << right << fixed << setprecision(0) << tinh_tien_thue() << "\n";
    cout << "------------------------------------------------------------------------------------\n";
    cout << setw(68) << right << "TONG THANH TOAN: "
        << setw(14) << right << fixed << setprecision(0) << tinh_tong_thanh_toan() << "\n";
    cout << "====================================================================================\n";
    cout << "  Bang chu: " << tien_bang_chu << "\n";
    cout << "  Thanh toan: " << hinh_thuc_thanh_toan << "\n";
    cout << "  Ghi chu: " << ghi_chu << "\n";
    cout << "====================================================================================\n";
}

class he_thong_hoa_don {
private:
    cua_hang thong_tin_ch;
    int suc_chua_hd;
    int so_hd_hien_tai;
    hoa_don** ds_hoa_don;

    void mo_rong_hd();

public:
    he_thong_hoa_don();
    ~he_thong_hoa_don();
    void chay_menu();
};

he_thong_hoa_don::he_thong_hoa_don() {
    suc_chua_hd = 5;
    so_hd_hien_tai = 0;
    ds_hoa_don = new hoa_don * [suc_chua_hd];
    for (int i = 0; i < suc_chua_hd; ++i) ds_hoa_don[i] = nullptr;
}

he_thong_hoa_don::~he_thong_hoa_don() {
    for (int i = 0; i < so_hd_hien_tai; ++i) delete ds_hoa_don[i];
    delete[] ds_hoa_don;
}

void he_thong_hoa_don::mo_rong_hd() {
    int suc_chua_moi = suc_chua_hd * 2;
    hoa_don** ds_moi = new hoa_don * [suc_chua_moi];
    for (int i = 0; i < so_hd_hien_tai; ++i) ds_moi[i] = ds_hoa_don[i];
    for (int i = so_hd_hien_tai; i < suc_chua_moi; ++i) ds_moi[i] = nullptr;
    delete[] ds_hoa_don;
    ds_hoa_don = ds_moi;
    suc_chua_hd = suc_chua_moi;
}

void he_thong_hoa_don::chay_menu() {
    int chon;
    while (true) {
        cout << "\n===== HE THONG QUAN LY HOA DON BAN HANG =====\n";
        cout << "1. Thiet lap thong tin Doanh nghiep / Cua hang\n";
        cout << "2. Tao va in Hoa don ban hang moi\n";
        cout << "3. Xem danh sach cac Hoa don da lap\n";
        cout << "4. Tim va in lai Hoa don theo So HD\n";
        cout << "5. Thoat chuong trinh\n";
        cout << "Chon chuc nang (1-5): ";

        chon = nhap_so_nguyen(1, 5);

        switch (chon) {
        case 1:
            thong_tin_ch.nhap_thong_tin();
            cout << "[+] Da cap nhat thong tin cua hang!\n";
            break;
        case 2: {
            if (so_hd_hien_tai >= suc_chua_hd) mo_rong_hd();
            hoa_don* hd_moi = new hoa_don();
            hd_moi->nhap_hoa_don();
            ds_hoa_don[so_hd_hien_tai++] = hd_moi;

            cout << "\n[+] Da luu hoa don thanh cong! Ban in chi tiet:\n";
            hd_moi->in_hoa_don(thong_tin_ch);
            break;
        }
        case 3: {
            if (so_hd_hien_tai == 0) {
                cout << "Chua co hoa don nao trong he thong.\n";
                break;
            }
            cout << "\n--- DANH SACH HOA DON DA LAP ---\n";
            for (int i = 0; i < so_hd_hien_tai; ++i) {
                cout << i + 1 << ". So HD: " << ds_hoa_don[i]->lay_so_hd()
                    << " | Tong thanh toan: " << fixed << setprecision(0)
                    << ds_hoa_don[i]->tinh_tong_thanh_toan() << " VND\n";
            }
            break;
        }
        case 4: {
            string ma_tim = nhap_chuoi("Nhap So HD can in lai: ");
            bool thay = false;
            for (int i = 0; i < so_hd_hien_tai; ++i) {
                if (ds_hoa_don[i]->lay_so_hd() == ma_tim) {
                    ds_hoa_don[i]->in_hoa_don(thong_tin_ch);
                    thay = true;
                    break;
                }
            }
            if (!thay) cout << "[-] Khong tim thay hoa don co ma: " << ma_tim << "\n";
            break;
        }
        case 5:
            cout << "Dang thoat va don dep bo nho...\n";
            return;
        }
    }
}

int main() {
    he_thong_hoa_don he_thong;
    he_thong.chay_menu();
    return 0;
}