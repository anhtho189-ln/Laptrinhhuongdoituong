
#include <iostream>
#include <string>
using namespace std;


class PhuongTienFactory {
public:
    PhuongTien* taoXe(int loai, string ma, string ten,
                      double coc, double gia);
};


PhuongTien* PhuongTienFactory::taoXe(int loai, string ma,
                      string ten, double coc, double gia) {
    switch (loai) {
        case 1:
            return new OTo(ma, ten, coc, gia);

        case 2:
            return new OTo7Cho(ma, ten, coc, gia);

        case 3:
            return new XeMay(ma, ten, coc, gia);

        case 4:
            return new XeDap(ma, ten, coc, gia);

        default:
            return NULL;
    }
}




class DoiXe {
private:
    PhuongTien* dsXe[100];
    int n;

public:
    DoiXe();

    void themXe(PhuongTien* xe);

    PhuongTien* timXe(string ma);

    bool kiemTraXeTrong(string ma);

    void hienThiDanhSach();

    ~DoiXe();
};



DoiXe::DoiXe() {
    n = 0;
}


void DoiXe::themXe(PhuongTien* xe) {
    if (xe == NULL) {
        cout << "Xe khong hop le!" << endl;
        return;
    }

    if (n >= 100) {
        cout << "Danh sach da day!" << endl;
        delete xe;
        return;
    }

    if (timXe(xe->getMaXe()) != NULL) {
        cout << "Ma xe da ton tai!" << endl;
        delete xe;
        return;
    }

    dsXe[n] = xe;
    n++;

    cout << "Them xe thanh cong!" << endl;
}


PhuongTien* DoiXe::timXe(string ma) {
    for (int i = 0; i < n; i++) {
        if (dsXe[i]->getMaXe() == ma) {
            return dsXe[i];
        }
    }

    return NULL;
}


bool DoiXe::kiemTraXeTrong(string ma) {
    PhuongTien* xe = timXe(ma);

    if (xe == NULL) {
        return false;
    }

    return xe->getTrangThai() == false;
}


void DoiXe::hienThiDanhSach() {
    for (int i = 0; i < n; i++) {
        dsXe[i]->hienThi();
        cout << "---------" << endl;
    }
}


DoiXe::~DoiXe() {
    for (int i = 0; i < n; i++) {
        delete dsXe[i];
    }
}

