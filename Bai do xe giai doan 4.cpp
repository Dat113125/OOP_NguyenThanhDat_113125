#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;
string chuanhoaten(string loai) {
    string thuong = loai;
    for (size_t i = 0; i < thuong.size(); i++)
        thuong[i] = (char)tolower((unsigned char)thuong[i]);
    if (thuong == "car") return "Car";
    if (thuong == "motorcycle") return "Motorcycle";
    if (thuong == "bicycle") return "Bicycle";
    return " ";
}
class phuong_tien{
protected:
    int ma_xe;
    int gio_vao;
    int tg_do;

    double phi_theo_gia(double gia) const {
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
        double tong = 0;
        for (int h = 0; h < tg_do; ++h) {
            if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
            else       tong += gia * 0.90;
        }
        return tong;
    }

    void hien_thi_chung() const {
        cout << "  Ma phuong tien: " << ma_xe << endl;
        cout << "  Loai phuong tien: " << lay_loai_xe() << endl;
        cout << "  Gio vao: " << gio_vao << endl;
        cout << "  Thoi gian do xe: " << tg_do << endl;
        cout << "  Phi do xe: $" << fixed << setprecision(2) << tinh_phi() << endl;
    }

public:
    phuong_tien(int ma, int gio, int tg) {
        ma_xe = ma;
        gio_vao = gio;
        tg_do = tg;
    }
    virtual ~phuong_tien() {}

    phuong_tien(const phuong_tien&) = delete;
    phuong_tien& operator=(const phuong_tien&) = delete;

    int lay_ma_xe() const { return ma_xe; }
    int lay_gio_vao() const { return gio_vao; }
    int lay_tg_do() const { return tg_do; }
    void dat_ma_xe(int ma) { ma_xe = ma; }
    void dat_gio_vao(int gio) { if (gio >= 0 && gio <= 23) gio_vao = gio; }
    void dat_tg_do(int tg) { if (tg >= 1 && tg <= 23) tg_do = tg; }

    virtual double tinh_phi() const = 0;
    virtual void hien_thi() const = 0;
    virtual string lay_loai_xe() const = 0;
};

class xe_oto final : public phuong_tien {
private:
    int so_cho;

public:
    xe_oto(int ma, int gio, int tg, int cho) : phuong_tien(ma, gio, tg) {
        so_cho = cho;
    }
    int lay_so_cho() const { return so_cho; }
    void dat_so_cho(int cho) { if (cho > 0) so_cho = cho; }

    double tinh_phi() const override { return phi_theo_gia(6.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << "  So cho ngoi: " << so_cho << endl;
    }
    string lay_loai_xe() const override { return "Car"; }
};

class xe_may final : public phuong_tien {
private:
    int phan_khoi;  // cc

public:
    xe_may(int ma, int gio, int tg, int cc) : phuong_tien(ma, gio, tg) {
        phan_khoi = cc;
    }
    int lay_phan_khoi() const { return phan_khoi; }
    void dat_phan_khoi(int cc) { if (cc > 0) phan_khoi = cc; }

    double tinh_phi() const override { return phi_theo_gia(4.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << "  Dung tich: " << phan_khoi << " cc" << endl;
    }
    string lay_loai_xe() const override { return "Motorcycle"; }
};

class xe_dap final : public phuong_tien {
private:
    bool chay_dien;

public:
    xe_dap(int ma, int gio, int tg, bool dien) : phuong_tien(ma, gio, tg) {
        chay_dien = dien;
    }
    bool lay_chay_dien() const { return chay_dien; }
    void dat_chay_dien(bool dien) { chay_dien = dien; }

    double tinh_phi() const override { return phi_theo_gia(2.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << "  Loai xe dap: " << (chay_dien ? "Xe dap dien" : "Xe dap thuong") << endl;
    }
    string lay_loai_xe() const override { return "Bicycle"; }
};

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int suc_chua;
    int so_xe;
    phuong_tien** ds_xe;

public:
    bai_xe(int ma, char kt) {
        ma_bai = ma;
        kich_thuoc = kt;
        suc_chua = (kt == 'S') ? 1 : (kt == 'M') ? 2 : 3;
        so_xe = 0;
        ds_xe = new phuong_tien*[suc_chua];
        for (int i = 0; i < suc_chua; i++) ds_xe[i] = nullptr;
    }
    bai_xe(const bai_xe&) = delete;
    bai_xe& operator=(const bai_xe&) = delete;
    ~bai_xe() {
        for (int i = 0; i < so_xe; i++) delete ds_xe[i];
        delete[] ds_xe;
    }

    int lay_ma_bai() const { return ma_bai; }
    int lay_suc_chua() const { return suc_chua; }
    int lay_so_xe() const { return so_xe; }
    bool day() const { return so_xe >= suc_chua; }

    // Doi suc chua: cap mang moi, chep con tro, giai phong mang cu
    bool doi_kich_thuoc(int moi) {
        if (moi < so_xe || moi <= 0) return false;
        phuong_tien** mang_moi = new phuong_tien*[moi];
        for (int i = 0; i < moi; i++)
            mang_moi[i] = (i < so_xe) ? ds_xe[i] : nullptr;
        delete[] ds_xe;
        ds_xe = mang_moi;
        suc_chua = moi;
        return true;
    }

    bool them(phuong_tien* v) {
        if (v == nullptr || day()) return false;
        ds_xe[so_xe++] = v;
        return true;
    }

    bool xoa(int ma_xe) {
        for (int i = 0; i < so_xe; i++) {
            if (ds_xe[i]->lay_ma_xe() == ma_xe) {
                delete ds_xe[i];
                for (int j = i; j < so_xe - 1; ++j) ds_xe[j] = ds_xe[j + 1];
                --so_xe;
                ds_xe[so_xe] = nullptr;
                return true;
            }
        }
        return false;
    }

    bool chua(int ma_xe) const {
        for (int i = 0; i < so_xe; i++)
            if (ds_xe[i]->lay_ma_xe() == ma_xe) return true;
        return false;
    }

    void hien_thi() const {
        cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
             << so_xe << "/" << suc_chua << " xe\n";
        for (int i = 0; i < so_xe; i++) ds_xe[i]->hien_thi();  // da hinh
    }

    bool co_loai(string loai, int& dem, double& tong) const {
        dem = 0; tong = 0;
        for (int i = 0; i < so_xe; i++) {
            if (ds_xe[i]->lay_loai_xe() == loai) {
                ++dem;
                tong += ds_xe[i]->tinh_phi();  // da hinh
            }
        }
        return dem > 0;
    }
};

class SystemInterface {
private:
    bai_xe** ds_bai;
    int suc_chua_bai;
    int so_bai;

    int tim_bai(int ma) const {
        for (int i = 0; i < so_bai; i++)
            if (ds_bai[i]->lay_ma_bai() == ma) return i;
        return -1;
    }

    bool xe_ton_tai(int ma) const {
        for (int i = 0; i < so_bai; i++)
            if (ds_bai[i]->chua(ma)) return true;
        return false;
    }

    void mo_rong_ds_bai() {
        int moi = suc_chua_bai * 2;
        bai_xe** mang_moi = new bai_xe*[moi];
        for (int i = 0; i < moi; i++)
            mang_moi[i] = (i < so_bai) ? ds_bai[i] : nullptr;
        delete[] ds_bai;
        ds_bai = mang_moi;
        suc_chua_bai = moi;
    }

    bool doc_so(int& x) {
        while (!(cin >> x)) {
            if (cin.eof()) return false;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gia tri khong hop le, nhap lai so nguyen: ";
        }
        return true;
    }

public:
    SystemInterface() {
        suc_chua_bai = 3;
        so_bai = 0;
        ds_bai = new bai_xe*[suc_chua_bai];
        for (int i = 0; i < suc_chua_bai; i++) ds_bai[i] = nullptr;
    }
    SystemInterface(const SystemInterface&) = delete;
    SystemInterface& operator=(const SystemInterface&) = delete;
    ~SystemInterface() {
        for (int i = 0; i < so_bai; i++) delete ds_bai[i];
        delete[] ds_bai;
    }

    void runMenu();
};

void SystemInterface::runMenu() {

    while (true) {
        cout << "\n===== QUAN LY BAI DO XE =====\n";
        cout << "1. Tao bai do\n";
        cout << "2. Them xe\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Thoat\n";
        cout << "Chon: ";

        int chon;
        if (!doc_so(chon)) chon = 9;  

        switch (chon) {
        case 1: {
            int ma; char kt;
            cout << "Ma bai: "; if (!doc_so(ma)) break;
            cout << "Kich thuoc (S/M/L): "; cin >> kt;

            kt = (char)toupper((unsigned char)kt);
            if (kt != 'S' && kt != 'M' && kt != 'L') {
                cout << "Kich thuoc khong hop le!\n";
                break;
            }

            if (tim_bai(ma) != -1) {
                cout << "Ma bai da ton tai.\n";
                break;
            }
            if (so_bai == suc_chua_bai) mo_rong_ds_bai();
            ds_bai[so_bai++] = new bai_xe(ma, kt);
            cout << "Da tao bai " << ma << "\n";
            break;
        }

        case 2: {
            if (so_bai == 0) {
                cout << "Chua co bai do nao, hay tao bai.\n";
                break;
            }
            int ma, gio, tg, kieu;
            cout << "Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ";
            if (!doc_so(kieu)) break;
            if (kieu < 1 || kieu > 3) {
                cout << "Loai xe khong hop le!\n";
                break;
            }
            cout << "Ma xe: "; if (!doc_so(ma)) break;
            if (xe_ton_tai(ma)) {
                cout << "Ma xe da ton tai.\n";
                break;
            }
            cout << "Gio vao (0-23): "; if (!doc_so(gio)) break;
            cout << "Thoi luong (1-23): "; if (!doc_so(tg)) break;
            if (gio < 0 || gio > 23 || tg < 1 || tg > 23 || gio + tg > 24) {
                cout << "Gio vao hoac thoi luong khong hop le (phai ket thuc trong ngay)!\n";
                break;
            }
            phuong_tien* v = nullptr;
            if (kieu == 1) {
                int cho;
                cout << "So cho ngoi: "; if (!doc_so(cho)) break;
                if (cho <= 0) { cout << "So cho khong hop le!\n"; break; }
                v = new xe_oto(ma, gio, tg, cho);
            } else if (kieu == 2) {
                int cc;
                cout << "Dung tich xi-lanh (cc): "; if (!doc_so(cc)) break;
                if (cc <= 0) { cout << "Dung tich khong hop le!\n"; break; }
                v = new xe_may(ma, gio, tg, cc);
            } else {
                int dien;
                cout << "Xe dap dien? (1 = Co, 0 = Khong): "; if (!doc_so(dien)) break;
                v = new xe_dap(ma, gio, tg, dien != 0);
            }

            bool ok = false;
            for (int i = 0; i < so_bai && !ok; i++)
                if (!ds_bai[i]->day()) ok = ds_bai[i]->them(v);
            if (ok) cout << "Da them xe " << ma << " | Phi: $" << fixed << setprecision(2) << v->tinh_phi() << "\n";
            else {
                delete v;  
                cout << "Tat ca bai da day.\n";
            }
            break;
        }

        case 3: {
            int ma;
            cout << "Ma bai can xoa: "; if (!doc_so(ma)) break;
            int idx = tim_bai(ma);
            if (idx == -1) {
                cout << "Khong tim thay bai " << ma << "\n";
                break;
            }
            delete ds_bai[idx];  // ~bai_xe giai phong toan bo xe ben trong
            for (int i = idx; i < so_bai - 1; i++) ds_bai[i] = ds_bai[i + 1];
            so_bai--;
            ds_bai[so_bai] = nullptr;
            cout << "Da xoa bai " << ma << "\n";
            break;
        }

        case 4: {
            int ma;
            cout << "Ma xe can lay ra: "; if (!doc_so(ma)) break;
            bool ok = false;
            for (int i = 0; i < so_bai && !ok; i++) ok = ds_bai[i]->xoa(ma);
            cout << (ok ? "Da lay xe ra\n" : "Khong tim thay xe\n");
            break;
        }

        case 5:
            if (so_bai == 0) cout << "Chua co bai do nao.\n";
            for (int i = 0; i < so_bai; i++) ds_bai[i]->hien_thi();
            break;

        case 6: {
            int ma;
            cout << "Ma bai: "; if (!doc_so(ma)) break;
            int chiso = tim_bai(ma);
            if (chiso != -1) ds_bai[chiso]->hien_thi();
            else cout << "Khong tim thay bai " << ma << "\n";
            break;
        }

        case 7: {
            string loai;
            cout << "Loai xe: "; cin >> loai;
            loai = chuanhoaten(loai);
            if (loai == "") {
                cout << "Loai xe khong hop le!\n";
                break;
            }
            int dem; double tong;
            bool tim_thay = false;
            for (int i = 0; i < so_bai; i++) {
                if (ds_bai[i]->co_loai(loai, dem, tong)) {
                    ds_bai[i]->hien_thi();
                    tim_thay = true;
                }
            }
            if (!tim_thay) cout << "Khong co xe loai " << loai << "\n";
            break;
        }

        case 8: {
            string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
            for (int t = 0; t < 3; ++t) {
                int dem = 0; double tong = 0;
                int d; double s;
                for (int i = 0; i < so_bai; i++) {
                    ds_bai[i]->co_loai(loai_arr[t], d, s);
                    dem += d; tong += s;
                }
                cout << loai_arr[t] << ": ";
                if (dem == 0) cout << "khong co xe\n";
                else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
            }
            break;
        }

        case 9:
            cout << "Dang thoat chuong trinh..." << endl;
            return; 

        default:
            cout << "Lua chon khong hop le\n";
            break;
        }
    }
}
int main() {
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
