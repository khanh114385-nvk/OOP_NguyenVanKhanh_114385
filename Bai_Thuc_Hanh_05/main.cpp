#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <stdexcept>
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
    virtual ~phuong_tien() = default;

    int lay_ma_xe() const;
    int lay_gio_vao() const;
    int lay_tg_do() const;

    void dat_ma_xe(int ma);
    void dat_gio_vao(int gio);
    void dat_tg_do(int thoi_gian_do);

    virtual double tinh_phi() const = 0;
    virtual void hien_thi() const = 0;
    virtual string lay_loai_xe() const = 0;
    virtual string toFileFormat() const = 0;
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
    ~Car() override = default;

    double tinh_phi() const override;
    void hien_thi() const override;
    string lay_loai_xe() const override;
    string toFileFormat() const override;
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

string Car::toFileFormat() const {
    return "CAR " + to_string(ma_xe) + " " + to_string(gio_vao) + " "
         + to_string(tg_do) + " " + to_string(so_cho_ngoi);
}

class Motorcycle : public phuong_tien {
private:
    int dung_tich_xi_lanh;

public:
    Motorcycle(int ma, int gio, int thoi_gian_do, int phan_khoi);
    ~Motorcycle() override = default;

    double tinh_phi() const override;
    void hien_thi() const override;
    string lay_loai_xe() const override;
    string toFileFormat() const override;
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

string Motorcycle::toFileFormat() const {
    return "MOTORCYCLE " + to_string(ma_xe) + " " + to_string(gio_vao) + " "
         + to_string(tg_do) + " " + to_string(dung_tich_xi_lanh);
}

class Bicycle : public phuong_tien {
private:
    bool la_xe_dien;

public:
    Bicycle(int ma, int gio, int thoi_gian_do, bool xe_dien);
    ~Bicycle() override = default;

    double tinh_phi() const override;
    void hien_thi() const override;
    string lay_loai_xe() const override;
    string toFileFormat() const override;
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

string Bicycle::toFileFormat() const {
    return "BICYCLE " + to_string(ma_xe) + " " + to_string(gio_vao) + " "
         + to_string(tg_do) + " " + to_string(la_xe_dien ? 1 : 0);
}

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc_bai;
    int suc_chua;
    vector<unique_ptr<phuong_tien>> ds_xe;

public:
    bai_xe();
    bai_xe(int ma, char kich_thuoc);

    int lay_ma_bai() const;
    char lay_kich_thuoc() const;
    int lay_so_xe() const;
    int lay_suc_chua() const;
    const vector<unique_ptr<phuong_tien>>& getVehicles() const;

    bool da_day() const;
    bool them_xe(unique_ptr<phuong_tien> xe);
    bool xoa_xe(int ma_xe);
    bool chua_xe(int ma_xe) const;
    void hien_thi_bai() const;
    void hien_thi_theo_loai(const string& loai, int& dem, double& tong_phi) const;
};

bai_xe::bai_xe() : ma_bai(0), kich_thuoc_bai('S'), suc_chua(1) {}

bai_xe::bai_xe(int ma, char kich_thuoc) {
    ma_bai = ma;
    kich_thuoc_bai = toupper(kich_thuoc);
    if (kich_thuoc_bai == 'S') suc_chua = 1;
    else if (kich_thuoc_bai == 'M') suc_chua = 2;
    else {
        kich_thuoc_bai = 'L';
        suc_chua = 3;
    }
}

int bai_xe::lay_ma_bai() const { return ma_bai; }
char bai_xe::lay_kich_thuoc() const { return kich_thuoc_bai; }
int bai_xe::lay_so_xe() const { return static_cast<int>(ds_xe.size()); }
int bai_xe::lay_suc_chua() const { return suc_chua; }
const vector<unique_ptr<phuong_tien>>& bai_xe::getVehicles() const { return ds_xe; }

bool bai_xe::da_day() const {
    return static_cast<int>(ds_xe.size()) >= suc_chua;
}

bool bai_xe::them_xe(unique_ptr<phuong_tien> xe) {
    if (!xe) return false;
    if (da_day()) {
        suc_chua *= 2;
        cout << "  [Thong bao] Bai " << ma_bai << " da day -> Tu dong mo rong suc chua len " << suc_chua << "!\n";
    }
    ds_xe.push_back(move(xe));
    return true;
}

bool bai_xe::chua_xe(int ma_xe) const {
    for (const auto& xe : ds_xe) {
        if (xe && xe->lay_ma_xe() == ma_xe) {
            return true;
        }
    }
    return false;
}

bool bai_xe::xoa_xe(int ma_xe) {
    for (auto it = ds_xe.begin(); it != ds_xe.end(); ++it) {
        if (*it && (*it)->lay_ma_xe() == ma_xe) {
            ds_xe.erase(it);
            return true;
        }
    }
    return false;
}

void bai_xe::hien_thi_bai() const {
    cout << "\nParking Lot " << ma_bai
         << " [" << kich_thuoc_bai << "] "
         << ds_xe.size() << "/" << suc_chua
         << " vehicles\n";

    if (ds_xe.empty()) {
        cout << "  The parking lot is empty.\n";
        return;
    }

    for (const auto& xe : ds_xe) {
        if (xe) {
            xe->hien_thi();
        }
    }
}

void bai_xe::hien_thi_theo_loai(const string& loai, int& dem, double& tong_phi) const {
    for (const auto& xe : ds_xe) {
        if (xe && xe->lay_loai_xe() == loai) {
            if (dem == 0) {
                cout << "  [Bai " << ma_bai << "]\n";
            }
            xe->hien_thi();
            dem++;
            tong_phi += xe->tinh_phi();
        }
    }
}

int nhap_so_nguyen(const string& thong_bao) {
    int gia_tri;
    cout << thong_bao;
    if (!(cin >> gia_tri)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Du lieu nhap vao phai la so nguyen!");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return gia_tri;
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
    vector<bai_xe> ds_bai;
    const string ten_tep = "ParkingLotInfo.txt";

    bool KiemTraMaBaiTonTai(int ma) const;
    bool KiemTraMaXeTonTai(int ma) const;
    int tim_vi_tri_bai(int ma) const;

public:
    SystemInterface();
    void loadFromFile(const string& filename);
    void saveToFile(const string& filename) const;
    void runMenu();
};

SystemInterface::SystemInterface() {
    try {
        loadFromFile(ten_tep);
        cout << "[Thong bao] Da nap du lieu tu tep " << ten_tep << " thanh cong!\n";
    } catch (const exception& e) {
        cout << "[Thong bao] Khoi tao he thong trong (" << e.what() << ")\n";
    }
}

int SystemInterface::tim_vi_tri_bai(int ma) const {
    for (size_t i = 0; i < ds_bai.size(); ++i) {
        if (ds_bai[i].lay_ma_bai() == ma) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool SystemInterface::KiemTraMaBaiTonTai(int ma) const {
    return tim_vi_tri_bai(ma) != -1;
}

bool SystemInterface::KiemTraMaXeTonTai(int ma) const {
    for (const auto& bai : ds_bai) {
        if (bai.chua_xe(ma)) {
            return true;
        }
    }
    return false;
}

void SystemInterface::loadFromFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        throw runtime_error("Khong the mo tep " + filename + "!");
    }

    vector<bai_xe> ds_tam;
    string line;
    int line_num = 0;

    while (getline(fin, line)) {
        line_num++;
        if (line.empty()) continue;

        istringstream iss(line);
        string tag;
        iss >> tag;

        if (tag == "PARKING_LOT") {
            int id;
            char sz;
            if (!(iss >> id >> sz)) {
                throw runtime_error("Loi dinh dang PARKING_LOT tai dong " + to_string(line_num));
            }
            sz = toupper(sz);
            if (sz != 'S' && sz != 'M' && sz != 'L') {
                throw runtime_error("Kich thuoc bai khong hop le tai dong " + to_string(line_num));
            }
            for (const auto& b : ds_tam) {
                if (b.lay_ma_bai() == id) {
                    throw runtime_error("Trung ma bai do trong tep tai dong " + to_string(line_num));
                }
            }
            ds_tam.emplace_back(id, sz);
        } else if (tag == "CAR" || tag == "MOTORCYCLE" || tag == "BICYCLE") {
            if (ds_tam.empty()) {
                throw runtime_error("Du lieu xe xuat hien truoc PARKING_LOT tai dong " + to_string(line_num));
            }
            int id, gio, tg, thuoc_tinh_rieng;
            if (!(iss >> id >> gio >> tg >> thuoc_tinh_rieng)) {
                throw runtime_error("Loi dinh dang du lieu xe tai dong " + to_string(line_num));
            }
            if (gio < 0 || gio > 23 || tg < 1 || tg > 23) {
                throw runtime_error("Gio vao hoac thoi gian do khong hop le tai dong " + to_string(line_num));
            }
            for (const auto& b : ds_tam) {
                if (b.chua_xe(id)) {
                    throw runtime_error("Trung ma xe trong tep tai dong " + to_string(line_num));
                }
            }

            if (tag == "CAR") {
                ds_tam.back().them_xe(make_unique<Car>(id, gio, tg, thuoc_tinh_rieng));
            } else if (tag == "MOTORCYCLE") {
                ds_tam.back().them_xe(make_unique<Motorcycle>(id, gio, tg, thuoc_tinh_rieng));
            } else {
                ds_tam.back().them_xe(make_unique<Bicycle>(id, gio, tg, thuoc_tinh_rieng != 0));
            }
        } else {
            throw runtime_error("Tu khoa khong xac dinh tai dong " + to_string(line_num));
        }
    }

    fin.close();
    ds_bai = move(ds_tam);
}

void SystemInterface::saveToFile(const string& filename) const {
    ofstream fout(filename);
    if (!fout.is_open()) {
        throw runtime_error("Khong the mo tep " + filename + " de ghi!");
    }

    for (const auto& bai : ds_bai) {
        fout << "PARKING_LOT " << bai.lay_ma_bai() << " " << bai.lay_kich_thuoc() << "\n";
        for (const auto& xe : bai.getVehicles()) {
            if (xe) {
                fout << xe->toFileFormat() << "\n";
            }
        }
    }
    fout.close();
}

void SystemInterface::runMenu() {
    int chon;
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE (GIAI DOAN 5 - MODERN C++) =====\n";
        cout << "1. Tao bai do xe moi\n";
        cout << "2. Them xe vao bai do\n";
        cout << "3. Xoa mot bai do xe\n";
        cout << "4. Lay xe ra khoi bai do\n";
        cout << "5. Hien thi danh sach tat ca bai do xe\n";
        cout << "6. Hien thi danh sach xe theo bai cu the\n";
        cout << "7. Liet ke xe theo loai phuong tien\n";
        cout << "8. Tom tat phi do xe trung binh\n";
        cout << "9. Doc du lieu tu tep (" << ten_tep << ")\n";
        cout << "10. Xuat du lieu ra tep & Thoat\n";

        try {
            chon = nhap_so_nguyen("Chon chuc nang (1-10): ");

            switch (chon) {
                case 1: {
                    int ma = nhap_so_nguyen("Nhap ma bai: ");
                    if (KiemTraMaBaiTonTai(ma)) {
                        throw invalid_argument("Ma bai do da ton tai!");
                    }

                    char kt;
                    cout << "Nhap kich thuoc (S/M/L): ";
                    if (!(cin >> kt)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        throw invalid_argument("Kich thuoc bai khong hop le!");
                    }
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    kt = toupper(kt);
                    if (kt != 'S' && kt != 'M' && kt != 'L') {
                        throw invalid_argument("Kich thuoc bai phai la S, M hoac L!");
                    }

                    ds_bai.emplace_back(ma, kt);
                    cout << "Da tao bai " << ma << " [" << kt << "] thanh cong!\n";
                    break;
                }

                case 2: {
                    if (ds_bai.empty()) {
                        throw runtime_error("Hien chua co bai do nao! Vui long tao bai do truoc.");
                    }

                    int ma_bai_chon = nhap_so_nguyen("Nhap ma bai muon gui xe: ");
                    int vt_bai = tim_vi_tri_bai(ma_bai_chon);
                    if (vt_bai == -1) {
                        throw invalid_argument("Khong tim thay bai do co ma " + to_string(ma_bai_chon) + "!");
                    }

                    int loai_chon = nhap_so_nguyen("Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ");
                    if (loai_chon < 1 || loai_chon > 3) {
                        throw invalid_argument("Lua chon loai xe khong hop le!");
                    }

                    int ma_xe = nhap_so_nguyen("Nhap ma xe: ");
                    if (KiemTraMaXeTonTai(ma_xe)) {
                        throw invalid_argument("Ma xe da ton tai trong he thong!");
                    }

                    int gio = nhap_so_nguyen("Nhap gio vao (0-23): ");
                    if (gio < 0 || gio > 23) {
                        throw invalid_argument("Gio vao bai khong hop le!");
                    }

                    int tg = nhap_so_nguyen("Nhap thoi gian do (1-23): ");
                    if (tg < 1 || tg > 23) {
                        throw invalid_argument("Thoi gian do phai tu 1 den 23 gio!");
                    }

                    unique_ptr<phuong_tien> xe_moi;
                    if (loai_chon == 1) {
                        int cho_ngoi = nhap_so_nguyen("Nhap so cho ngoi: ");
                        if (cho_ngoi <= 0) throw invalid_argument("So cho ngoi phai lon hon 0!");
                        xe_moi = make_unique<Car>(ma_xe, gio, tg, cho_ngoi);
                    } else if (loai_chon == 2) {
                        int phan_khoi = nhap_so_nguyen("Nhap dung tich xi-lanh (cc): ");
                        if (phan_khoi <= 0) throw invalid_argument("Dung tich xi-lanh phai lon hon 0!");
                        xe_moi = make_unique<Motorcycle>(ma_xe, gio, tg, phan_khoi);
                    } else {
                        int dien = nhap_so_nguyen("La xe dap dien? (1: Co, 0: Khong): ");
                        if (dien != 0 && dien != 1) throw invalid_argument("Gia tri phai la 0 hoac 1!");
                        xe_moi = make_unique<Bicycle>(ma_xe, gio, tg, dien == 1);
                    }

                    string loai_ten = xe_moi->lay_loai_xe();
                    double phi_du_kien = xe_moi->tinh_phi();

                    if (ds_bai[vt_bai].them_xe(move(xe_moi))) {
                        cout << "Da them xe " << ma_xe << " (" << loai_ten << ") vao bai " << ma_bai_chon
                             << " | Phi du kien: $" << fixed << setprecision(2) << phi_du_kien << "\n";
                    }
                    break;
                }

                case 3: {
                    int ma = nhap_so_nguyen("Nhap ma bai can xoa: ");
                    int vt = tim_vi_tri_bai(ma);
                    if (vt == -1) {
                        throw invalid_argument("Khong tim thay bai " + to_string(ma));
                    }

                    ds_bai.erase(ds_bai.begin() + vt);
                    cout << "Da xoa bai " << ma << " va tu dong giai phong bo nho thanh cong!\n";
                    break;
                }

                case 4: {
                    int ma = nhap_so_nguyen("Nhap ma xe can lay ra: ");
                    bool ok = false;
                    for (auto& bai : ds_bai) {
                        if (bai.xoa_xe(ma)) {
                            cout << "Da lay xe " << ma << " ra khoi bai " << bai.lay_ma_bai()
                                 << " va tu dong giai phong bo nho!\n";
                            ok = true;
                            break;
                        }
                    }
                    if (!ok) {
                        throw invalid_argument("Khong tim thay xe co ma " + to_string(ma) + "!");
                    }
                    break;
                }

                case 5: {
                    if (ds_bai.empty()) {
                        cout << "Hien chua co bai do xe nao!\n";
                        break;
                    }
                    for (const auto& bai : ds_bai) {
                        bai.hien_thi_bai();
                    }
                    break;
                }

                case 6: {
                    int ma = nhap_so_nguyen("Nhap ma bai can xem: ");
                    int vt = tim_vi_tri_bai(ma);
                    if (vt == -1) {
                        throw invalid_argument("Khong tim thay bai " + to_string(ma));
                    }
                    ds_bai[vt].hien_thi_bai();
                    break;
                }

                case 7: {
                    string loai = nhap_chuoi("Nhap loai xe (Car/Motorcycle/Bicycle): ");
                    int tong_tim_thay = 0;
                    double tong_phi_loai = 0;

                    cout << "\n--- DANH SACH XE LOAI: " << loai << " ---\n";
                    for (const auto& bai : ds_bai) {
                        int dem_bai = 0;
                        double phi_bai = 0;
                        bai.hien_thi_theo_loai(loai, dem_bai, phi_bai);
                        tong_tim_thay += dem_bai;
                        tong_phi_loai += phi_bai;
                    }
                    if (tong_tim_thay == 0) {
                        cout << "Khong tim thay xe loai " << loai << " trong he thong.\n";
                    }
                    break;
                }

                case 8: {
                    string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
                    cout << "\n--- BAO CAO PHI DO XE TRUNG BINH ---\n";
                    for (int t = 0; t < 3; ++t) {
                        int tong_dem = 0;
                        double tong_tien = 0;
                        for (const auto& bai : ds_bai) {
                            for (const auto& xe : bai.getVehicles()) {
                                if (xe && xe->lay_loai_xe() == loai_arr[t]) {
                                    tong_dem++;
                                    tong_tien += xe->tinh_phi();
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

                case 9: {
                    loadFromFile(ten_tep);
                    cout << "Da nap du lieu tu tep " << ten_tep << " thanh cong!\n";
                    break;
                }

                case 10: {
                    saveToFile(ten_tep);
                    cout << "Da luu du lieu ra tep " << ten_tep << " va thoat chuong trinh!\n";
                    return;
                }

                default:
                    cout << "Lua chon khong hop le! Vui long chon tu 1 den 10.\n";
                    break;
            }
        } catch (const exception& e) {
            cout << "[LOI HE THONG]: " << e.what() << "\n";
        }
    }
}

int main() {
    SystemInterface he_thong;
    he_thong.runMenu();
    return 0;
}
