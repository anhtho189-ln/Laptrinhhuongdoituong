#include <iostream>
#include <string>
using namespace std;

// LOP THOI GIAN 
class ThoiGian {
private:
    int ngay, thang, nam, gio;

    // Kiem tra nam nhuan
    static bool laNamNhuan(int y) {
        return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    }

    // Tra ve so ngay trong thang
    static int soNgayTrongThang(int m, int y) {
        switch (m) {
            case 4: case 6: case 9: case 11:
                return 30;
            case 2:
                return laNamNhuan(y) ? 29 : 28;
            default:
                return 31;
        }
    }

    // Quy doi moc thoi gian ra tong so gio (tu nam 1) de tinh chenh lech
    long long quyDoiRaGio() const {
        long long tongNgay = 0;
        for (int y = 1; y < nam; y++) {
            tongNgay += laNamNhuan(y) ? 366 : 365;
        }
        for (int m = 1; m < thang; m++) {
            tongNgay += soNgayTrongThang(m, nam);
        }
        tongNgay += (ngay - 1);
        return tongNgay * 24 + gio;
    }

public:
    ThoiGian(int d = 1, int m = 1, int y = 2026, int g = 0) {
        ngay = d;
        thang = m;
        nam = y;
        gio = g;
    }

    // Kiem tra tinh hop le cua moc thoi gian
    bool hopLe() const {
        if (nam < 1 || thang < 1 || thang > 12 || gio < 0 || gio > 23)
            return false;
        if (ngay < 1 || ngay > soNgayTrongThang(thang, nam))
            return false;
        return true;
    }

    // Nhap thoi gian (co kiem tra hop le)
    void nhap() {
        do {
            cout << "Nhap ngay thang nam gio (cach nhau boi dau cach): ";
            cin >> ngay >> thang >> nam >> gio;
            if (!hopLe()) {
                cout << "Thoi gian khong hop le! Vui long nhap lai.\n";
            }
        } while (!hopLe());
    }

    // Hien thi thoi gian
    void hienThi() const {
        cout << (ngay < 10 ? "0" : "") << ngay << "/"
             << (thang < 10 ? "0" : "") << thang << "/"
             << nam << " "
             << (gio < 10 ? "0" : "") << gio << ":00";
    }

    // Getter
    int getNgay() const { return ngay; }
    int getThang() const { return thang; }
    int getNam() const { return nam; }
    int getGio() const { return gio; }

    // Nap chong toan tu - : tra ve chenh lech tinh theo SO GIO (this - other)
    long long operator-(const ThoiGian &other) const {
        return this->quyDoiRaGio() - other.quyDoiRaGio();
    }

    // Tinh so gio thue (neu <= 0 thi tra ve 0)
    long long tinhSoGioThue(const ThoiGian &batDau) const {
        long long h = (*this) - batDau;
        return (h > 0) ? h : 0;
    }

    // Tinh so ngay thue (lam tron len: cu le 1 gio tinh la 1 ngay)
    int tinhSoNgayThue(const ThoiGian &batDau) const {
        long long tongGio = tinhSoGioThue(batDau);
        if (tongGio == 0) return 0;
        return static_cast<int>((tongGio + 23) / 24);
    }

    // Tinh so gio tra muon so voi han tra (neu tra dung/som hon thi = 0)
    long long tinhGioTraMuon(const ThoiGian &hanTra) const {
        long long muon = (*this) - hanTra;
        return (muon > 0) ? muon : 0;
    }
};

//LOP KHACH THUE 
class KhachThue {
private:
    string maKhach;
    string hoTen;
    int tuoi;
    string loaiBangLai; // "Khong", "A1", "A2", "B1", "B2", "C"...

public:
    KhachThue(string ma = "", string ten = "", int t = 18, string bang = "Khong") {
        maKhach = ma;
        hoTen = ten;
        tuoi = t;
        loaiBangLai = bang;
    }

    void nhap() {
        cout << "Nhap ma khach: ";
        cin >> maKhach;
        cin.ignore();
        cout << "Nhap ho ten: ";
        getline(cin, hoTen);
        cout << "Nhap tuoi: ";
        cin >> tuoi;
        cout << "Nhap loai bang lai (Khong/A1/A2/B1/B2/C): ";
        cin >> loaiBangLai;
    }

    void hienThi() const {
        cout << "Ma khach: " << maKhach << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "Tuoi: " << tuoi << endl;
        cout << "Bang lai: " << loaiBangLai << endl;
    }

    // Getter
    string getMaKhach() const { return maKhach; }
    string getHoTen() const { return hoTen; }
    int getTuoi() const { return tuoi; }
    string getLoaiBangLai() const { return loaiBangLai; }

    // Kiem tra dieu kien thue xe may (tu 18 tuoi tro len va co bang lai A1/A2 tro len)
    bool duDieuKienXeMay() const {
        return tuoi >= 18 && (loaiBangLai == "A1" || loaiBangLai == "A2" ||
                              loaiBangLai == "B1" || loaiBangLai == "B2" ||
                              loaiBangLai == "C");
    }

    // Kiem tra dieu kien thue o to (tu 18 tuoi tro len va co bang lai B1/B2/C)
    bool duDieuKienOTo() const {
        return tuoi >= 18 && (loaiBangLai == "B1" || loaiBangLai == "B2" ||
                              loaiBangLai == "C");
    }
};

int main() {
    cout << "=== TEST LOP THOI GIAN ===" << endl;
    ThoiGian bd(28, 2, 2024, 8);   // Nam nhuan 2024
    ThoiGian tra(1, 3, 2024, 10);  // Cach 2 ngay 2 gio = 50 gio
    ThoiGian han(1, 3, 2024, 8);   // Han tra luc 8h

    cout << "Thoi gian bat dau: "; bd.hienThi(); cout << endl;
    cout << "Thoi gian tra:     "; tra.hienThi(); cout << endl;
    cout << "So gio thue:       " << tra.tinhSoGioThue(bd) << " gio" << endl;
    cout << "So ngay thue:      " << tra.tinhSoNgayThue(bd) << " ngay" << endl;
    cout << "So gio tra muon:   " << tra.tinhGioTraMuon(han) << " gio" << endl;

    cout << "\n=== TEST LOP KHACH THUE ===" << endl;
    KhachThue k1("KH01", "Nguyen Van A", 20, "A1");
    k1.hienThi();
    cout << "Du dieu kien thue xe may: " << (k1.duDieuKienXeMay() ? "Co" : "Khong") << endl;
    cout << "Du dieu kien thue o to:   " << (k1.duDieuKienOTo() ? "Co" : "Khong") << endl;

    cout << endl;
    KhachThue k2("KH02", "Tran Thi B", 22, "B2");
    k2.hienThi();
    cout << "Du dieu kien thue xe may: " << (k2.duDieuKienXeMay() ? "Co" : "Khong") << endl;
    cout << "Du dieu kien thue o to:   " << (k2.duDieuKienOTo() ? "Co" : "Khong") << endl;

    return 0;
}
