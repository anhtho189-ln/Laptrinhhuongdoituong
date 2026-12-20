
#include <iostream>
#include <string>
using namespace std;


class HopDongThue {
protected:
    string maHopDong;
    string maXe;
    string tenKhach;

    int soLuong;   
    int soNgayTre;     
    double giaThueNgay;
    double tyLeCoc;

public:
    HopDongThue(string maHD, string maX, string ten, int soLuongThue,int ngayTre, double giaNgay,double coc = 0.3) {

        maHopDong = maHD;
        maXe = maX;
        tenKhach = ten;
        soLuong = soLuongThue;
        soNgayTre = ngayTre;
        giaThueNgay = giaNgay;
        tyLeCoc = coc;
    }

    virtual ~HopDongThue() {}


    virtual double tienThue() const = 0;
    virtual double phiPhat() const = 0;

    virtual double tienCoc() const {
        return tienThue() * tyLeCoc;
    }


    double tinhTong() const {
        return tienThue() + phiPhat() + tienCoc();
    }


    virtual void hienThi() const {
        cout << "\n========== HOP DONG THUE ==========\n";
        cout << "Ma hop dong: " << maHopDong << endl;
        cout << "Ma xe: " << maXe << endl;
        cout << "Ten khach: " << tenKhach << endl;
        cout << "So luong thue: " << soLuong << endl;
        cout << "So ngay tre: " << soNgayTre << endl;
    }

    void inHoaDon() const {
        hienThi();

        cout << fixed << setprecision(0);

        cout << "Tien thue: "
             << tienThue() << " VND\n";

        cout << "Phi phat: "
             << phiPhat() << " VND\n";

        cout << "Tien coc: "
             << tienCoc() << " VND\n";

        cout << "Tong tien: "
             << tinhTong() << " VND\n";

        cout << "==================================\n";
    }

    string getMaHopDong() const {
        return maHopDong;
    }
};



class HopDongNgay : public HopDongThue {
public:
    HopDongNgay(string maHD, string maX,
                string ten, int soNgay,
                int ngayTre, double giaNgay)
        : HopDongThue(maHD, maX, ten,
                      soNgay, ngayTre, giaNgay) {
    }

 
    double tienThue() const override {
        return giaThueNgay * soLuong;
    }


    double phiPhat() const override {
        return giaThueNgay * 1.5 * soNgayTre;
    }

    void hienThi() const override {
        HopDongThue::hienThi();
        cout << "Loai hop dong: Thue theo ngay\n";
    }
};


class HopDongThang : public HopDongThue {
private:
    double uuDaiThang;

public:
    HopDongThang(string maHD, string maX,
                 string ten, int soThang,
                 int ngayTre, double giaNgay,
                 double uuDai = 0.15)
        : HopDongThue(maHD, maX, ten,
                      soThang, ngayTre, giaNgay) {

        uuDaiThang = uuDai;
    }

    double tienThue() const override {
        double tienGoc = giaThueNgay * 30 * soLuong;
        return tienGoc * (1 - uuDaiThang);
    }

    double phiPhat() const override {
        return giaThueNgay * 1.5 * soNgayTre;
    }

    void hienThi() const override {
        HopDongThue::hienThi();
        cout << "Loai hop dong: Thue theo thang\n";
        cout << "Uu dai: " << uuDaiThang * 100 << "%\n";
    }
};



 
