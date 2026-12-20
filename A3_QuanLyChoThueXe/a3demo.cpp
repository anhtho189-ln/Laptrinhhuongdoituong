
#include <iostream>
#include <string>
using namespace std;

class KhachThue;

int nhapSoNguyenAnToan(const string &loiNhac);
double nhapSoThucKhongAm(const string &loiNhac);

//phuongtien

class PhuongTien {
protected:
    string maXe;
    string tenXe;
    double tienDatCoc;
    bool trangThai;

public:
    PhuongTien(string ma, string ten, double coc) {
        maXe = ma;
        tenXe = ten;
        tienDatCoc = coc;
        trangThai = false;
    }

    virtual ~PhuongTien() {}

    virtual double giaThueNgay() const = 0;

    virtual bool dieuKienThue(const KhachThue &k) const = 0;

    string getMaXe() const {
        return maXe;
    }

    string getTenXe() const {
        return tenXe;
    }

    double getTienDatCoc() const {
        return tienDatCoc;
    }

    bool getTrangThai() const {
        return trangThai;
    }

    void setTrangThai(bool tt) {
        trangThai = tt;
    }

    bool capNhatTrangThaiChoThue(bool muonChoThue);
    double tinhTienThueTheoNgay(int soNgay) const;

    virtual void hienThi() const {
        cout << "Ma xe: " << maXe << endl;
        cout << "Ten xe: " << tenXe << endl;
        cout << "Gia thue/ngay: " << giaThueNgay() << endl;
        cout << "Tien dat coc: " << tienDatCoc << endl;
        cout << "Trang thai: "
             << (trangThai ? "Dang cho thue" : "Con trong")
             << endl;
    }
};

//xe co dong co

class XeCoDongCo : public PhuongTien {
protected:
    double giaNgay;

public:
    XeCoDongCo(string ma, string ten, double coc, double gia)
        : PhuongTien(ma, ten, coc) {
        giaNgay = gia;
    }
    void capNhatGiaNgayTuBanPhim();
};

// o to

class OTo : public XeCoDongCo {
public:
    OTo(string ma, string ten, double coc, double gia)
        : XeCoDongCo(ma, ten, coc, gia) {}

    double giaThueNgay() const override {
        return giaNgay;
    }

    bool dieuKienThue(const KhachThue &k) const override;
};

//o to 7 cho

class OTo7Cho : public OTo {
public:
    OTo7Cho(string ma, string ten, double coc, double gia)
        : OTo(ma, ten, coc, gia) {}

    double giaThueNgay() const override {
        return giaNgay;
    }
};

// xe may

class XeMay : public XeCoDongCo {
public:
    XeMay(string ma, string ten, double coc, double gia)
        : XeCoDongCo(ma, ten, coc, gia) {}

    double giaThueNgay() const override {
        return giaNgay;
    }

    bool dieuKienThue(const KhachThue &k) const override;
};

//xe dap

class XeDap : public PhuongTien {
private:
    double giaNgay;

public:
    XeDap(string ma, string ten, double coc, double gia)
        : PhuongTien(ma, ten, coc) {
        giaNgay = gia;
    }

    double giaThueNgay() const override {
        return giaNgay;
    }

    bool dieuKienThue(const KhachThue &k) const override {
        return true;
    }
};

//ham rieng, kiem tra du lieu

int nhapSoNguyenAnToan(const string &loiNhac) {
    int giaTri;
    while (true) {
        cout << loiNhac;
        if (cin >> giaTri) {
            cin.ignore(10000, '\n');
            return giaTri;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Du lieu khong hop le, vui long nhap lai.\n";
    }
}

double nhapSoThucKhongAm(const string &loiNhac) {
    double giaTri;
    while (true) {
        cout << loiNhac;
        if (cin >> giaTri && giaTri >= 0) {
            cin.ignore(10000, '\n');
            return giaTri;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Gia tri khong hop le (>= 0), vui long nhap lai.\n";
    }
}

bool PhuongTien::capNhatTrangThaiChoThue(bool muonChoThue) {
    if (muonChoThue && trangThai) {
        return false;
    }
    if (!muonChoThue && !trangThai) {
        return false;
    }
    trangThai = muonChoThue;
    return true;
}

double PhuongTien::tinhTienThueTheoNgay(int soNgay) const {
    if (soNgay <= 0) {
        return 0.0;
    }
    return giaThueNgay() * soNgay;
}

void XeCoDongCo::capNhatGiaNgayTuBanPhim() {
    giaNgay = nhapSoThucKhongAm("Nhap gia thue/ngay moi: ");
}

// main
