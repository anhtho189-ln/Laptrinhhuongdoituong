
// khai bao

int nhapSoNguyenAnToan(const string &loiNhac);
double nhapSoThucKhongAm(const string &loiNhac);
string nhapChuoiKhongRong(const string &loiNhac);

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

string nhapChuoiKhongRong(const string &loiNhac) {
    string s;
    while (true) {
        cout << loiNhac;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "Khong duoc de trong, vui long nhap lai.\n";
    }
}

//main
int main() {
    HeThongQuanLy ht;
    khoiTaoDuLieuMau(ht);

    int luaChon;
    do {
        hienThiMenuChinh();
        luaChon = nhapSoNguyenAnToan("Nhap lua chon: ");
        switch (luaChon) {
            case 1: lapHopDongThue(ht); break;
            case 2: traXeVaTinhTien(ht); break;
            case 3: danhSachXeDangChoThue(ht); break;
            case 4: xeSapDenHanTra(ht); break;
            case 5: doanhThuTheoLoaiXe(ht); break;
            case 0: cout << "Tam biet!\n"; break;
            default: cout << "Lua chon khong hop le!\n"; break;
        }
    } while (luaChon != 0);

    for (int i = 0; i < ht.soHD; i++) {
        delete ht.dsHD[i].hd;
    }
    return 0;
}
