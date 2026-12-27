#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <utility>
using namespace std;

const string TEN_TEP = "ParkingLotInfo.txt";

// ===== Lop phuong tien =====
class phuong_tien {
protected:
    int ma_xe;
    int gio_vao;
    int tg_do;

    double tinh_phi_chung(double gia) const;
    void hien_thi_chung() const;
    string chuoi_chung(const string& ten) const;

public:
    phuong_tien(int ma, int gio, int tg);
    virtual ~phuong_tien() {}

    int lay_ma_xe() const { return ma_xe; }
    int lay_gio_vao() const { return gio_vao; }
    int lay_tg_do() const { return tg_do; }
    void dat_ma_xe(int ma) { ma_xe = ma; }
    void dat_gio_vao(int gio) { gio_vao = gio; }
    void dat_tg_do(int tg) { tg_do = tg; }

    virtual double tinh_phi() const = 0;
    virtual void hien_thi() const = 0;
    virtual string lay_loai_xe() const = 0;
    virtual string thanh_chuoi() const = 0;  
};

phuong_tien::phuong_tien(int ma, int gio, int tg) : ma_xe(ma), gio_vao(gio), tg_do(tg) {
    if (ma <= 0) throw invalid_argument("Ma xe khong hop le!");
    if (gio < 0 || gio > 23) throw invalid_argument("Gio vao bai khong hop le!");
    if (tg < 1 || tg > 23) throw invalid_argument("Thoi luong do khong hop le!");
}

double phuong_tien::tinh_phi_chung(double gia) const {
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double tong = 0;
    for (int h = 0; h < tg_do; ++h) {
        if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
        else       tong += gia * 0.90;
    }
    return tong;
}

void phuong_tien::hien_thi_chung() const {
    cout << "  ID: " << ma_xe << " | " << lay_loai_xe()
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << tinh_phi();
}

string phuong_tien::chuoi_chung(const string& ten) const {
    return ten + " " + to_string(ma_xe) + " " + to_string(gio_vao) + " " + to_string(tg_do);
}

class o_to final : public phuong_tien {
private:
    int so_cho;
public:
    o_to(int ma, int gio, int tg, int cho) : phuong_tien(ma, gio, tg), so_cho(cho) {
        if (cho < 1 || cho > 60) throw invalid_argument("So cho ngoi khong hop le!");
    }
    double tinh_phi() const override { return tinh_phi_chung(6.0); }
    void hien_thi() const override { hien_thi_chung(); cout << " | " << so_cho << " cho\n"; }
    string lay_loai_xe() const override { return "Car"; }
    string thanh_chuoi() const override { return chuoi_chung("CAR") + " " + to_string(so_cho); }
};

class xe_may final : public phuong_tien {
private:
    int phan_khoi;
public:
    xe_may(int ma, int gio, int tg, int cc) : phuong_tien(ma, gio, tg), phan_khoi(cc) {
        if (cc < 1 || cc > 3000) throw invalid_argument("Phan khoi khong hop le!");
    }
    double tinh_phi() const override { return tinh_phi_chung(4.0); }
    void hien_thi() const override { hien_thi_chung(); cout << " | " << phan_khoi << "cc\n"; }
    string lay_loai_xe() const override { return "Motorcycle"; }
    string thanh_chuoi() const override { return chuoi_chung("MOTORCYCLE") + " " + to_string(phan_khoi); }
};

class xe_dap final : public phuong_tien {
private:
    bool xe_dien;
public:
    xe_dap(int ma, int gio, int tg, bool dien) : phuong_tien(ma, gio, tg), xe_dien(dien) {}
    double tinh_phi() const override { return tinh_phi_chung(2.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << (xe_dien ? " | xe dap dien\n" : " | xe dap thuong\n");
    }
    string lay_loai_xe() const override { return "Bicycle"; }
    string thanh_chuoi() const override { return chuoi_chung("BICYCLE") + (xe_dien ? " 1" : " 0"); }
};

// ===== Bai xe =====
class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int cho_toi_da;
    vector<unique_ptr<phuong_tien>> ds_xe;

public:
    bai_xe(int ma, char kt);

    int lay_ma() const { return ma_bai; }
    char lay_kich_thuoc() const { return kich_thuoc; }
    int suc_chua() const { return cho_toi_da; }
    bool day() const { return static_cast<int>(ds_xe.size()) >= cho_toi_da; }
    const vector<unique_ptr<phuong_tien>>& lay_ds_xe() const { return ds_xe; }

    bool them(unique_ptr<phuong_tien> v);
    bool xoa(int ma_xe);
    int tim_xe(int ma_xe) const;
    void hien_thi() const;
    bool co_loai(const string& loai, int& dem, double& tong) const;
    void hien_thi_loai(const string& loai) const;
};

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), cho_toi_da(0) {
    if (ma <= 0) throw invalid_argument("Ma bai khong hop le!");
    if (kt != 'S' && kt != 'M' && kt != 'L') throw invalid_argument("Kich thuoc khong hop le!");
    cho_toi_da = (kt == 'S') ? 1 : (kt == 'M') ? 2 : 3;
}

bool bai_xe::them(unique_ptr<phuong_tien> v) {
    if (!v) return false;
    if (day()) cho_toi_da *= 2;       
    ds_xe.push_back(move(v));
    return true;
}

int bai_xe::tim_xe(int ma_xe) const {
    for (size_t i = 0; i < ds_xe.size(); ++i)
        if (ds_xe[i]->lay_ma_xe() == ma_xe) return static_cast<int>(i);
    return -1;
}

bool bai_xe::xoa(int ma_xe) {
    int vt = tim_xe(ma_xe);
    if (vt == -1) return false;
    ds_xe.erase(ds_xe.begin() + vt);  
    return true;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << ds_xe.size() << "/" << cho_toi_da << " xe\n";
    for (const auto& xe : ds_xe) xe->hien_thi();
}

bool bai_xe::co_loai(const string& loai, int& dem, double& tong) const {
    dem = 0; tong = 0;
    for (const auto& xe : ds_xe)
        if (xe->lay_loai_xe() == loai) { ++dem; tong += xe->tinh_phi(); }
    return dem > 0;
}

void bai_xe::hien_thi_loai(const string& loai) const {
    for (const auto& xe : ds_xe)
        if (xe->lay_loai_xe() == loai) xe->hien_thi();
}

// ===== Ham nhap du lieu =====
void bo_dong() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int nhap_so(const string& nhac, int nho_nhat, int lon_nhat,
            const string& loi = "Du lieu nhap khong hop le!") {
    cout << nhac;
    int x;
    if (cin >> x) {
        string du;
        getline(cin, du);
        if (du.find_first_not_of(" \t\r") == string::npos && x >= nho_nhat && x <= lon_nhat)
            return x;
    } else {
        if (cin.eof()) exit(0);
        bo_dong();
    }
    throw invalid_argument(loi);
}

string nhap_chu(const string& nhac) {
    cout << nhac;
    string s;
    if (!(cin >> s)) exit(0);
    bo_dong();
    return s;
}

char nhap_kich_thuoc() {
    string s = nhap_chu("Kich thuoc (S/M/L): ");
    char c = s[0];
    if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
    if (s.size() != 1 || (c != 'S' && c != 'M' && c != 'L'))
        throw invalid_argument("Kich thuoc khong hop le!");
    return c;
}

string nhap_loai() {
    string s = nhap_chu("Loai (Car/Motorcycle/Bicycle): ");
    if (s != "Car" && s != "Motorcycle" && s != "Bicycle")
        throw invalid_argument("Loai xe khong hop le!");
    return s;
}

// ===== He thong =====
class SystemInterface {
private:
    vector<bai_xe> ds_bai;

    int tim_bai(int ma) const;
    void tao_bai();
    void them_xe();
    void xoa_bai();
    void lay_xe();
    void hien_tat_ca() const;
    void hien_theo_bai() const;
    void liet_ke_loai() const;
    void bao_cao_phi() const;

public:
    bool trung_bai(int ma) const { return tim_bai(ma) != -1; }
    bool trung_xe(int ma) const;
    int tao_id() const;
    void doc_file(const string& ten_tep);
    void ghi_file(const string& ten_tep) const;
    void runMenu();
};

int SystemInterface::tim_bai(int ma) const {
    for (size_t i = 0; i < ds_bai.size(); ++i)
        if (ds_bai[i].lay_ma() == ma) return static_cast<int>(i);
    return -1;
}

bool SystemInterface::trung_xe(int ma) const {
    for (const auto& bai : ds_bai)
        if (bai.tim_xe(ma) != -1) return true;
    return false;
}

int SystemInterface::tao_id() const {
    int ma;
    do { ma = rand() % 9000 + 1000; } while (trung_bai(ma) || trung_xe(ma));
    return ma;
}

void SystemInterface::doc_file(const string& ten_tep) {
    ifstream tep(ten_tep);
    if (!tep) throw runtime_error("Khong the mo tep " + ten_tep + "!");

    SystemInterface tam;            
    string dong;
    int so_dong = 0;
    while (getline(tep, dong)) {
        ++so_dong;
        if (dong.find_first_not_of(" \t\r") == string::npos) continue;
        const string loi = "Du lieu trong tep bi hong o dong " + to_string(so_dong);
        istringstream ss(dong);
        string tu, du;
        ss >> tu;
        try {
            if (tu == "PARKING_LOT") {
                int ma; char kt;
                if (!(ss >> ma >> kt) || (ss >> du) || tam.trung_bai(ma)) throw runtime_error(loi);
                tam.ds_bai.emplace_back(ma, kt);
            } else {
                int ma, gio, tg, rieng;
                if (!(ss >> ma >> gio >> tg >> rieng) || (ss >> du)
                    || tam.ds_bai.empty() || tam.trung_xe(ma)) throw runtime_error(loi);
                unique_ptr<phuong_tien> v;
                if (tu == "CAR") v = make_unique<o_to>(ma, gio, tg, rieng);
                else if (tu == "MOTORCYCLE") v = make_unique<xe_may>(ma, gio, tg, rieng);
                else if (tu == "BICYCLE" && (rieng == 0 || rieng == 1))
                    v = make_unique<xe_dap>(ma, gio, tg, rieng == 1);
                else throw runtime_error(loi);
                tam.ds_bai.back().them(move(v));
            }
        } catch (const invalid_argument&) {
            throw runtime_error(loi);
        }
    }
    ds_bai = move(tam.ds_bai);
}

void SystemInterface::ghi_file(const string& ten_tep) const {
    ofstream tep(ten_tep);
    if (!tep) throw runtime_error("Khong the mo tep " + ten_tep + "!");
    for (const auto& bai : ds_bai) {
        tep << "PARKING_LOT " << bai.lay_ma() << " " << bai.lay_kich_thuoc() << "\n";
        for (const auto& xe : bai.lay_ds_xe()) tep << xe->thanh_chuoi() << "\n";
    }
    tep.close();
    if (!tep) throw runtime_error("Ghi tep " + ten_tep + " that bai!");
}

void SystemInterface::tao_bai() {
    int ma = nhap_so("Ma bai: ", 1, numeric_limits<int>::max());
    if (trung_bai(ma)) {
        ma = tao_id();
        cout << "Canh bao: trung ma bai! Ma moi: " << ma << "\n";
    }
    char kt = nhap_kich_thuoc();
    ds_bai.emplace_back(ma, kt);
    cout << "Da tao bai " << ma << "\n";
}

void SystemInterface::them_xe() {
    if (ds_bai.empty()) { cout << "Chua co bai, hay tao bai truoc!\n"; return; }
    int ma = nhap_so("Ma xe: ", 1, numeric_limits<int>::max());
    if (trung_xe(ma)) {
        ma = tao_id();
        cout << "Canh bao: trung ma xe! Ma moi: " << ma << "\n";
    }
    int kieu = nhap_so("Loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ", 1, 3);
    int gio = nhap_so("Gio vao (0-23): ", 0, 23, "Gio vao bai khong hop le!");
    int tg = nhap_so("Thoi luong (1-23): ", 1, 23);

    unique_ptr<phuong_tien> v;
    if (kieu == 1)
        v = make_unique<o_to>(ma, gio, tg, nhap_so("So cho ngoi: ", 1, 60));
    else if (kieu == 2)
        v = make_unique<xe_may>(ma, gio, tg, nhap_so("Phan khoi (cc): ", 1, 3000));
    else
        v = make_unique<xe_dap>(ma, gio, tg, nhap_so("Xe dap dien? (1. Co, 0. Khong): ", 0, 1) == 1);

    size_t vt = 0;
    for (size_t i = 0; i < ds_bai.size(); ++i)
        if (!ds_bai[i].day()) { vt = i; break; }
    double phi = v->tinh_phi();      
    ds_bai[vt].them(move(v));
    cout << "Da them xe " << ma << " vao bai " << ds_bai[vt].lay_ma() << " | Phi: $" << phi << "\n";
}

void SystemInterface::xoa_bai() {
    int ma = nhap_so("Ma bai can xoa: ", 1, numeric_limits<int>::max());
    int vt = tim_bai(ma);
    if (vt == -1) { cout << "Khong tim thay bai\n"; return; }
    ds_bai.erase(ds_bai.begin() + vt);
    cout << "Da xoa bai " << ma << "\n";
}

void SystemInterface::lay_xe() {
    int ma = nhap_so("Ma xe can lay ra: ", 1, numeric_limits<int>::max());
    for (auto& bai : ds_bai)
        if (bai.xoa(ma)) { cout << "Da lay xe ra\n"; return; }
    cout << "Khong tim thay xe\n";
}

void SystemInterface::hien_tat_ca() const {
    if (ds_bai.empty()) cout << "Chua co bai nao\n";
    for (const auto& bai : ds_bai) bai.hien_thi();
}

void SystemInterface::hien_theo_bai() const {
    int ma = nhap_so("Ma bai: ", 1, numeric_limits<int>::max());
    int vt = tim_bai(ma);
    if (vt == -1) cout << "Khong tim thay bai\n";
    else ds_bai[vt].hien_thi();
}

void SystemInterface::liet_ke_loai() const {
    string loai = nhap_loai();
    bool co = false;
    for (const auto& bai : ds_bai) {
        int dem; double tong;
        if (bai.co_loai(loai, dem, tong)) {
            co = true;
            cout << "Bai " << bai.lay_ma() << ":\n";
            bai.hien_thi_loai(loai);
        }
    }
    if (!co) cout << "Khong co xe loai nay\n";
}

void SystemInterface::bao_cao_phi() const {
    const string ds_loai[3] = {"Car", "Motorcycle", "Bicycle"};
    int so_bai = static_cast<int>(ds_bai.size());
    for (int i = -1; i < so_bai; ++i) {    
        if (i == -1) cout << "--- Toan he thong ---\n";
        else         cout << "--- Bai " << ds_bai[i].lay_ma() << " ---\n";
        for (const auto& loai : ds_loai) {
            int dem = 0; double tong = 0;
            for (int j = 0; j < so_bai; ++j) {
                if (i != -1 && i != j) continue;
                int d; double s;
                ds_bai[j].co_loai(loai, d, s);
                dem += d; tong += s;
            }
            cout << "  " << loai << ": ";
            if (dem == 0) cout << "khong co xe\n";
            else cout << dem << " xe | TB: $" << tong / dem << "\n";
        }
    }
}

void SystemInterface::runMenu() {
    try {
        doc_file(TEN_TEP);
        cout << "Da nap du lieu tu " << TEN_TEP << "\n";
    } catch (const exception& e) {
        cout << "[LOI HE THONG]: " << e.what() << "\n"
             << "Bat dau voi he thong trong. Chon 10 se ghi de tep cu!\n";
    }

    while (true) {
        cout << "\n===== QUAN LY BAI DO XE =====\n"
             << "1. Tao bai do\n"
             << "2. Them xe\n"
             << "3. Xoa bai do\n"
             << "4. Lay xe ra\n"
             << "5. Hien thi tat ca bai do\n"
             << "6. Hien thi xe theo bai\n"
             << "7. Liet ke xe theo loai\n"
             << "8. Bao cao phi trung binh\n"
             << "9. Doc du lieu tu tep\n"
             << "10. Luu va thoat\n";
        try {
            switch (nhap_so("Chon: ", 1, 10)) {
                case 1: tao_bai(); break;
                case 2: them_xe(); break;
                case 3: xoa_bai(); break;
                case 4: lay_xe(); break;
                case 5: hien_tat_ca(); break;
                case 6: hien_theo_bai(); break;
                case 7: liet_ke_loai(); break;
                case 8: bao_cao_phi(); break;
                case 9: doc_file(TEN_TEP); cout << "Da nap du lieu\n"; break;
                case 10: ghi_file(TEN_TEP); cout << "Da luu du lieu\n"; return;
            }
        } catch (const exception& e) {
            cout << "[LOI HE THONG]: " << e.what() << "\n";
        }
    }
}

int main() {
    srand(static_cast<unsigned>(time(0)));
    cout << fixed;
    cout.precision(2);
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
