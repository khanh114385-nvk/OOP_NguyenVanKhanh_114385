#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <cctype>

using namespace std;

class phuong_tien {
protected:
    int ma_xe;
    int gio_vao;
    int tg_do;

public:
    phuong_tien();
    phuong_tien(int ma, int gio, int thoi_gian_do);
    virtual ~phuong_tien() {}

    int lay_ma_xe() const;
    int lay_gio_vao() const;
    int lay_tg_do() const;

    void dat_ma_xe(int ma);
    void dat_gio_vao(int gio);
    void dat_tg_do(int thoi_gian_do);

    virtual double tinh_phi() const = 0;
    virtual void hien_thi() const = 0;
    virtual string lay_loai_xe() const = 0;
    virtual phuong_tien* sao_chep() const = 0;
};

phuong_tien::phuong_tien() : ma_xe(0), gio_vao(0), tg_do(0) {}

phuong_tien::phuong_tien(int ma, int gio, int thoi_gian_do)
    : ma_xe(ma), gio_vao(gio), tg_do(thoi_gian_do) {}

int phuong_tien::lay_ma_xe() const { return ma_xe; }
int phuong_tien::lay_gio_vao() const { return gio_vao; }
int phuong_tien::lay_tg_do() const { return tg_do; }

void phuong_tien::dat_ma_xe(int ma) { ma_xe = ma; }
void phuong_tien::dat_gio_vao(int gio) { gio_vao = gio; }
void phuong_tien::dat_tg_do(int thoi_gian_do) { tg_do = thoi_gian_do; }

class Car : public phuong_tien {
private:
    int so_cho_ngoi;

public:
    Car(int ma, int gio, int thoi_gian_do, int cho_ngoi);
    ~Car() override {}

    double tinh_phi() const override;
    void hien_thi() const override;
    string lay_loai_xe() const override;
    phuong_tien* sao_chep() const override;
};

Car::Car(int ma, int gio, int thoi_gian_do, int cho_ngoi)
    : phuong_tien(ma, gio, thoi_gian_do), so_cho_ngoi(cho_ngoi) {}

double Car::tinh_phi() const {
    double gia = 6.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double tong = 0;
    for (int gio = 0; gio < tg_do; gio++) {
        if (gio < 2) {
            tong += cao_diem ? (gia * 1.30) : (gia * 0.95);
        } else {
            tong += gia * 0.90;
        }
    }
    return tong;
}

void Car::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << lay_loai_xe()
         << " | So cho: " << so_cho_ngoi
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << fixed << setprecision(2) << tinh_phi() << "\n";
}

string Car::lay_loai_xe() const { return "Car"; }

phuong_tien* Car::sao_chep() const { return new Car(*this); }

class Motorcycle : public phuong_tien {
private:
    int dung_tich_xi_lanh;

public:
    Motorcycle(int ma, int gio, int thoi_gian_do, int phan_khoi);
    ~Motorcycle() override {}

    double tinh_phi() const override;
    void hien_thi() const override;
    string lay_loai_xe() const override;
    phuong_tien* sao_chep() const override;
};

Motorcycle::Motorcycle(int ma, int gio, int thoi_gian_do, int phan_khoi)
    : phuong_tien(ma, gio, thoi_gian_do), dung_tich_xi_lanh(phan_khoi) {}

double Motorcycle::tinh_phi() const {
    double gia = 4.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double tong = 0;
    for (int gio = 0; gio < tg_do; gio++) {
        if (gio < 2) {
            tong += cao_diem ? (gia * 1.30) : (gia * 0.95);
        } else {
            tong += gia * 0.90;
        }
    }
    return tong;
}

void Motorcycle::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << lay_loai_xe()
         << " | Phan khoi: " << dung_tich_xi_lanh << "cc"
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << fixed << setprecision(2) << tinh_phi() << "\n";
}

string Motorcycle::lay_loai_xe() const { return "Motorcycle"; }

phuong_tien* Motorcycle::sao_chep() const { return new Motorcycle(*this); }

class Bicycle : public phuong_tien {
private:
    bool la_xe_dien;

public:
    Bicycle(int ma, int gio, int thoi_gian_do, bool xe_dien);
    ~Bicycle() override {}

    double tinh_phi() const override;
    void hien_thi() const override;
    string lay_loai_xe() const override;
    phuong_tien* sao_chep() const override;
};

Bicycle::Bicycle(int ma, int gio, int thoi_gian_do, bool xe_dien)
    : phuong_tien(ma, gio, thoi_gian_do), la_xe_dien(xe_dien) {}

double Bicycle::tinh_phi() const {
    double gia = 2.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double tong = 0;
    for (int gio = 0; gio < tg_do; gio++) {
        if (gio < 2) {
            tong += cao_diem ? (gia * 1.30) : (gia * 0.95);
        } else {
            tong += gia * 0.90;
        }
    }
    return tong;
}

void Bicycle::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << lay_loai_xe()
         << " | Loai: " << (la_xe_dien ? "Xe dap dien" : "Xe dap thuong")
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << fixed << setprecision(2) << tinh_phi() << "\n";
}

string Bicycle::lay_loai_xe() const { return "Bicycle"; }

phuong_tien* Bicycle::sao_chep() const { return new Bicycle(*this); }

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc_bai;
    int suc_chua;
    int so_xe_hien_tai;
    phuong_tien** ds_xe;

    void resize(int suc_chua_moi);

public:
    bai_xe();
    bai_xe(int ma, char kich_thuoc);

    ~bai_xe();
    bai_xe(const bai_xe& khac);
    bai_xe& operator=(const bai_xe& khac);

    int lay_ma_bai() const;
    char lay_kich_thuoc() const;
    int lay_so_xe() const;
    int lay_suc_chua() const;
    phuong_tien* lay_xe(int vi_tri) const;

    bool da_day() const;
    bool them_xe(phuong_tien* xe);
    bool xoa_xe(int ma_xe);
    int tim_vi_tri_xe(int ma_xe) const;
    bool chua_xe(int ma_xe) const;
    void hien_thi_bai() const;
    void hien_thi_theo_loai(const string& loai, int& dem, double& tong_phi) const;
};

bai_xe::bai_xe() {
    ma_bai = 0;
    kich_thuoc_bai = 'S';
    suc_chua = 1;
    so_xe_hien_tai = 0;
    ds_xe = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; i++) {
        ds_xe[i] = nullptr;
    }
}

bai_xe::bai_xe(int ma, char kich_thuoc) {
    ma_bai = ma;
    kich_thuoc_bai = toupper(kich_thuoc);
    if (kich_thuoc_bai == 'S') suc_chua = 1;
    else if (kich_thuoc_bai == 'M') suc_chua = 2;
    else {
        kich_thuoc_bai = 'L';
        suc_chua = 3;
    }

    so_xe_hien_tai = 0;
    ds_xe = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; i++) {
        ds_xe[i] = nullptr;
    }
}

bai_xe::~bai_xe() {
    if (ds_xe != nullptr) {
        for (int i = 0; i < so_xe_hien_tai; i++) {
            if (ds_xe[i] != nullptr) {
                delete ds_xe[i];
                ds_xe[i] = nullptr;
            }
        }
        delete[] ds_xe;
        ds_xe = nullptr;
    }
}

bai_xe::bai_xe(const bai_xe& khac) {
    ma_bai = khac.ma_bai;
    kich_thuoc_bai = khac.kich_thuoc_bai;
    suc_chua = khac.suc_chua;
    so_xe_hien_tai = khac.so_xe_hien_tai;

    ds_xe = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; i++) {
        if (i < so_xe_hien_tai && khac.ds_xe[i] != nullptr) {
            ds_xe[i] = khac.ds_xe[i]->sao_chep();
        } else {
            ds_xe[i] = nullptr;
        }
    }
}

bai_xe& bai_xe::operator=(const bai_xe& khac) {
    if (this == &khac) return *this;

    if (ds_xe != nullptr) {
        for (int i = 0; i < so_xe_hien_tai; i++) {
            delete ds_xe[i];
            ds_xe[i] = nullptr;
        }
        delete[] ds_xe;
        ds_xe = nullptr;
    }

    ma_bai = khac.ma_bai;
    kich_thuoc_bai = khac.kich_thuoc_bai;
    suc_chua = khac.suc_chua;
    so_xe_hien_tai = khac.so_xe_hien_tai;

    ds_xe = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; i++) {
        if (i < so_xe_hien_tai && khac.ds_xe[i] != nullptr) {
            ds_xe[i] = khac.ds_xe[i]->sao_chep();
        } else {
            ds_xe[i] = nullptr;
        }
    }
    return *this;
}

void bai_xe::resize(int suc_chua_moi) {
    phuong_tien** mang_moi = new phuong_tien*[suc_chua_moi];
    for (int i = 0; i < suc_chua_moi; i++) {
        if (i < so_xe_hien_tai) {
            mang_moi[i] = ds_xe[i];
        } else {
            mang_moi[i] = nullptr;
        }
    }
    delete[] ds_xe;
    ds_xe = mang_moi;
    suc_chua = suc_chua_moi;
}

int bai_xe::lay_ma_bai() const { return ma_bai; }
char bai_xe::lay_kich_thuoc() const { return kich_thuoc_bai; }
int bai_xe::lay_so_xe() const { return so_xe_hien_tai; }
int bai_xe::lay_suc_chua() const { return suc_chua; }

phuong_tien* bai_xe::lay_xe(int vi_tri) const {
    if (vi_tri >= 0 && vi_tri < so_xe_hien_tai) {
        return ds_xe[vi_tri];
    }
    return nullptr;
}

bool bai_xe::da_day() const {
    return so_xe_hien_tai >= suc_chua;
}

bool bai_xe::them_xe(phuong_tien* xe) {
    if (xe == nullptr) return false;
    if (da_day()) {
        resize(suc_chua * 2);
        cout << "  [Thong bao] Bai " << ma_bai << " da day -> Tu dong mo rong suc chua len " << suc_chua << "!\n";
    }
    ds_xe[so_xe_hien_tai] = xe;
    so_xe_hien_tai++;
    return true;
}

int bai_xe::tim_vi_tri_xe(int ma_xe) const {
    for (int i = 0; i < so_xe_hien_tai; i++) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_ma_xe() == ma_xe) {
            return i;
        }
    }
    return -1;
}

bool bai_xe::chua_xe(int ma_xe) const {
    return tim_vi_tri_xe(ma_xe) != -1;
}

bool bai_xe::xoa_xe(int ma_xe) {
    int vi_tri = tim_vi_tri_xe(ma_xe);
    if (vi_tri == -1) return false;

    delete ds_xe[vi_tri];
    ds_xe[vi_tri] = nullptr;

    for (int i = vi_tri; i < so_xe_hien_tai - 1; i++) {
        ds_xe[i] = ds_xe[i + 1];
    }

    ds_xe[so_xe_hien_tai - 1] = nullptr;
    so_xe_hien_tai--;
    return true;
}

void bai_xe::hien_thi_bai() const {
    cout << "\nParking Lot " << ma_bai
         << " [" << kich_thuoc_bai << "] "
         << so_xe_hien_tai << "/" << suc_chua
         << " vehicles\n";

    if (so_xe_hien_tai == 0) {
        cout << "  The parking lot is empty.\n";
        return;
    }

    for (int i = 0; i < so_xe_hien_tai; i++) {
        if (ds_xe[i] != nullptr) {
            ds_xe[i]->hien_thi();
        }
    }
}

void bai_xe::hien_thi_theo_loai(const string& loai, int& dem, double& tong_phi) const {
    for (int i = 0; i < so_xe_hien_tai; i++) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_loai_xe() == loai) {
            if (dem == 0) {
                cout << "  [Bai " << ma_bai << "]\n";
            }
            ds_xe[i]->hien_thi();
            dem++;
            tong_phi += ds_xe[i]->tinh_phi();
        }
    }
}

int nhap_so_nguyen(const string& thong_bao) {
    int gia_tri;
    while (true) {
        cout << thong_bao;
        cin >> gia_tri;
        if (cin.fail()) {
            cout << "Nhap sai! Vui long nhap so nguyen!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return gia_tri;
        }
    }
}

string nhap_chuoi(const string& thong_bao) {
    string gia_tri;
    cout << thong_bao;
    cin >> gia_tri;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return gia_tri;
}

class SystemInterface {
private:
    int suc_chua_he_thong;
    int so_bai_hien_tai;
    bai_xe** ds_bai;

    void resizeSystem(int suc_chua_moi);
    bool KiemTraMaBaiTonTai(int ma) const;
    bool KiemTraMaXeTonTai(int ma) const;
    int tim_vi_tri_bai(int ma) const;

public:
    SystemInterface();

    ~SystemInterface();
    SystemInterface(const SystemInterface& khac);
    SystemInterface& operator=(const SystemInterface& khac);

    void runMenu();
};

SystemInterface::SystemInterface() {
    suc_chua_he_thong = 5;
    so_bai_hien_tai = 0;
    ds_bai = new bai_xe*[suc_chua_he_thong];
    for (int i = 0; i < suc_chua_he_thong; i++) {
        ds_bai[i] = nullptr;
    }
    srand(static_cast<unsigned int>(time(0)));
}

SystemInterface::~SystemInterface() {
    if (ds_bai != nullptr) {
        for (int i = 0; i < so_bai_hien_tai; i++) {
            if (ds_bai[i] != nullptr) {
                delete ds_bai[i];
                ds_bai[i] = nullptr;
            }
        }
        delete[] ds_bai;
        ds_bai = nullptr;
    }
}

SystemInterface::SystemInterface(const SystemInterface& khac) {
    suc_chua_he_thong = khac.suc_chua_he_thong;
    so_bai_hien_tai = khac.so_bai_hien_tai;

    ds_bai = new bai_xe*[suc_chua_he_thong];
    for (int i = 0; i < suc_chua_he_thong; i++) {
        if (i < so_bai_hien_tai && khac.ds_bai[i] != nullptr) {
            ds_bai[i] = new bai_xe(*(khac.ds_bai[i]));
        } else {
            ds_bai[i] = nullptr;
        }
    }
}

SystemInterface& SystemInterface::operator=(const SystemInterface& khac) {
    if (this == &khac) return *this;

    if (ds_bai != nullptr) {
        for (int i = 0; i < so_bai_hien_tai; i++) {
            delete ds_bai[i];
            ds_bai[i] = nullptr;
        }
        delete[] ds_bai;
        ds_bai = nullptr;
    }

    suc_chua_he_thong = khac.suc_chua_he_thong;
    so_bai_hien_tai = khac.so_bai_hien_tai;

    ds_bai = new bai_xe*[suc_chua_he_thong];
    for (int i = 0; i < suc_chua_he_thong; i++) {
        if (i < so_bai_hien_tai && khac.ds_bai[i] != nullptr) {
            ds_bai[i] = new bai_xe(*(khac.ds_bai[i]));
        } else {
            ds_bai[i] = nullptr;
        }
    }
    return *this;
}

void SystemInterface::resizeSystem(int suc_chua_moi) {
    bai_xe** mang_moi = new bai_xe*[suc_chua_moi];
    for (int i = 0; i < suc_chua_moi; i++) {
        if (i < so_bai_hien_tai) {
            mang_moi[i] = ds_bai[i];
        } else {
            mang_moi[i] = nullptr;
        }
    }
    delete[] ds_bai;
    ds_bai = mang_moi;
    suc_chua_he_thong = suc_chua_moi;
}

int SystemInterface::tim_vi_tri_bai(int ma) const {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->lay_ma_bai() == ma) {
            return i;
        }
    }
    return -1;
}

bool SystemInterface::KiemTraMaBaiTonTai(int ma) const {
    return tim_vi_tri_bai(ma) != -1;
}

bool SystemInterface::KiemTraMaXeTonTai(int ma) const {
    for (int i = 0; i < so_bai_hien_tai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->chua_xe(ma)) {
            return true;
        }
    }
    return false;
}

void SystemInterface::runMenu() {
    int chon;
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE (GIAI DOAN 4 - DA HINH) =====\n";
        cout << "1. Tao bai do xe moi\n";
        cout << "2. Them xe vao bai do\n";
        cout << "3. Xoa mot bai do xe\n";
        cout << "4. Lay xe ra khoi bai do\n";
        cout << "5. Hien thi danh sach tat ca bai do xe\n";
        cout << "6. Hien thi danh sach xe theo bai cu the\n";
        cout << "7. Liet ke xe theo loai phuong tien\n";
        cout << "8. Tom tat phi do xe trung binh\n";
        cout << "9. Thoat chuong trinh\n";
        chon = nhap_so_nguyen("Chon chuc nang (1-9): ");

        switch (chon) {
            case 1: {
                int ma = nhap_so_nguyen("Nhap ma bai: ");
                if (KiemTraMaBaiTonTai(ma)) {
                    cout << "Loi: Ma bai do da ton tai!\n";
                    break;
                }

                char kt;
                cout << "Nhap kich thuoc (S/M/L): ";
                cin >> kt;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                kt = toupper(kt);
                if (kt != 'S' && kt != 'M' && kt != 'L') {
                    cout << "Kich thuoc khong hop le! Mac dinh gan la 'S'.\n";
                    kt = 'S';
                }

                if (so_bai_hien_tai >= suc_chua_he_thong) {
                    resizeSystem(suc_chua_he_thong * 2);
                    cout << "[Thong bao] He thong da day -> Tu dong mo rong suc chua len "
                         << suc_chua_he_thong << " bai do!\n";
                }

                ds_bai[so_bai_hien_tai] = new bai_xe(ma, kt);
                so_bai_hien_tai++;
                cout << "Da tao bai " << ma << " [" << kt << "] thanh cong!\n";
                break;
            }

            case 2: {
                if (so_bai_hien_tai == 0) {
                    cout << "Hien chua co bai do nao! Vui long tao bai do truoc.\n";
                    break;
                }

                int ma_bai_chon = nhap_so_nguyen("Nhap ma bai muon gui xe: ");
                int vt_bai = tim_vi_tri_bai(ma_bai_chon);
                if (vt_bai == -1) {
                    cout << "Loi: Khong tim thay bai do co ma " << ma_bai_chon << "!\n";
                    break;
                }

                int loai_chon = nhap_so_nguyen("Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ");
                if (loai_chon < 1 || loai_chon > 3) {
                    cout << "Loi: Lua chon loai xe khong hop le!\n";
                    break;
                }

                int ma_xe = nhap_so_nguyen("Nhap ma xe: ");
                if (KiemTraMaXeTonTai(ma_xe)) {
                    cout << "Loi: Ma xe da ton tai trong he thong!\n";
                    break;
                }

                int gio = nhap_so_nguyen("Nhap gio vao (0-23): ");
                if (gio < 0 || gio > 23) {
                    cout << "Loi: Gio vao phai tu 0 den 23!\n";
                    break;
                }

                int tg = nhap_so_nguyen("Nhap thoi gian do (1-23): ");
                if (tg < 1 || tg > 23) {
                    cout << "Loi: Thoi gian do phai tu 1 den 23 gio!\n";
                    break;
                }

                phuong_tien* xe_moi = nullptr;
                if (loai_chon == 1) {
                    int cho_ngoi = nhap_so_nguyen("Nhap so cho ngoi: ");
                    xe_moi = new Car(ma_xe, gio, tg, cho_ngoi);
                } else if (loai_chon == 2) {
                    int phan_khoi = nhap_so_nguyen("Nhap dung tich xi-lanh (cc): ");
                    xe_moi = new Motorcycle(ma_xe, gio, tg, phan_khoi);
                } else {
                    int dien = nhap_so_nguyen("La xe dap dien? (1: Co, 0: Khong): ");
                    xe_moi = new Bicycle(ma_xe, gio, tg, dien == 1);
                }

                if (ds_bai[vt_bai]->them_xe(xe_moi)) {
                    cout << "Da them xe " << ma_xe << " (" << xe_moi->lay_loai_xe() << ") vao bai " << ma_bai_chon
                         << " | Phi du kien: $" << fixed << setprecision(2) << xe_moi->tinh_phi() << "\n";
                } else {
                    delete xe_moi;
                }
                break;
            }

            case 3: {
                int ma = nhap_so_nguyen("Nhap ma bai can xoa: ");
                int vt = tim_vi_tri_bai(ma);
                if (vt == -1) {
                    cout << "Khong tim thay bai " << ma << "\n";
                    break;
                }

                delete ds_bai[vt];
                ds_bai[vt] = nullptr;

                for (int i = vt; i < so_bai_hien_tai - 1; ++i) {
                    ds_bai[i] = ds_bai[i + 1];
                }
                ds_bai[so_bai_hien_tai - 1] = nullptr;
                so_bai_hien_tai--;

                cout << "Da xoa bai " << ma << " va giai phong bo nho thanh cong!\n";
                break;
            }

            case 4: {
                int ma = nhap_so_nguyen("Nhap ma xe can lay ra: ");
                bool ok = false;
                for (int i = 0; i < so_bai_hien_tai; ++i) {
                    if (ds_bai[i] != nullptr && ds_bai[i]->xoa_xe(ma)) {
                        cout << "Da lay xe " << ma << " ra khoi bai " << ds_bai[i]->lay_ma_bai()
                             << " va giai phong bo nho!\n";
                        ok = true;
                        break;
                    }
                }
                if (!ok) cout << "Khong tim thay xe co ma " << ma << "!\n";
                break;
            }

            case 5: {
                if (so_bai_hien_tai == 0) {
                    cout << "Hien chua co bai do xe nao!\n";
                    break;
                }
                for (int i = 0; i < so_bai_hien_tai; ++i) {
                    if (ds_bai[i] != nullptr) {
                        ds_bai[i]->hien_thi_bai();
                    }
                }
                break;
            }

            case 6: {
                int ma = nhap_so_nguyen("Nhap ma bai can xem: ");
                int vt = tim_vi_tri_bai(ma);
                if (vt == -1) {
                    cout << "Khong tim thay bai " << ma << "\n";
                } else {
                    ds_bai[vt]->hien_thi_bai();
                }
                break;
            }

            case 7: {
                string loai = nhap_chuoi("Nhap loai xe (Car/Motorcycle/Bicycle): ");
                int tong_tim_thay = 0;
                double tong_phi_loai = 0;

                cout << "\n--- DANH SACH XE LOAI: " << loai << " ---\n";
                for (int i = 0; i < so_bai_hien_tai; ++i) {
                    if (ds_bai[i] != nullptr) {
                        int dem_bai = 0;
                        double phi_bai = 0;
                        ds_bai[i]->hien_thi_theo_loai(loai, dem_bai, phi_bai);
                        tong_tim_thay += dem_bai;
                        tong_phi_loai += phi_bai;
                    }
                }
                if (tong_tim_thay == 0) {
                    cout << "Khong tim thay xe loai " << loai << " trong he thong.\n";
                }
                break;
            }

            case 8: {
                string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
                cout << "\n=== BAO CAO PHI DO XE TRUNG BINH ===\n";
                for (int t = 0; t < 3; ++t) {
                    int tong_dem = 0;
                    double tong_tien = 0;
                    for (int i = 0; i < so_bai_hien_tai; ++i) {
                        if (ds_bai[i] != nullptr) {
                            for (int j = 0; j < ds_bai[i]->lay_so_xe(); ++j) {
                                phuong_tien* xe = ds_bai[i]->lay_xe(j);
                                if (xe != nullptr && xe->lay_loai_xe() == loai_arr[t]) {
                                    tong_dem++;
                                    tong_tien += xe->tinh_phi();
                                }
                            }
                        }
                    }
                    cout << loai_arr[t] << ": ";
                    if (tong_dem == 0) {
                        cout << "Khong co xe\n";
                    } else {
                        cout << tong_dem << " xe | Phi TB: $"
                             << fixed << setprecision(2) << (tong_tien / tong_dem) << "\n";
                    }
                }
                break;
            }

            case 9:
                cout << "Dang giai phong bo nho va thoat chuong trinh...\n";
                return;

            default:
                cout << "Lua chon khong hop le! Vui long chon tu 1 den 9.\n";
                break;
        }
    }
}

int main() {
    SystemInterface he_thong;
    he_thong.runMenu();
    return 0;
}
