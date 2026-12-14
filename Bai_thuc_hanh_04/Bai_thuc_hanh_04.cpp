#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <cctype>
using namespace std;

int nhap_so_nguyen(int min_val = -2147483648, int max_val = 2147483647) {
    int gia_tri;
    while (true) {
        if (cin >> gia_tri && cin.peek() == '\n') {
            if (gia_tri >= min_val && gia_tri <= max_val) {
                return gia_tri;
            }
            else {
                cout << "Gia tri phai nam trong khoang [" << min_val << ".." << max_val << "]. Nhap lai: ";
            }
        }
        else {
            cout << "Loi kieu du lieu (chi nhap so nguyen). Vui long nhap lai: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

string chuan_hoa_loai(string loai) {
    if (loai.empty()) return "";
    for (size_t i = 0; i < loai.length(); ++i) {
        loai[i] = tolower(loai[i]);
    }
    loai[0] = toupper(loai[0]);
    return loai;
}

bool kiem_tra_loai_xe(string& loai) {
    loai = chuan_hoa_loai(loai);
    return (loai == "Car" || loai == "Motorcycle" || loai == "Bicycle");
}

class phuong_tien {
protected:
    int ma_xe;
    int gio_vao;
    int tg_do;
    double tinh_phi_theo_don_gia(double gia) const {
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
        double tong = 0;
        for (int h = 0; h < tg_do; h++) {
            if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
            else       tong += gia * 0.90;
        }
        return tong;
    }

public:
    phuong_tien();
    phuong_tien(int ma, int gio, int tg);
    virtual ~phuong_tien() {}

    int lay_ma_xe() const;
    virtual string lay_loai_xe() const;
    virtual double tinh_phi() const;
    virtual void hien_thi() const;
    virtual phuong_tien* nhan_ban() const = 0;
};

phuong_tien::phuong_tien() : ma_xe(0), gio_vao(0), tg_do(0) {}

phuong_tien::phuong_tien(int ma, int gio, int tg)
    : ma_xe(ma), gio_vao(gio), tg_do(tg) {
}

int phuong_tien::lay_ma_xe() const { return ma_xe; }

class Car : public phuong_tien {
private:
    int so_cho+ngoi;

public:
    Car(int ma, int gio, int tg, int so_cho) : phuong_tien(ma, gio, tg), so_cho_ngoi(so_cho) {}
    
	string lay_loai_xe() const override { return "Car"; }
	double tinh_phi() const override { return tinh_phi_theo_don_gia(6.0); }
	void hien_thi() const override {
        hien_thi_chung();
        cout << "  ID: " << ma_xe << " | Car (" << so_cho_ngoi << " cho)" << " | " << gio_vao << "h | " << tg_do << "h" << "| Phi: $" << fixed << setpricision(2) << tinh_phi() << "\n";
    }
    
    phuong_tien* nhan_ban() const override{ return new Car(*this); }
    
};

class Motorcycle : public phuong_tien {
private:
    int dung_tich_xi_lanh;

public:
    Motorcycle(int ma, int gio, int tg, int phan_khoi) : phuong_tien(ma, gio, tg), dung_tich_xi_lanh(phan_khoi) {}
    
    string lay_loai_xe() const override { return "Motorcycle"; }
    double tinh_phi() const override { return tinh_phi_theo_don_gia(4.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << "  ID: " << ma_xe << " | Motorcycle (" << dung_tich_xi_lanh << " cc)" << " | " << gio_vao << "h | " << tg_do << "h" << "| Phi: $" << fixed << setpricision(2) << tinh_phi() << "\n";
    }
    
    phuong_tien* nhan_ban() const override{ return new Motorcycle(*this); }
    
};

class Bicycle : public phuong_tien {
private:
    bool la_xe_dien;

public:
    Bicycle(int ma, int gio, int tg, bool xe_dien) : phuong_tien(ma, gio, tg), la_xe_dien(xe_dien) {}
    
    string lay_loai_xe() const override { return "Bicycle"; }
    double tinh_phi() const override { return tinh_phi_theo_don_gia(2.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << "  ID: " << ma_xe << " | Bicycle (" << (la_xe_dien ? "Xa dap dien" : "Xe dap thuong" << ")" << " | " << gio_vao << "h | " << tg_do << "h" << "| Phi: $" << fixed << setpricision(2) << tinh_phi() << "\n";
    }
    
    phuong_tien* nhan_ban() const override{ return new Bicycle(*this); }
    
};

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int suc_chua;
    int so_xe_hien_tai;
    phuong_tien** mang_xe;

    void mo_rong_suc_chua(int suc_chua_moi);

public:
    bai_xe();
    bai_xe(int ma, char kt);

    ~bai_xe();
    bai_xe(const bai_xe& khac);
    bai_xe& operator=(const bai_xe& khac);

    int lay_ma() const;
    bool day_chua() const;
    bool them(const phuong_tien* v);
    int tim_vi_tri_xe(int ma_xe) const;
    bool xoa(int ma_xe);
    bool chua(int ma_xe) const;
    void hien_thi() const;
    void hien_thi_theo_loai(const string& loai) const;
    bool co_loai(const string& loai, int& dem, double& tong) const;
};

bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), suc_chua(1), so_xe_hien_tai(0) {
    mang_xe = new phuong_tien * [suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        mang_xe[i] = nullptr;
    }
}

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), so_xe_hien_tai(0) {
    suc_chua = (kich_thuoc == 'S') ? 1 : (kich_thuoc == 'M') ? 2 : 3;
    mang_xe = new phuong_tien * [suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        mang_xe[i] = nullptr;
    }
}

bai_xe::~bai_xe() {
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        delete mang_xe[i];
        mang_xe[i] = nullptr;
    }
    delete[] mang_xe;
    mang_xe = nullptr;
}

bai_xe::bai_xe(const bai_xe& khac)
    : ma_bai(khac.ma_bai), kich_thuoc(khac.kich_thuoc),
    suc_chua(khac.suc_chua), so_xe_hien_tai(khac.so_xe_hien_tai) {
    mang_xe = new phuong_tien * [suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        if (i < so_xe_hien_tai && khac.mang_xe[i] != nullptr) {
            mang_xe[i] = khac.mang_xe[i] -> nhan_ban();
        }
        else {
            mang_xe[i] = nullptr;
        }
    }
}

bai_xe& bai_xe::operator=(const bai_xe& khac) {
    if (this == &khac) return *this;
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        delete mang_xe[i];
    }
    delete[] mang_xe;

    ma_bai = khac.ma_bai;
    kich_thuoc = khac.kich_thuoc;
    suc_chua = khac.suc_chua;
    so_xe_hien_tai = khac.so_xe_hien_tai;

    mang_xe = new phuong_tien * [suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        if (i < so_xe_hien_tai && khac.mang_xe[i] != nullptr) {
            mang_xe[i] = khac.mang_xe[i] -> nhan_ban();
        }
        else {
            mang_xe[i] = nullptr;
        }
    }
    return *this;
}

void bai_xe::mo_rong_suc_chua(int suc_chua_moi) {
    phuong_tien** mang_moi = new phuong_tien * [suc_chua_moi];
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        mang_moi[i] = mang_xe[i];
    }
    for (int i = so_xe_hien_tai; i < suc_chua_moi; ++i) {
        mang_moi[i] = nullptr;
    }
    delete[] mang_xe;
    mang_xe = mang_moi;
    suc_chua = suc_chua_moi;
}

int bai_xe::lay_ma() const { return ma_bai; }

bool bai_xe::day_chua() const {
    return so_xe_hien_tai >= suc_chua;
}

bool bai_xe::them(const phuong_tien* v) {
    if (day_chua()) {
        mo_rong_suc_chua(suc_chua * 2);
    }
    mang_xe[so_xe_hien_tai] = v;
    so_xe_hien_tai++;
    return true;
}

int bai_xe::tim_vi_tri_xe(int ma_xe) const {
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (mang_xe[i] != nullptr && mang_xe[i]->lay_ma_xe() == ma_xe) {
            return i;
        }
    }
    return -1;
}

bool bai_xe::xoa(int ma_xe) {
    int vi_tri = tim_vi_tri_xe(ma_xe);
    if (vi_tri == -1) return false;

    delete mang_xe[vi_tri];

    for (int i = vi_tri; i < so_xe_hien_tai - 1; ++i) {
        mang_xe[i] = mang_xe[i + 1];
    }

    mang_xe[so_xe_hien_tai - 1] = nullptr;
    so_xe_hien_tai--;
    return true;
}

bool bai_xe::chua(int ma_xe) const {
    return tim_vi_tri_xe(ma_xe) != -1;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
        << so_xe_hien_tai << "/" << suc_chua << " xe (Suc chua dong)\n";
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (mang_xe[i] != nullptr) {
            mang_xe[i]->hien_thi();
        }
    }
}

void bai_xe::hien_thi_theo_loai(const string& loai) const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "]:\n";
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (mang_xe[i] != nullptr && mang_xe[i]->lay_loai_xe() == loai) {
            mang_xe[i]->hien_thi();
        }
    }
}

bool bai_xe::co_loai(const string& loai, int& dem, double& tong) const {
    dem = 0; tong = 0;
    for (int i = 0; i < so_xe_hien_tai; ++i) {
        if (mang_xe[i] != nullptr && mang_xe[i]->lay_loai_xe() == loai) {
            ++dem;
            tong += mang_xe[i]->tinh_phi();
        }
    }
    return dem > 0;
}

class SystemInterface {
private:
    int suc_chua_he_thong;
    int so_bai_hien_tai;
    bai_xe** mang_bai;

    void mo_rong_he_thong(int suc_chua_moi);

public:
    SystemInterface();

    ~SystemInterface();
    SystemInterface(const SystemInterface& khac);
    SystemInterface& operator=(const SystemInterface& khac);

    void runMenu();
    bool kiem_tra_trung_ma_bai(int ma) const;
    bool kiem_tra_trung_ma_xe(int ma) const;
    int tao_ma_ngau_nhien() const;
};

SystemInterface::SystemInterface() : suc_chua_he_thong(5), so_bai_hien_tai(0) {
    srand(time(NULL));
    mang_bai = new bai_xe * [suc_chua_he_thong];
    for (int i = 0; i < suc_chua_he_thong; ++i) {
        mang_bai[i] = nullptr;
    }
}

SystemInterface::~SystemInterface() {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        delete mang_bai[i];
        mang_bai[i] = nullptr;
    }
    delete[] mang_bai;
    mang_bai = nullptr;
}

SystemInterface::SystemInterface(const SystemInterface& khac)
    : suc_chua_he_thong(khac.suc_chua_he_thong), so_bai_hien_tai(khac.so_bai_hien_tai) {
    mang_bai = new bai_xe * [suc_chua_he_thong];
    for (int i = 0; i < suc_chua_he_thong; ++i) {
        if (i < so_bai_hien_tai && khac.mang_bai[i] != nullptr) {
            mang_bai[i] = new bai_xe(*(khac.mang_bai[i]));
        }
        else {
            mang_bai[i] = nullptr;
        }
    }
}

SystemInterface& SystemInterface::operator=(const SystemInterface& khac) {
    if (this == &khac) return *this;

    for (int i = 0; i < so_bai_hien_tai; ++i) {
        delete mang_bai[i];
    }
    delete[] mang_bai;

    suc_chua_he_thong = khac.suc_chua_he_thong;
    so_bai_hien_tai = khac.so_bai_hien_tai;

    mang_bai = new bai_xe * [suc_chua_he_thong];
    for (int i = 0; i < suc_chua_he_thong; ++i) {
        if (i < so_bai_hien_tai && khac.mang_bai[i] != nullptr) {
            mang_bai[i] = new bai_xe(*(khac.mang_bai[i]));
        }
        else {
            mang_bai[i] = nullptr;
        }
    }
    return *this;
}

void SystemInterface::mo_rong_he_thong(int suc_chua_moi) {
    bai_xe** mang_moi = new bai_xe * [suc_chua_moi];
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        mang_moi[i] = mang_bai[i];
    }
    for (int i = so_bai_hien_tai; i < suc_chua_moi; ++i) {
        mang_moi[i] = nullptr;
    }
    delete[] mang_bai;
    mang_bai = mang_moi;
    suc_chua_he_thong = suc_chua_moi;
    cout << "[He thong] Da mo rong suc chua toi da len " << suc_chua_he_thong << " bai do!\n";
}

bool SystemInterface::kiem_tra_trung_ma_bai(int ma) const {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        if (mang_bai[i] != nullptr && mang_bai[i]->lay_ma() == ma) return true;
    }
    return false;
}

bool SystemInterface::kiem_tra_trung_ma_xe(int ma) const {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        if (mang_bai[i] != nullptr && mang_bai[i]->chua(ma)) return true;
    }
    return false;
}

int SystemInterface::tao_ma_ngau_nhien() const {
    return rand() % 9000 + 1000;
}

void SystemInterface::runMenu() {
    int chon;
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE (GIAI DOAN 3 - BO NHO DONG) =====\n";
        cout << "1. Tao bai do (Tu dong mo rong)\n";
        cout << "2. Them xe (Tu dong xep bai & co gian)\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Thoat (Giai phong Heap)\n";
        cout << "Chon: ";

        chon = nhap_so_nguyen();

        switch (chon) {
        case 1: {
            if (so_bai_hien_tai >= suc_chua_he_thong) {
                mo_rong_he_thong(suc_chua_he_thong * 2);
            }
            cout << "Ma bai: "; int ma = nhap_so_nguyen();
            if (kiem_tra_trung_ma_bai(ma)) {
                cout << "Canh bao: ID da ton tai! ";
                ma = tao_ma_ngau_nhien();
                cout << "He thong tu dong gan ID ngau nhien: " << ma << "\n";
            }

            char kt;
            while (true) {
                cout << "Kich thuoc (S/M/L): "; cin >> kt;
                kt = toupper(kt);
                if ((kt == 'S' || kt == 'M' || kt == 'L') && cin.peek() == '\n') {
                    break;
                }
                cout << "Kich thuoc khong hop le. Vui long nhap S, M hoac L!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            mang_bai[so_bai_hien_tai] = new bai_xe(ma, kt);
            so_bai_hien_tai++;
            cout << "Da tao bai " << ma << "\n";
            break;
        }
        case 2: {
            if (so_bai_hien_tai == 0) {
                cout << "He thong hien chua co bai do nao. Vui long tao truoc!\n";
                break;
            }

            cout << "Ma xe: "; int ma = nhap_so_nguyen();
            if (kiem_tra_trung_ma_xe(ma)) {
                cout << "Canh bao: Ma xe da co trong he thong! ";
                ma = tao_ma_ngau_nhien();
                cout << "He thong tu dong gan ID ngau nhien: " << ma << "\n";
            }

            
            
            cout << "Gio vao (0-23): "; int gio = nhap_so_nguyen(0, 23);
            cout << "Thoi luong (1-23): "; int tg = nhap_so_nguyen(1, 23);
            
            
            

            

            phuong_tien v(ma, loai, gio, tg);
            bool ok = false;

            for (int i = 0; i < so_bai_hien_tai; ++i) {
                if (mang_bai[i] != nullptr && !mang_bai[i]->day_chua()) {
                    mang_bai[i]->them(v);
                    ok = true;
                    break;
                }
            }

            if (!ok && mang_bai[0] != nullptr) {
                mang_bai[0]->them(v);
                cout << "[Thong bao] Cac bai da dat suc chua chuan. Tu dong mo rong Bai "
                    << mang_bai[0]->lay_ma() << " de nhan xe!\n";
                ok = true;
            }

            if (ok) {
                cout << "Da them xe " << ma << " | Phi: $" << fixed << setprecision(2) << v.tinh_phi() << "\n";
            }
            break;
        }
        case 3: {
            cout << "Ma bai can xoa: "; int ma = nhap_so_nguyen();
            bool xoa_ok = false;

            for (int i = 0; i < so_bai_hien_tai; ++i) {
                if (mang_bai[i] != nullptr && mang_bai[i]->lay_ma() == ma) {
                    delete mang_bai[i];
                    for (int j = i; j < so_bai_hien_tai - 1; ++j) {
                        mang_bai[j] = mang_bai[j + 1];
                    }
                    mang_bai[so_bai_hien_tai - 1] = nullptr;
                    so_bai_hien_tai--;
                    xoa_ok = true;
                    cout << "Da xoa bai " << ma << " va giai phong bo nho!\n";
                    break;
                }
            }

            if (!xoa_ok) cout << "Khong tim thay bai " << ma << "\n";
            break;
        }
        case 4: {
            cout << "Ma xe can lay ra: "; int ma = nhap_so_nguyen();
            bool xoa_ok = false;

            for (int i = 0; i < so_bai_hien_tai; ++i) {
                if (mang_bai[i] != nullptr && mang_bai[i]->xoa(ma)) {
                    xoa_ok = true;
                    cout << "Da lay xe ra va giai phong bo nho!\n";
                    break;
                }
            }

            if (!xoa_ok) cout << "Khong tim thay xe tren he thong\n";
            break;
        }
        case 5: {
            if (so_bai_hien_tai == 0) {
                cout << "Khong co bai do nao de hien thi.\n";
            }
            for (int i = 0; i < so_bai_hien_tai; ++i) {
                if (mang_bai[i] != nullptr) {
                    mang_bai[i]->hien_thi();
                }
            }
            break;
        }
        case 6: {
            cout << "Ma bai: "; int ma = nhap_so_nguyen();
            bool tim_thay = false;

            for (int i = 0; i < so_bai_hien_tai; ++i) {
                if (mang_bai[i] != nullptr && mang_bai[i]->lay_ma() == ma) {
                    mang_bai[i]->hien_thi();
                    tim_thay = true;
                    break;
                }
            }

            if (!tim_thay) cout << "Khong tim thay bai do\n";
            break;
        }
        case 7: {
            string loai;
            while (true) {
                cout << "Loai xe (Car/Motorcycle/Bicycle): "; cin >> loai;
                if (kiem_tra_loai_xe(loai)) {
                    break;
                }
                cout << "Loai xe khong hop le, vui long nhap lai.\n";
            }

            int dem; double tong;
            bool co_xe_nao = false;
            for (int i = 0; i < so_bai_hien_tai; ++i) {
                if (mang_bai[i] != nullptr && mang_bai[i]->co_loai(loai, dem, tong)) {
                    mang_bai[i]->hien_thi_theo_loai(loai);
                    co_xe_nao = true;
                }
            }
            if (!co_xe_nao) {
                cout << "Khong tim thay xe loai " << loai << " trong he thong.\n";
            }
            break;
        }
        case 8: {
            string loai_arr[3] = { "Car", "Motorcycle", "Bicycle" };
            cout << "\n--- BAO CAO PHI TRUNG BINH TOAN HE THONG ---\n";
            for (int t = 0; t < 3; ++t) {
                int dem = 0; double tong = 0;
                for (int i = 0; i < so_bai_hien_tai; ++i) {
                    int d; double s;
                    if (mang_bai[i] != nullptr && mang_bai[i]->co_loai(loai_arr[t], d, s)) {
                        dem += d;
                        tong += s;
                    }
                }
                cout << loai_arr[t] << ": ";
                if (dem == 0) cout << "khong co xe\n";
                else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
            }
            break;
        }
        case 9:
            cout << "Dang thoat va don dep bo nho Heap...\n";
            return;
        default:
            cout << "Lua chon khong hop le!\n";
            break;
        }
    }
}

int main() {
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
