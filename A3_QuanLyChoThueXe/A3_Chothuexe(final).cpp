#include <iostream>
#include <string>
using namespace std;

//khai bao
class KhachThue;
class PhuongTien;

int nhapSoNguyenAnToan(const string &loiNhac);
double nhapSoThucKhongAm(const string &loiNhac);
string nhapChuoiKhongRong(const string &loiNhac);

//thoi gian
class ThoiGian {
private:
    int ngay, thang, nam, gio;

    static bool laNamNhuan(int y) {
        return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    }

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

    bool hopLe() const {
        if (nam < 1 || thang < 1 || thang > 12 || gio < 0 || gio > 23)
            return false;
        if (ngay < 1 || ngay > soNgayTrongThang(thang, nam))
            return false;
        return true;
    }

    void nhap() {
        do {
            cout << "Nhap ngay thang nam gio (cach nhau boi dau cach): ";
            if (!(cin >> ngay >> thang >> nam >> gio)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Du lieu khong hop le! Vui long nhap lai.\n";
                ngay = 0;
                continue;
            }
            cin.ignore(10000, '\n');
            if (!hopLe()) {
                cout << "Thoi gian khong hop le! Vui long nhap lai.\n";
            }
        } while (!hopLe());
    }

    void hienThi() const {
        cout << (ngay < 10 ? "0" : "") << ngay << "/"
             << (thang < 10 ? "0" : "") << thang << "/"
             << nam << " "
             << (gio < 10 ? "0" : "") << gio << ":00";
    }

    int getNgay() const { return ngay; }
    int getThang() const { return thang; }
    int getNam() const { return nam; }
    int getGio() const { return gio; }

    long long operator-(const ThoiGian &other) const {
        return this->quyDoiRaGio() - other.quyDoiRaGio();
    }

    long long tinhSoGioThue(const ThoiGian &batDau) const {
        long long h = (*this) - batDau;
        return (h > 0) ? h : 0;
    }

    int tinhSoNgayThue(const ThoiGian &batDau) const {
        long long tongGio = tinhSoGioThue(batDau);
        if (tongGio == 0) return 0;
        return static_cast<int>((tongGio + 23) / 24);
    }

    long long tinhGioTraMuon(const ThoiGian &hanTra) const {
        long long muon = (*this) - hanTra;
        return (muon > 0) ? muon : 0;
    }
};

//khach thue
class KhachThue {
private:
    string maKhach;
    string hoTen;
    int tuoi;
    string loaiBangLai;

public:
    KhachThue(string ma = "", string ten = "", int t = 18, string bang = "Khong") {
        maKhach = ma;
        hoTen = ten;
        tuoi = t;
        loaiBangLai = bang;
    }

    void nhap() {
        maKhach = nhapChuoiKhongRong("Nhap ma khach: ");
        hoTen = nhapChuoiKhongRong("Nhap ho ten: ");
        tuoi = nhapSoNguyenAnToan("Nhap tuoi: ");
        loaiBangLai = nhapChuoiKhongRong("Nhap loai bang lai (Khong/A1/A2/B1/B2/C): ");
    }

    void hienThi() const {
        cout << "Ma khach: " << maKhach << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "Tuoi: " << tuoi << endl;
        cout << "Bang lai: " << loaiBangLai << endl;
    }

    string getMaKhach() const { return maKhach; }
    string getHoTen() const { return hoTen; }
    int getTuoi() const { return tuoi; }
    string getLoaiBangLai() const { return loaiBangLai; }

    bool duDieuKienXeMay() const {
        return tuoi >= 18 && (loaiBangLai == "A1" || loaiBangLai == "A2" ||
                              loaiBangLai == "B1" || loaiBangLai == "B2" ||
                              loaiBangLai == "C");
    }

    bool duDieuKienOTo() const {
        return tuoi >= 18 && (loaiBangLai == "B1" || loaiBangLai == "B2" ||
                              loaiBangLai == "C");
    }
};

//phuong tien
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
        tienDatCoc = (coc >= 0) ? coc : 0;
        trangThai = false;
    }

    virtual ~PhuongTien() {}

    virtual double giaThueNgay() const = 0;
    virtual bool dieuKienThue(const KhachThue &k) const = 0;
    virtual string getLoaiXe() const = 0;

    string getMaXe() const { return maXe; }
    string getTenXe() const { return tenXe; }
    double getTienDatCoc() const { return tienDatCoc; }
    bool getTrangThai() const { return trangThai; }
    void setTrangThai(bool tt) { trangThai = tt; }

    bool capNhatTrangThaiChoThue(bool muonChoThue);
    double tinhTienThueTheoNgay(int soNgay) const;

    virtual void hienThi() const {
        cout << "Ma xe: " << maXe << endl;
        cout << "Ten xe: " << tenXe << endl;
        cout << "Loai xe: " << getLoaiXe() << endl;
        cout << "Gia thue/ngay: " << (long long)giaThueNgay() << endl;
        cout << "Tien dat coc: " << (long long)tienDatCoc << endl;
        cout << "Trang thai: "
             << (trangThai ? "Dang cho thue" : "Con trong")
             << endl;
    }
};

class XeCoDongCo : public PhuongTien {
protected:
    double giaNgay;

public:
    XeCoDongCo(string ma, string ten, double coc, double gia)
        : PhuongTien(ma, ten, coc) {
        giaNgay = (gia >= 0) ? gia : 0;
    }
    void capNhatGiaNgayTuBanPhim();
};

class OTo : public XeCoDongCo {
public:
    OTo(string ma, string ten, double coc, double gia)
        : XeCoDongCo(ma, ten, coc, gia) {}

    double giaThueNgay() const override { return giaNgay; }
    bool dieuKienThue(const KhachThue &k) const override;
    string getLoaiXe() const override { return "OTo"; }
};

class OTo7Cho : public OTo {
public:
    OTo7Cho(string ma, string ten, double coc, double gia)
        : OTo(ma, ten, coc, gia) {}

    double giaThueNgay() const override { return giaNgay; }
    string getLoaiXe() const override { return "OTo7Cho"; }
};

class XeMay : public XeCoDongCo {
public:
    XeMay(string ma, string ten, double coc, double gia)
        : XeCoDongCo(ma, ten, coc, gia) {}

    double giaThueNgay() const override { return giaNgay; }
    bool dieuKienThue(const KhachThue &k) const override;
    string getLoaiXe() const override { return "XeMay"; }
};

class XeDap : public PhuongTien {
private:
    double giaNgay;

public:
    XeDap(string ma, string ten, double coc, double gia)
        : PhuongTien(ma, ten, coc) {
        giaNgay = (gia >= 0) ? gia : 0;
    }

    double giaThueNgay() const override { return giaNgay; }
    bool dieuKienThue(const KhachThue &k) const override { return true; }
    string getLoaiXe() const override { return "XeDap"; }
};

// factory & doi xe
class PhuongTienFactory {
public:
    PhuongTien* taoXe(int loai, string ma, string ten, double coc, double gia);
};

PhuongTien* PhuongTienFactory::taoXe(int loai, string ma, string ten, double coc, double gia) {
    switch (loai) {
        case 1: return new OTo(ma, ten, coc, gia);
        case 2: return new OTo7Cho(ma, ten, coc, gia);
        case 3: return new XeMay(ma, ten, coc, gia);
        case 4: return new XeDap(ma, ten, coc, gia);
        default: return NULL;
    }
}

class DoiXe {
private:
    PhuongTien* dsXe[100];
    int n;

public:
    DoiXe() { n = 0; }

    void themXe(PhuongTien* xe) {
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

    PhuongTien* timXe(string ma) {
        for (int i = 0; i < n; i++) {
            if (dsXe[i]->getMaXe() == ma) {
                return dsXe[i];
            }
        }
        return NULL;
    }

    bool kiemTraXeTrong(string ma) {
        PhuongTien* xe = timXe(ma);
        if (xe == NULL) return false;
        return xe->getTrangThai() == false;
    }

    int getSoLuong() const { return n; }
    PhuongTien* getXeTai(int i) const { return (i >= 0 && i < n) ? dsXe[i] : NULL; }

    void hienThiDanhSach() {
        for (int i = 0; i < n; i++) {
            dsXe[i]->hienThi();
            cout << "---------" << endl;
        }
    }

    ~DoiXe() {
        for (int i = 0; i < n; i++) {
            delete dsXe[i];
        }
    }
};

//hop dong thue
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
    HopDongThue(string maHD, string maX, string ten, int soLuongThue,
                int ngayTre, double giaNgay, double coc = 0.3) {
        maHopDong = maHD;
        maXe = maX;
        tenKhach = ten;
        soLuong = soLuongThue;
        soNgayTre = (ngayTre >= 0) ? ngayTre : 0;
        giaThueNgay = giaNgay;
        tyLeCoc = coc;
    }

    virtual ~HopDongThue() {}

    virtual double tienThue() const = 0;
    virtual double phiPhat() const = 0;
    virtual string getLoaiHopDong() const = 0;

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
        cout << "Tien thue: " << (long long)tienThue() << " VND\n";
        cout << "Phi phat: " << (long long)phiPhat() << " VND\n";
        cout << "Tien coc: " << (long long)tienCoc() << " VND\n";
        cout << "Tong tien: " << (long long)tinhTong() << " VND\n";
        cout << "==================================\n";
    }

    string getMaHopDong() const { return maHopDong; }
    string getMaXe() const { return maXe; }
    string getTenKhach() const { return tenKhach; }
    int getSoLuong() const { return soLuong; }
    void setSoNgayTre(int tre) { soNgayTre = (tre >= 0) ? tre : 0; }
};

class HopDongNgay : public HopDongThue {
public:
    HopDongNgay(string maHD, string maX, string ten, int soNgay, int ngayTre, double giaNgay)
        : HopDongThue(maHD, maX, ten, soNgay, ngayTre, giaNgay) {}

    double tienThue() const override { return giaThueNgay * soLuong; }
    double phiPhat() const override { return giaThueNgay * 1.5 * soNgayTre; }
    string getLoaiHopDong() const override { return "Ngay"; }

    void hienThi() const override {
        HopDongThue::hienThi();
        cout << "Loai hop dong: Thue theo ngay\n";
    }
};

class HopDongThang : public HopDongThue {
private:
    double uuDaiThang;

public:
    HopDongThang(string maHD, string maX, string ten, int soThang,
                 int ngayTre, double giaNgay, double uuDai = 0.15)
        : HopDongThue(maHD, maX, ten, soThang, ngayTre, giaNgay) {
        uuDaiThang = uuDai;
    }

    double tienThue() const override {
        double tienGoc = giaThueNgay * 30 * soLuong;
        return tienGoc * (1.0 - uuDaiThang);
    }

    double phiPhat() const override { return giaThueNgay * 1.5 * soNgayTre; }
    string getLoaiHopDong() const override { return "Thang"; }

    void hienThi() const override {
        HopDongThue::hienThi();
        cout << "Loai hop dong: Thue theo thang\n";
        cout << "Uu dai: " << (long long)(uuDaiThang * 100) << "%\n";
    }
};

// quan ly va chuc nang
struct BanGhiHopDong {
    HopDongThue* hd;
    string loaiXe;
    ThoiGian ngayBatDau;
    ThoiGian hanTra;
    bool dangMo;
    double doanhThuGhiNhan;
};

struct HeThongQuanLy {
    DoiXe doiXe;
    KhachThue dsKhach[100];
    int soKhach = 0;

    BanGhiHopDong dsHD[200];
    int soHD = 0;
};

int timViTriKhach(const HeThongQuanLy &ht, const string &maKH) {
    for (int i = 0; i < ht.soKhach; i++) {
        if (ht.dsKhach[i].getMaKhach() == maKH) return i;
    }
    return -1;
}

int timViTriHopDongMoTheoXe(const HeThongQuanLy &ht, const string &maXe) {
    for (int i = 0; i < ht.soHD; i++) {
        if (ht.dsHD[i].dangMo && ht.dsHD[i].hd != NULL && ht.dsHD[i].hd->getMaXe() == maXe) {
            return i;
        }
    }
    return -1;
}

void khoiTaoDuLieuMau(HeThongQuanLy &ht) {
    PhuongTienFactory factory;
    ht.doiXe.themXe(factory.taoXe(1, "OTO01", "Toyota Vios", 5000000, 600000));
    ht.doiXe.themXe(factory.taoXe(2, "OTO701", "Mitsubishi Xpander", 7000000, 800000));
    ht.doiXe.themXe(factory.taoXe(3, "XM01", "Honda AirBlade", 1500000, 150000));
    ht.doiXe.themXe(factory.taoXe(4, "XD01", "Giant Escape", 300000, 50000));

    ht.dsKhach[ht.soKhach++] = KhachThue("KH01", "Nguyen Van A", 24, "B2");
    ht.dsKhach[ht.soKhach++] = KhachThue("KH02", "Tran Thi B", 20, "A1");
}

void lapHopDongThue(HeThongQuanLy &ht) {
    if (ht.soHD >= 200) {
        cout << "Danh sach hop dong da day!\n";
        return;
    }

    string maKH = nhapChuoiKhongRong("Nhap ma khach thue: ");
    int idxKH = timViTriKhach(ht, maKH);
    if (idxKH == -1) {
        if (ht.soKhach >= 100) {
            cout << "Danh sach khach hang da day!\n";
            return;
        }
        cout << "Khach chua co trong he thong, vui long nhap thong tin:\n";
        ht.dsKhach[ht.soKhach].nhap();
        idxKH = ht.soKhach;
        ht.soKhach++;
    }

    string maXe = nhapChuoiKhongRong("Nhap ma xe muon thue: ");
    PhuongTien* xe = ht.doiXe.timXe(maXe);
    if (xe == NULL) {
        cout << "Khong tim thay xe co ma " << maXe << "!\n";
        return;
    }
    if (xe->getTrangThai()) {
        cout << "Xe dang duoc cho thue!\n";
        return;
    }

    const KhachThue &kh = ht.dsKhach[idxKH];
    if (!xe->dieuKienThue(kh)) {
        cout << "Khach hang khong du dieu kien thue loai xe nay!\n";
        return;
    }

    int loaiHD = nhapSoNguyenAnToan("Chon loai thue (1: Theo ngay, 2: Theo thang): ");
    if (loaiHD != 1 && loaiHD != 2) {
        cout << "Loai hop dong khong hop le!\n";
        return;
    }

    int soLuong = nhapSoNguyenAnToan(loaiHD == 1 ? "Nhap so ngay thue: " : "Nhap so thang thue: ");
    if (soLuong <= 0) {
        cout << "So luong thue phai > 0!\n";
        return;
    }

    ThoiGian batDau;
    cout << "Thoi gian bat dau thue:\n";
    batDau.nhap();

    int gioHan = batDau.getGio();
    int tongNgayHan = (loaiHD == 1) ? soLuong : soLuong * 30;
    ThoiGian hanTra(batDau.getNgay() + tongNgayHan, batDau.getThang(), batDau.getNam(), gioHan);
    if (!hanTra.hopLe()) {
        cout << "Luu y: Han tra du kien duoc ghi nhan theo moc ngay bat dau (nen dung ngay dau thang/trong thang).\n";
        hanTra = batDau;
    }

    string maHD = nhapChuoiKhongRong("Nhap ma hop dong: ");
    HopDongThue* hd = NULL;
    if (loaiHD == 1) {
        hd = new HopDongNgay(maHD, maXe, kh.getHoTen(), soLuong, 0, xe->giaThueNgay());
    } else {
        hd = new HopDongThang(maHD, maXe, kh.getHoTen(), soLuong, 0, xe->giaThueNgay());
    }

    xe->capNhatTrangThaiChoThue(true);
    ht.dsHD[ht.soHD].hd = hd;
    ht.dsHD[ht.soHD].loaiXe = xe->getLoaiXe();
    ht.dsHD[ht.soHD].ngayBatDau = batDau;
    ht.dsHD[ht.soHD].hanTra = hanTra;
    ht.dsHD[ht.soHD].dangMo = true;
    ht.dsHD[ht.soHD].doanhThuGhiNhan = 0;
    ht.soHD++;

    cout << "Lap hop dong thanh cong!\n";
    hd->inHoaDon();
}

void traXeVaTinhTien(HeThongQuanLy &ht) {
    string maXe = nhapChuoiKhongRong("Nhap ma xe tra: ");
    int idx = timViTriHopDongMoTheoXe(ht, maXe);
    if (idx == -1) {
        cout << "Khong tim thay hop dong dang mo cho xe " << maXe << "!\n";
        return;
    }

    PhuongTien* xe = ht.doiXe.timXe(maXe);
    if (xe == NULL) {
        cout << "Loi du lieu xe!\n";
        return;
    }

    ThoiGian ngayTra;
    cout << "Nhap thoi gian tra thuc te:\n";
    ngayTra.nhap();

    long long gioTre = ngayTra.tinhGioTraMuon(ht.dsHD[idx].hanTra);
    int ngayTre = (gioTre == 0) ? 0 : static_cast<int>((gioTre + 23) / 24);
    double phiPhatSinh = nhapSoThucKhongAm("Nhap chi phi phat sinh (hu hong, ve sinh...): ");

    ht.dsHD[idx].hd->setSoNgayTre(ngayTre);
    double tongHoaDon = ht.dsHD[idx].hd->tinhTong() + phiPhatSinh;
    double thanhToanThucTe = tongHoaDon - xe->getTienDatCoc();

    ht.dsHD[idx].hd->inHoaDon();
    cout << "Phi phat sinh them: " << (long long)phiPhatSinh << " VND\n";
    cout << "Tien dat coc da giu: " << (long long)xe->getTienDatCoc() << " VND\n";
    if (thanhToanThucTe >= 0) {
        cout << "Khach can thanh toan them: " << (long long)thanhToanThucTe << " VND\n";
    } else {
        cout << "Hoan coc cho khach: " << (long long)(-thanhToanThucTe) << " VND\n";
    }

    ht.dsHD[idx].doanhThuGhiNhan = ht.dsHD[idx].hd->tienThue() + ht.dsHD[idx].hd->phiPhat() + phiPhatSinh;
    ht.dsHD[idx].dangMo = false;
    xe->capNhatTrangThaiChoThue(false);
    cout << "Tra xe va thanh ly hop dong thanh cong!\n";
}

void danhSachXeDangChoThue(const HeThongQuanLy &ht) {
    cout << "\n=== DANH SACH XE DANG CHO THUE ===\n";
    bool coXe = false;
    for (int i = 0; i < ht.soHD; i++) {
        if (ht.dsHD[i].dangMo && ht.dsHD[i].hd != NULL) {
            coXe = true;
            cout << "- HD: " << ht.dsHD[i].hd->getMaHopDong()
                 << " | Xe: " << ht.dsHD[i].hd->getMaXe()
                 << " (" << ht.dsHD[i].loaiXe << ")"
                 << " | Khach: " << ht.dsHD[i].hd->getTenKhach()
                 << " | Han tra: ";
            ht.dsHD[i].hanTra.hienThi();
            cout << endl;
        }
    }
    if (!coXe) {
        cout << "Hien khong co xe nao dang duoc cho thue.\n";
    }
}

void xeSapDenHanTra(const HeThongQuanLy &ht) {
    ThoiGian mocHienTai;
    cout << "Nhap moc thoi gian hien tai de kiem tra:\n";
    mocHienTai.nhap();
    int nguongNgay = nhapSoNguyenAnToan("Nhap nguong canh bao (so ngay con lai): ");
    if (nguongNgay < 0) nguongNgay = 0;

    long long nguongGio = static_cast<long long>(nguongNgay) * 24;
    cout << "\n=== XE SAP DEN HAN TRA / QUA HAN ===\n";
    bool coXe = false;
    for (int i = 0; i < ht.soHD; i++) {
        if (ht.dsHD[i].dangMo && ht.dsHD[i].hd != NULL) {
            long long conLaiGio = ht.dsHD[i].hanTra - mocHienTai;
            if (conLaiGio <= nguongGio) {
                coXe = true;
                cout << "- Xe: " << ht.dsHD[i].hd->getMaXe()
                     << " | HD: " << ht.dsHD[i].hd->getMaHopDong()
                     << " | Trang thai: " << (conLaiGio < 0 ? "QUA HAN" : "SAP DEN HAN")
                     << " | Han tra: ";
                ht.dsHD[i].hanTra.hienThi();
                cout << endl;
            }
        }
    }
    if (!coXe) {
        cout << "Khong co xe nao sap den han hoac qua han.\n";
    }
}

void doanhThuTheoLoaiXe(const HeThongQuanLy &ht) {
    double dtOTo = 0, dtOTo7 = 0, dtXeMay = 0, dtXeDap = 0;
    int luotOTo = 0, luotOTo7 = 0, luotXeMay = 0, luotXeDap = 0;

    for (int i = 0; i < ht.soHD; i++) {
        if (!ht.dsHD[i].dangMo) {
            const string &loai = ht.dsHD[i].loaiXe;
            double dt = ht.dsHD[i].doanhThuGhiNhan;
            if (loai == "OTo") { dtOTo += dt; luotOTo++; }
            else if (loai == "OTo7Cho") { dtOTo7 += dt; luotOTo7++; }
            else if (loai == "XeMay") { dtXeMay += dt; luotXeMay++; }
            else if (loai == "XeDap") { dtXeDap += dt; luotXeDap++; }
        }
    }

    cout << "\n=== THONG KE DOANH THU THEO LOAI XE ===\n";
    cout << "OTo      : " << luotOTo << " luot | " << (long long)dtOTo << " VND\n";
    cout << "OTo7Cho  : " << luotOTo7 << " luot | " << (long long)dtOTo7 << " VND\n";
    cout << "XeMay    : " << luotXeMay << " luot | " << (long long)dtXeMay << " VND\n";
    cout << "XeDap    : " << luotXeDap << " luot | " << (long long)dtXeDap << " VND\n";
}

void hienThiMenuChinh() {
    cout << "\n================ MENU QUAN LY CHO THUE XE ================\n";
    cout << "1. Lap hop dong thue\n";
    cout << "2. Tra xe va tinh tien\n";
    cout << "3. Danh sach xe dang cho thue\n";
    cout << "4. Xe sap den han tra\n";
    cout << "5. Doanh thu theo loai xe\n";
    cout << "0. Thoat\n";
    cout << "==========================================================\n";
}

//dinh nghia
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

bool PhuongTien::capNhatTrangThaiChoThue(bool muonChoThue) {
    if (muonChoThue && trangThai) return false;
    if (!muonChoThue && !trangThai) return false;
    trangThai = muonChoThue;
    return true;
}

double PhuongTien::tinhTienThueTheoNgay(int soNgay) const {
    if (soNgay <= 0) return 0.0;
    return giaThueNgay() * soNgay;
}

void XeCoDongCo::capNhatGiaNgayTuBanPhim() {
    giaNgay = nhapSoThucKhongAm("Nhap gia thue/ngay moi: ");
}

bool OTo::dieuKienThue(const KhachThue &k) const {
    return k.duDieuKienOTo();
}

bool XeMay::dieuKienThue(const KhachThue &k) const {
    return k.duDieuKienXeMay();
}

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

