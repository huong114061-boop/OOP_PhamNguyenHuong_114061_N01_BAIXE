#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <utility>
using namespace std;

class phuong_tien {
private:
    int ma_xe;
    string loai_xe;
    int gio_vao;
    int tg_do;
    double phi;

public:
    phuong_tien();
    phuong_tien(int ma, string loai, int gio, int tg);

    int lay_ma_xe() const;
    string lay_loai_xe() const;
    int lay_gio_vao() const;
    int lay_tg_do() const;
    double lay_phi() const;

    void dat_ma_xe(int ma);
    void dat_loai_xe(const string& loai);
    void dat_gio_vao(int gio);
    void dat_tg_do(int tg);

    double tinh_phi() const;
    void hien_thi() const;
};

phuong_tien::phuong_tien() : ma_xe(0), loai_xe(""), gio_vao(0), tg_do(0), phi(0) {}

phuong_tien::phuong_tien(int ma, string loai, int gio, int tg)
    : ma_xe(ma), loai_xe(loai), gio_vao(gio), tg_do(tg), phi(0) { phi = tinh_phi(); }

int phuong_tien::lay_ma_xe() const { return ma_xe; }
string phuong_tien::lay_loai_xe() const { return loai_xe; }
int phuong_tien::lay_gio_vao() const { return gio_vao; }
int phuong_tien::lay_tg_do() const { return tg_do; }
double phuong_tien::lay_phi() const { return phi; }

void phuong_tien::dat_ma_xe(int ma) { ma_xe = ma; }
void phuong_tien::dat_loai_xe(const string& loai) { loai_xe = loai; phi = tinh_phi(); }
void phuong_tien::dat_gio_vao(int gio) { gio_vao = gio; phi = tinh_phi(); }
void phuong_tien::dat_tg_do(int tg) { tg_do = tg; phi = tinh_phi(); }

double phuong_tien::tinh_phi() const {
    double gia = (loai_xe == "Car") ? 6.0 : (loai_xe == "Motorcycle") ? 4.0 : 2.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    double tong = 0;
    for (int h = 0; h < tg_do; ++h) {
        if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
        else       tong += gia * 0.90;
    }
    return tong;
}

void phuong_tien::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << loai_xe
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << phi << "\n";
}

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int cho_toi_da;                  
    int so_xe;
    phuong_tien** ds_xe;            

    void mo_rong(int moi);

public:
    bai_xe();
    bai_xe(int ma, char kt);
    bai_xe(const bai_xe& khac);
    bai_xe& operator=(const bai_xe& khac);
    ~bai_xe();

    int lay_ma() const;
    int suc_chua() const;
    bool day() const;
    bool them(const phuong_tien& v);
    bool xoa(int ma_xe);
    int tim_xe(int ma_xe) const;
    void hien_thi() const;
    bool co_loai(const string& loai, int& dem, double& tong) const;
    void hien_thi_loai(const string& loai) const;
};

bai_xe::bai_xe() : bai_xe(0, 'S') {}

bai_xe::bai_xe(int ma, char kt)
    : ma_bai(ma), kich_thuoc(kt),
      cho_toi_da((kt == 'S') ? 1 : (kt == 'M') ? 2 : 3),
      so_xe(0), ds_xe(new phuong_tien*[cho_toi_da]) {
    for (int i = 0; i < cho_toi_da; ++i) ds_xe[i] = nullptr;
}


bai_xe::bai_xe(const bai_xe& khac)
    : ma_bai(khac.ma_bai), kich_thuoc(khac.kich_thuoc),
      cho_toi_da(khac.cho_toi_da), so_xe(khac.so_xe),
      ds_xe(new phuong_tien*[khac.cho_toi_da]) {
    for (int i = 0; i < cho_toi_da; ++i)
        ds_xe[i] = (i < so_xe) ? new phuong_tien(*khac.ds_xe[i]) : nullptr;
}

bai_xe& bai_xe::operator=(const bai_xe& khac) {
    bai_xe tam(khac);               
    swap(ma_bai, tam.ma_bai);
    swap(kich_thuoc, tam.kich_thuoc);
    swap(cho_toi_da, tam.cho_toi_da);
    swap(so_xe, tam.so_xe);
    swap(ds_xe, tam.ds_xe);
    return *this;
}

bai_xe::~bai_xe() {
    for (int i = 0; i < so_xe; ++i) {
        delete ds_xe[i];
        ds_xe[i] = nullptr;
    }
    delete[] ds_xe;
    ds_xe = nullptr;
}

void bai_xe::mo_rong(int moi) {
    if (moi <= cho_toi_da) return;
    phuong_tien** mang_moi = new phuong_tien*[moi];
    for (int i = 0; i < moi; ++i) mang_moi[i] = (i < so_xe) ? ds_xe[i] : nullptr;
    delete[] ds_xe;                 
    ds_xe = mang_moi;
    cho_toi_da = moi;
}

int bai_xe::lay_ma() const { return ma_bai; }
int bai_xe::suc_chua() const { return cho_toi_da; }
bool bai_xe::day() const { return so_xe >= cho_toi_da; }

bool bai_xe::them(const phuong_tien& v) {
    if (day()) mo_rong(cho_toi_da * 2);
    ds_xe[so_xe++] = new phuong_tien(v);
    return true;
}

int bai_xe::tim_xe(int ma_xe) const {
    for (int i = 0; i < so_xe; ++i)
        if (ds_xe[i]->lay_ma_xe() == ma_xe) return i;
    return -1;
}

bool bai_xe::xoa(int ma_xe) {
    int vt = tim_xe(ma_xe);
    if (vt == -1) return false;
    delete ds_xe[vt];
    for (int i = vt; i < so_xe - 1; ++i) ds_xe[i] = ds_xe[i + 1];
    ds_xe[so_xe - 1] = nullptr;
    --so_xe;
    return true;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << so_xe << "/" << suc_chua() << " xe\n";
    for (int i = 0; i < so_xe; ++i) ds_xe[i]->hien_thi();
}

bool bai_xe::co_loai(const string& loai, int& dem, double& tong) const {
    dem = 0; tong = 0;
    for (int i = 0; i < so_xe; ++i)
        if (ds_xe[i]->lay_loai_xe() == loai) { ++dem; tong += ds_xe[i]->lay_phi(); }
    return dem > 0;
}

void bai_xe::hien_thi_loai(const string& loai) const {
    for (int i = 0; i < so_xe; ++i)
        if (ds_xe[i]->lay_loai_xe() == loai) ds_xe[i]->hien_thi();
}

// ===== Ham nhap du lieu an toan =====
void bo_dong() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int nhap_so(const string& nhac, int nho_nhat, int lon_nhat) {
    while (true) {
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
        cout << "Nhap sai, hay nhap lai!\n";
    }
}

string nhap_chu(const string& nhac) {
    cout << nhac;
    string s;
    if (!(cin >> s)) exit(0);
    bo_dong();
    return s;
}

char nhap_kich_thuoc() {
    while (true) {
        string s = nhap_chu("Kich thuoc (S/M/L): ");
        char c = s[0];
        if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';   // doi sang chu hoa
        if (s.size() == 1 && (c == 'S' || c == 'M' || c == 'L')) return c;
        cout << "Chi nhan S, M hoac L!\n";
    }
}

string nhap_loai() {
    while (true) {
        string s = nhap_chu("Loai (Car/Motorcycle/Bicycle): ");
        if (s == "Car" || s == "Motorcycle" || s == "Bicycle") return s;
        cout << "Loai xe khong hop le!\n";
    }
}

class SystemInterface {
private:
    int bai_toi_da;
    int so_bai;
    bai_xe** ds_bai;               

    void mo_rong_ht(int moi);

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
    SystemInterface();
    SystemInterface(const SystemInterface& khac);
    SystemInterface& operator=(const SystemInterface& khac);
    ~SystemInterface();
    bool trung_bai(int ma) const;
    bool trung_xe(int ma) const;
    int tao_id() const;
    void runMenu();
};

SystemInterface::SystemInterface()
    : bai_toi_da(5), so_bai(0), ds_bai(new bai_xe*[bai_toi_da]) {
    for (int i = 0; i < bai_toi_da; ++i) ds_bai[i] = nullptr;
}

SystemInterface::SystemInterface(const SystemInterface& khac)
    : bai_toi_da(khac.bai_toi_da), so_bai(khac.so_bai),
      ds_bai(new bai_xe*[khac.bai_toi_da]) {
    for (int i = 0; i < bai_toi_da; ++i)
        ds_bai[i] = (i < so_bai) ? new bai_xe(*khac.ds_bai[i]) : nullptr;
}

SystemInterface& SystemInterface::operator=(const SystemInterface& khac) {
    SystemInterface tam(khac);
    swap(bai_toi_da, tam.bai_toi_da);
    swap(so_bai, tam.so_bai);
    swap(ds_bai, tam.ds_bai);
    return *this;
}

SystemInterface::~SystemInterface() {
    for (int i = 0; i < so_bai; ++i) {
        delete ds_bai[i];
        ds_bai[i] = nullptr;
    }
    delete[] ds_bai;
    ds_bai = nullptr;
}

void SystemInterface::mo_rong_ht(int moi) {
    if (moi <= bai_toi_da) return;
    bai_xe** mang_moi = new bai_xe*[moi];
    for (int i = 0; i < moi; ++i) mang_moi[i] = (i < so_bai) ? ds_bai[i] : nullptr;
    delete[] ds_bai;
    ds_bai = mang_moi;
    bai_toi_da = moi;
}

int SystemInterface::tim_bai(int ma) const {
    for (int i = 0; i < so_bai; ++i)
        if (ds_bai[i]->lay_ma() == ma) return i;
    return -1;
}

bool SystemInterface::trung_bai(int ma) const { return tim_bai(ma) != -1; }

bool SystemInterface::trung_xe(int ma) const {
    for (int i = 0; i < so_bai; ++i)
        if (ds_bai[i]->tim_xe(ma) != -1) return true;
    return false;
}

int SystemInterface::tao_id() const {
    int ma;
    do { ma = rand() % 9000 + 1000; } while (trung_bai(ma) || trung_xe(ma));
    return ma;
}

void SystemInterface::tao_bai() {
    int ma = nhap_so("Ma bai: ", 1, numeric_limits<int>::max());
    if (trung_bai(ma)) {
        ma = tao_id();
        cout << "Canh bao: trung ma bai! Ma moi: " << ma << "\n";
    }
    char kt = nhap_kich_thuoc();
    if (so_bai == bai_toi_da) mo_rong_ht(bai_toi_da * 2);
    ds_bai[so_bai++] = new bai_xe(ma, kt);
    cout << "Da tao bai " << ma << "\n";
}

void SystemInterface::them_xe() {
    if (so_bai == 0) { cout << "Chua co bai, hay tao bai truoc!\n"; return; }
    int ma = nhap_so("Ma xe: ", 1, numeric_limits<int>::max());
    if (trung_xe(ma)) {
        ma = tao_id();
        cout << "Canh bao: trung ma xe! Ma moi: " << ma << "\n";
    }
    string loai = nhap_loai();
    int gio = nhap_so("Gio vao (0-23): ", 0, 23);
    int tg = nhap_so("Thoi luong (1-23): ", 1, 23);
    phuong_tien v(ma, loai, gio, tg);

   
    int vt = 0;
    for (int i = 0; i < so_bai; ++i)
        if (!ds_bai[i]->day()) { vt = i; break; }
    ds_bai[vt]->them(v);
    cout << "Da them xe " << ma << " vao bai " << ds_bai[vt]->lay_ma()
         << " | Phi: $" << v.lay_phi() << "\n";
}

void SystemInterface::xoa_bai() {
    int ma = nhap_so("Ma bai can xoa: ", 1, numeric_limits<int>::max());
    int vt = tim_bai(ma);
    if (vt == -1) { cout << "Khong tim thay bai\n"; return; }
    delete ds_bai[vt];
    for (int i = vt; i < so_bai - 1; ++i) ds_bai[i] = ds_bai[i + 1];  
    ds_bai[so_bai - 1] = nullptr;
    --so_bai;
    cout << "Da xoa bai " << ma << "\n";
}

void SystemInterface::lay_xe() {
    int ma = nhap_so("Ma xe can lay ra: ", 1, numeric_limits<int>::max());
    for (int i = 0; i < so_bai; ++i)
        if (ds_bai[i]->xoa(ma)) { cout << "Da lay xe ra\n"; return; }
    cout << "Khong tim thay xe\n";
}

void SystemInterface::hien_tat_ca() const {
    if (so_bai == 0) cout << "Chua co bai nao\n";
    for (int i = 0; i < so_bai; ++i) ds_bai[i]->hien_thi();
}

void SystemInterface::hien_theo_bai() const {
    int ma = nhap_so("Ma bai: ", 1, numeric_limits<int>::max());
    int vt = tim_bai(ma);
    if (vt == -1) cout << "Khong tim thay bai\n";
    else ds_bai[vt]->hien_thi();
}

void SystemInterface::liet_ke_loai() const {
    string loai = nhap_loai();
    bool co = false;
    for (int i = 0; i < so_bai; ++i) {
        int dem; double tong;
        if (ds_bai[i]->co_loai(loai, dem, tong)) {
            co = true;
            cout << "Bai " << ds_bai[i]->lay_ma() << ":\n";
            ds_bai[i]->hien_thi_loai(loai);
        }
    }
    if (!co) cout << "Khong co xe loai nay\n";
}

void SystemInterface::bao_cao_phi() const {
    const string ds_loai[3] = {"Car", "Motorcycle", "Bicycle"};
  
    for (int i = -1; i < so_bai; ++i) {
        if (i == -1) cout << "--- Toan he thong ---\n";
        else         cout << "--- Bai " << ds_bai[i]->lay_ma() << " ---\n";
        for (int t = 0; t < 3; ++t) {
            int dem = 0; double tong = 0;
            for (int j = 0; j < so_bai; ++j) {
                if (i != -1 && i != j) continue;
                int d; double s;
                ds_bai[j]->co_loai(ds_loai[t], d, s);
                dem += d; tong += s;
            }
            cout << "  " << ds_loai[t] << ": ";
            if (dem == 0) cout << "khong co xe\n";
            else cout << dem << " xe | TB: $" << tong / dem << "\n";
        }
    }
}

void SystemInterface::runMenu() {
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
             << "9. Thoat\n";
        switch (nhap_so("Chon: ", 1, 9)) {
            case 1: tao_bai(); break;
            case 2: them_xe(); break;
            case 3: xoa_bai(); break;
            case 4: lay_xe(); break;
            case 5: hien_tat_ca(); break;
            case 6: hien_theo_bai(); break;
            case 7: liet_ke_loai(); break;
            case 8: bao_cao_phi(); break;
            case 9: return;
        }
    }
}

int main() {
    cout << fixed;
    cout.precision(2);                // luon hien 2 chu so thap phan
    srand(static_cast<unsigned>(time(0)));
    static SystemInterface sys;      
    sys.runMenu();
    return 0;
}
