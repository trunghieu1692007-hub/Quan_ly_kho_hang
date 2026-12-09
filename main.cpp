#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "10.TatCa.h"
#include "Database.h"
#include <vector>

using namespace std;

const int MAX_KHO_QUAN_LY = MAX_KHO;

CayMatHang cay;
vector<QuanLyLo> dsHangDoi;
int soHangDoi = 0;

Kho dsKho[MAX_KHO_QUAN_LY];
SoDoKho dsSoDo[MAX_KHO_QUAN_LY];
HeThongChong dsChong[MAX_KHO_QUAN_LY];
int soKhoThucTe = 0;

DoThiKho doThi;
DanhSachLichSu lichSu;
StackHoanTac stackHoanTac;

sqlite3* database = nullptr;
const char* TEN_DATABASE = "QuanLyKho_TrungBinh - Test.db";

void dongBoDatabase() {
    if (!database) return;
    string loi;
    if (!luuDuLieu(database, cay, dsHangDoi,
                   dsKho, dsSoDo, dsChong, soKhoThucTe,
                   doThi, lichSu, loi)) {
        cerr << "\n[Loi] Khong the luu du lieu vao SQLite: " << loi << "\n";
    }
}

int nhapSoNguyen(const string& thongBao) {
    int x;
    while (true) {
        cout << thongBao;
        if (cin >> x) return x;
        cout << "Du lieu khong hop le. Vui long nhap so nguyen!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

long long nhapSoNguyenLon(const string& thongBao) {
    long long x;
    while (true) {
        cout << thongBao;
        if (cin >> x) return x;
        cout << "Du lieu khong hop le. Vui long nhap lai!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string nhapChuoi(const string& thongBao) {
    string s;
    cout << thongBao;
    getline(cin >> ws, s);
    return s;
}

ngay nhapNgay(const string& thongBao, bool choPhepKhongCo = false) {
    ngay d;
    cout << thongBao << "\n";
    d.date = nhapSoNguyen("  Ngay: ");
    d.month = nhapSoNguyen("  Thang: ");
    d.year = nhapSoNguyen("  Nam (nhap 0 neu khong co HSD): ");
    if (choPhepKhongCo && d.year == 0) {
        d.date = d.month = 0;
    }
    return d;
}

void inNgay(const ngay& d) {
    if (d.year == 0) cout << "Khong co";
    else cout << d.date << "/" << d.month << "/" << d.year;
}

int timHangDoi(const string& maHang) {
    for (int i = 0; i < static_cast<int>(dsHangDoi.size()); ++i) {
        if (dsHangDoi[i].maHang == maHang)
            return i;
    }
    return -1;
}

int taoHangDoiNeuChuaCo(const string& maHang) {
    int i = timHangDoi(maHang);
    if (i != -1) return i;

    dsHangDoi.emplace_back();

    i = static_cast<int>(dsHangDoi.size()) - 1;

    dsHangDoi[i].maHang = maHang;
    khoiTaoHangDoi(dsHangDoi[i].hangDoi);

    soHangDoi = static_cast<int>(dsHangDoi.size());

    return i;
}

int timKho(const string& maKho) {
    for (int i = 0; i < soKhoThucTe; ++i)
        if (dsKho[i].maKho == maKho) return i;
    return -1;
}

int timKhoPallet(const string& maPallet, int& day, int& ke, int& tang) {
    for (int i = 0; i < soKhoThucTe; ++i)
        if (timViTriPallet(dsSoDo[i], maPallet, day, ke, tang)) return i;
    return -1;
}

void ghiLichSu(const string& maPhieu, const string& loai,
               const string& maLo, const string& maKho,
               const string& maKhoDich, int soLuong, const ngay& ngayLap) {
    PhieuNhapXuat p;
    p.maPhieu = maPhieu;
    p.loaiPhieu = loai;
    p.maLo = maLo;
    p.maKho = maKho;
    p.maKhoDich = maKhoDich;
    p.soLuong = soLuong;
    p.ngayLap = ngayLap;
    p.daHoanTac = false;
    NodePhieu* node = themPhieu(lichSu, p);
    dayPhieuHoanTac(stackHoanTac, node);
}

// -------------------- CHUC NANG 1: QUAN LY MAT HANG --------------------

void themMatHangMenu() {
    MatHang mh;
    mh.maHang = nhapChuoi("Ma hang: ");
    if (timMatHang(cay, mh.maHang)) {
        cout << "Ma hang da ton tai!\n";
        return;
    }
    mh.tenHang = nhapChuoi("Ten hang: ");
    mh.donViTinh = nhapChuoi("Don vi tinh: ");
    mh.donGia = nhapSoNguyenLon("Don gia: ");
    mh.mucTonToiThieu = nhapSoNguyen("Muc ton toi thieu: ");
    mh.soLuongTon = 0;
    int hsd = nhapSoNguyen("Co han su dung? (1: Co, 0: Khong): ");
    mh.coHanSuDung = (hsd == 1);

    if (mh.donGia < 0 || mh.mucTonToiThieu < 0) {
        cout << "Don gia va muc ton khong duoc am!\n";
        return;
    }
    if (themMatHang(cay, mh)) cout << "Them mat hang thanh cong!\n";
    else cout << "Khong the them mat hang.\n";
}

void suaMatHangMenu() {
    string ma = nhapChuoi("Nhap ma hang can sua: ");
    MatHang* p = timMatHang(cay, ma);
    if (!p) {
        cout << "Khong tim thay mat hang!\n";
        return;
    }
    MatHang mh = *p;
    cout << "Nhap thong tin moi (so luong ton hien tai duoc giu nguyen).\n";
    mh.tenHang = nhapChuoi("Ten hang: ");
    mh.donViTinh = nhapChuoi("Don vi tinh: ");
    mh.donGia = nhapSoNguyenLon("Don gia: ");
    mh.mucTonToiThieu = nhapSoNguyen("Muc ton toi thieu: ");
    mh.coHanSuDung = (nhapSoNguyen("Co HSD? (1: Co, 0: Khong): ") == 1);
    if (mh.donGia < 0 || mh.mucTonToiThieu < 0) {
        cout << "Du lieu khong hop le!\n";
        return;
    }
    suaMatHang(cay, mh);
    cout << "Cap nhat thanh cong!\n";
}

void xoaMatHangMenu() {
    string ma = nhapChuoi("Ma hang can xoa: ");
    MatHang* mh = timMatHang(cay, ma);
    if (!mh) {
        cout << "Khong tim thay mat hang!\n";
        return;
    }
    if (mh->soLuongTon != 0) {
        cout << "Khong the xoa mat hang dang con ton kho!\n";
        return;
    }
    if (xoaMatHang(cay, ma)) cout << "Da xoa mat hang.\n";
}

void menuMatHang() {
    int chon;
    do {
        cout << "\n===== QUAN LY MAT HANG (AVL) =====\n"
             << "1. Them mat hang\n2. Sua mat hang\n3. Xoa mat hang\n"
             << "4. Tim mat hang theo ma\n5. Hien thi danh sach\n"
             << "0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        switch (chon) {
            case 1: themMatHangMenu(); break;
            case 2: suaMatHangMenu(); break;
            case 3: xoaMatHangMenu(); break;
            case 4: {
                string ma = nhapChuoi("Ma hang: ");
                MatHang* mh = timMatHang(cay, ma);
                if (mh) {
                    MatHang a[1] = {*mh};
                    inMangMatHang(a, 1);
                } else cout << "Khong tim thay!\n";
                break;
            }
            case 5: inMatHang(cay); break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
        dongBoDatabase();
    } while (chon != 0);
}

// -------------------- CHUC NANG 2: NHAP XUAT FIFO --------------------

void nhapLoHangMenu() {
    string maHang = nhapChuoi("Ma hang can nhap: ");
    MatHang* mh = timMatHang(cay, maHang);
    if (!mh) {
        cout << "Mat hang chua ton tai. Hay them mat hang truoc.\n";
        return;
    }
    LoHang lo;
    lo.maHang = maHang;
    lo.maLo = nhapChuoi("Ma lo: ");
    lo.soLuong = nhapSoNguyen("So luong nhap: ");
    if (lo.soLuong <= 0) {
        cout << "So luong phai lon hon 0!\n";
        return;
    }
    lo.ngayNhap = nhapNgay("Ngay nhap:");
    if (mh->coHanSuDung) lo.hanSuDung = nhapNgay("Han su dung:");
    else {
        lo.hanSuDung.date = lo.hanSuDung.month = lo.hanSuDung.year = 0;
    }

    int idx = taoHangDoiNeuChuaCo(maHang);
    int soLoCu = dsHangDoi[idx].hangDoi.soLo;
    nhapLoVaoHangDoi(dsHangDoi[idx].hangDoi, lo);
    if (dsHangDoi[idx].hangDoi.soLo == soLoCu) {
        cout << "Nhap lo that bai.\n";
        return;
    }
    mh->soLuongTon += lo.soLuong;
    cout << "Nhap kho thanh cong. Ton hien tai: " << mh->soLuongTon << "\n";
    string maPhieu = nhapChuoi("Ma phieu nhap: ");
    ghiLichSu(maPhieu, "NHAP", lo.maLo, "", "", lo.soLuong, lo.ngayNhap);
}

void xuatLoHangMenu() {
    string maHang = nhapChuoi("Ma hang can xuat: ");
    MatHang* mh = timMatHang(cay, maHang);
    if (!mh) {
        cout << "Khong tim thay mat hang!\n";
        return;
    }
    int sl = nhapSoNguyen("So luong can xuat: ");
    if (sl <= 0 || sl > mh->soLuongTon) {
        cout << "So luong xuat khong hop le hoac vuot ton kho!\n";
        return;
    }
    int idx = timHangDoi(maHang);
    if (idx == -1) {
        cout << "Mat hang chua co hang doi lo FIFO.\n";
        return;
    }
    // Cho nguoi dung lua chon phuong thuc xuat
    cout << "\n===== CHON PHUONG THUC XUAT =====\n";
    cout << "1. Xuat theo FIFO\n";
    cout << "2. Xuat theo FEFO\n";

    int cachXuat = nhapSoNguyen("Lua chon: ");

    if (cachXuat != 1 && cachXuat != 2) {
        cout << "Lua chon khong hop le!\n";
        return;
    }

    int daXuat = 0;

    if (cachXuat == 1) {
        daXuat = xuatKhoFIFO(dsHangDoi[idx].hangDoi, sl);
    }
    else {
        daXuat = xuatKhoFEFO(dsHangDoi[idx].hangDoi, sl);
    }

    // Cap nhat tong so luong ton kho
    mh->soLuongTon -= daXuat;

    cout << "Thuc te da xuat: " << daXuat << "\n";
    
    cout << "Thuc te da xuat: " << daXuat << "\n";
    if (daXuat > 0) {
        string maPhieu = nhapChuoi("Ma phieu xuat: ");
        string maKho = nhapChuoi("Ma kho xuat: ");
        ngay ngayLap = nhapNgay("Nhap ngay lap phieu:");
        // Truong maLo duoc dung de luu maHang cho phieu XUAT,
        // vi cau truc PhieuNhapXuat hien chua co truong maHang.
        ghiLichSu(maPhieu, "XUAT", maHang, maKho, "", daXuat, ngayLap);
    }
}

void menuNhapXuat() {
    int chon;
    do {
        cout << "\n===== NHAP XUAT KHO =====\n"
             << "1. Nhap lo hang\n"
             << "2. Xuat hang (FIFO / FEFO)\n"
             << "3. Xem hang doi cua mot mat hang\n"
             << "0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        switch (chon) {
            case 1: nhapLoHangMenu(); break;
            case 2: xuatLoHangMenu(); break;
            case 3: {
                string ma = nhapChuoi("Ma hang: ");
                int i = timHangDoi(ma);
                if (i == -1) cout << "Chua co lo hang nao.\n";
                else inHangDoi(dsHangDoi[i].hangDoi);
                break;
            }
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
        dongBoDatabase();
    } while (chon != 0);
}

// -------------------- CHUC NANG 3: XEP CHONG PALLET --------------------

void menuXepChong() {
    int chon;
    do {
        cout << "\n===== XEP CHONG PALLET (STACK - NHIEU CHONG) =====\n"
             << "1. Xep pallet vao kho\n2. Lay pallet tren cung cua mot chong\n"
             << "3. Xem chong pallet cua kho\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) {
            string maKho = nhapChuoi("Ma kho: ");
            int ik = timKho(maKho);
            if (ik == -1) { cout << "Kho chua ton tai!\n"; continue; }
            Pallet p;
            p.maPallet = nhapChuoi("Ma pallet: ");
            p.maLo = nhapChuoi("Ma lo: ");
            p.maKho = maKho;
            p.soLuong = nhapSoNguyen("So luong tren pallet: ");
            p.trongLuong = nhapSoNguyen("Trong luong: ");
            int cachXep = nhapSoNguyen("Chon cach xep (1: Tu dong tim chong con cho, 2: Chon day/ke cu the): ");
            if (cachXep == 1) {
                if (!xepTuDongVaoKho(dsChong[ik], p)) {
                    cout << "Tat ca cac chong trong kho da day!\n"; continue;
                }
            } else if (cachXep == 2) {
                int d = nhapSoNguyen("Chon day (1.." + to_string(dsKho[ik].soDay) + "): ") - 1;
                int k = nhapSoNguyen("Chon ke (1.." + to_string(dsKho[ik].soKe) + "): ") - 1;
                if (!viTriChongHopLe(dsChong[ik], d, k)) {
                    cout << "Vi tri day/ke khong hop le!\n"; continue;
                }
                if (!xepVaoChong(dsChong[ik], d, k, p)) {
                    cout << "Chong tai day " << (d + 1) << ", ke " << (k + 1) << " da day!\n"; continue;
                }
            } else {
                cout << "Lua chon khong hop le!\n"; continue;
            }
            if (!datPallet(dsSoDo[ik], p.day, p.ke, p.tang, p.maPallet)) {
                Pallet bo;
                layRaTuChong(dsChong[ik], p.day, p.ke, bo);
                cout << "Khong the cap nhat so do kho (ma pallet trung?).\n";
            } else cout << "Xep pallet thanh cong tai day " << (p.day + 1)
                        << ", ke " << (p.ke + 1) << ", tang " << (p.tang + 1) << ".\n";
        } else if (chon == 2) {
            string maKho = nhapChuoi("Ma kho: ");
            int ik = timKho(maKho);
            if (ik == -1) { cout << "Kho chua ton tai!\n"; continue; }
            if (tongSoPallet(dsChong[ik]) == 0) {
                cout << "Kho hien chua co pallet nao!\n"; continue;
            }
            int d = nhapSoNguyen("Chon day (1.." + to_string(dsKho[ik].soDay) + "): ") - 1;
            int k = nhapSoNguyen("Chon ke (1.." + to_string(dsKho[ik].soKe) + "): ") - 1;
            if (!viTriChongHopLe(dsChong[ik], d, k)) {
                cout << "Vi tri day/ke khong hop le!\n"; continue;
            }
            Pallet p;
            if (!layRaTuChong(dsChong[ik], d, k, p)) {
                cout << "Chong tai day " << (d + 1) << ", ke " << (k + 1) << " dang rong!\n"; continue;
            }
            giaiPhongO(dsSoDo[ik], p.day, p.ke, p.tang);
            cout << "Da lay pallet " << p.maPallet << " khoi day " << (p.day + 1)
                 << ", ke " << (p.ke + 1) << ", tang " << (p.tang + 1) << ".\n";
        } else if (chon == 3) {
            string maKho = nhapChuoi("Ma kho: ");
            int ik = timKho(maKho);
            if (ik == -1) { cout << "Kho chua ton tai!\n"; continue; }
            int kieuXem = nhapSoNguyen("Chon kieu xem (1: Tat ca cac chong trong kho, 2: Xem 1 chong theo day/ke): ");
            if (kieuXem == 1) inTatCaChong(dsChong[ik]);
            else if (kieuXem == 2) {
                int d = nhapSoNguyen("Chon day (1.." + to_string(dsKho[ik].soDay) + "): ") - 1;
                int k = nhapSoNguyen("Chon ke (1.." + to_string(dsKho[ik].soKe) + "): ") - 1;
                inChongTai(dsChong[ik], d, k);
            } else cout << "Lua chon khong hop le!\n";
        } else if (chon != 0) cout << "Lua chon khong hop le!\n";
        dongBoDatabase();
    } while (chon != 0);
}

// -------------------- CHUC NANG 4: VI TRI LUU TRU --------------------

void menuViTri() {
    int chon;
    do {
        cout << "\n===== QUAN LY VI TRI LUU TRU =====\n"
             << "1. Tao kho va so do vi tri\n2. Xem so do kho\n"
             << "3. Tim vi tri pallet\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) {
            if (soKhoThucTe >= MAX_KHO_QUAN_LY) {
                cout << "Da dat gioi han so kho!\n"; continue;
            }
            Kho k;
            k.maKho = nhapChuoi("Ma kho: ");
            if (timKho(k.maKho) != -1) { cout << "Ma kho da ton tai!\n"; continue; }
            k.tenKho = nhapChuoi("Ten kho: ");
            k.diaChi = nhapChuoi("Dia chi: ");
            k.soDay = nhapSoNguyen("So day (toi da 10): ");
            k.soKe = nhapSoNguyen("So ke moi day (toi da 10): ");
            k.soTang = nhapSoNguyen("So tang moi ke (toi da 5): ");
            if (k.soDay <= 0 || k.soKe <= 0 || k.soTang <= 0 ||
                k.soDay > MAX_DAY || k.soKe > MAX_KE || k.soTang > MAX_TANG) {
                cout << "Kich thuoc kho khong hop le!\n"; continue;
            }
            if (!themKhoVaoDoThi(doThi, k)) { cout << "Khong them duoc kho vao do thi!\n"; continue; }
            int i = soKhoThucTe++;
            dsKho[i] = k;
            khoiTaoSoDo(dsSoDo[i], k);
            khoiTaoHeThongChong(dsChong[i], k.soDay, k.soKe, k.soTang);
            cout << "Tao kho thanh cong.\n";
        } else if (chon == 2) {
            string ma = nhapChuoi("Ma kho: ");
            int i = timKho(ma);
            if (i == -1) cout << "Khong tim thay kho!\n";
            else inSoDo(dsSoDo[i]);
        } else if (chon == 3) {
            string ma = nhapChuoi("Ma pallet: ");
            int d, k, t, i = timKhoPallet(ma, d, k, t);
            if (i == -1) cout << "Khong tim thay pallet!\n";
            else cout << "Pallet o kho " << dsKho[i].maKho << ", day " << d+1
                      << ", ke " << k+1 << ", tang " << t+1 << ".\n";
        } else if (chon != 0) cout << "Lua chon khong hop le!\n";
        dongBoDatabase();
    } while (chon != 0);
}

// -------------------- CHUC NANG 5: CANH BAO --------------------

void menuCanhBao() {
    int chon;
    do {
        cout << "\n===== CANH BAO KHO HANG =====\n"
             << "1. Canh bao lo sap/da het han\n2. Canh bao ton kho thap\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) {
            ngay homNay = nhapNgay("Nhap ngay hien tai:");
            int soNgay = nhapSoNguyen("Canh bao truoc bao nhieu ngay? ");
            for (int i = 0; i < static_cast<int>(dsHangDoi.size()); ++i)
                quetCanhBaoHetHan(dsHangDoi[i].hangDoi, homNay, soNgay);
        } else if (chon == 2) quetCanhBaoTonThap(cay);
        else if (chon != 0) cout << "Lua chon khong hop le!\n";
        dongBoDatabase();
    } while (chon != 0);
}

// -------------------- CHUC NANG 6: SAP XEP VA TIM KIEM --------------------

void menuSapXepTimKiem() {
    int chon;
    do {
        cout << "\n===== SAP XEP VA TIM KIEM =====\n"
             << "1. Sap xep theo ma (tang dan)\n2. Sap xep theo ten (A-Z)\n"
             << "3. Sap xep theo ton kho (giam dan)\n4. Sap xep theo don gia (giam dan)\n"
             << "5. Tim nhi phan theo ma\n6. Tim tuyen tinh theo ten\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        vector<MatHang> a(cay.soPhanTu);
        int n = layTatCaMatHang(cay, a.data(), static_cast<int>(a.size()));
        if (chon >= 1 && chon <= 4) {
            if (chon == 1) sapXepTheoMa(a.data(), n);
            if (chon == 2) sapXepTheoTen(a.data(), n);
            if (chon == 3) sapXepTheoTon(a.data(), n);
            if (chon == 4) sapXepTheoDonGia(a.data(), n);
            inMangMatHang(a.data(), n);
        } else if (chon == 5) {
            sapXepTheoMa(a.data(), n);
            string ma = nhapChuoi("Ma hang can tim: ");
            int pos = timNhiPhanTheoMa(a.data(), n, ma);
            if (pos == -1) cout << "Khong tim thay!\n";
            else inMangMatHang(&a[pos], 1);
        } else if (chon == 6) {
            string ten = nhapChuoi("Ten hang can tim: ");
            int pos = timTheoTen(a.data(), n, ten);
            if (pos == -1) cout << "Khong tim thay!\n";
            else inMangMatHang(&a[pos], 1);
        } else if (chon != 0) cout << "Lua chon khong hop le!\n";
        dongBoDatabase();
    } while (chon != 0);
}

// -------------------- CHUC NANG 7: LICH SU --------------------

void menuLichSu() {
    int chon;
    do {
        cout << "\n===== LICH SU NHAP XUAT =====\n"
             << "1. Xem lich su phieu\n2. Hoan tac phieu gan nhat (cap nhat ton mat hang)\n"
             << "0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) inLichSu(lichSu);
        else if (chon == 2) {
            NodePhieu* p = hoanTacPhieuGanNhat(stackHoanTac);
            if (!p) { cout << "Khong con phieu nao co the hoan tac.\n"; continue; }
            MatHang* mh = nullptr;
            // Lich su phieu xuat luu ma lo, khong luu ma hang; tim ma hang qua hang doi lo.
            string maHang;
            if (p->data.loaiPhieu == "XUAT") {
                maHang = p->data.maLo; // maHang duoc luu tai truong maLo cho phieu XUAT
            } else {
                for (int i = 0; i < static_cast<int>(dsHangDoi.size()); ++i) {
                    for (NodeLo* q = dsHangDoi[i].hangDoi.front; q; q = q->next) 
                        if (q->data.maLo == p->data.maLo) maHang = q->data.maHang;
                }
            }
            if (!maHang.empty()) mh = timMatHang(cay, maHang);
            if (mh) {
                if (p->data.loaiPhieu == "NHAP") mh->soLuongTon -= p->data.soLuong;
                else if (p->data.loaiPhieu == "XUAT") mh->soLuongTon += p->data.soLuong;
            }
            cout << "Da danh dau phieu " << p->data.maPhieu
                 << " da hoan tac. Luu y: module FIFO hien tai khong co ham khoi phuc phan bo tung lo, "
                 << "nen thao tac nay chi cap nhat duoc ton tong neu xac dinh duoc ma hang.\n";
        } else if (chon != 0) cout << "Lua chon khong hop le!\n";
        dongBoDatabase();
    } while (chon != 0);
}

// -------------------- CHUC NANG 8: DIEU CHUYEN --------------------

void menuDieuChuyen() {
    int chon;
    do {
        cout << "\n===== DIEU CHUYEN GIUA CAC KHO =====\n"
             << "1. Them kho vao do thi (kho da tao trong muc vi tri)\n"
             << "2. Them/cap nhat tuyen van chuyen\n3. Xem do thi kho\n"
             << "4. Tim duong di ngan nhat\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) {
            string ma = nhapChuoi("Ma kho da tao: ");
            int i = timKho(ma);
            if (i == -1) cout << "Hay tao kho trong muc Vi tri luu tru truoc!\n";
            else if (chiSoKho(doThi, ma) != -1) cout << "Kho da co trong do thi.\n";
            else if (themKhoVaoDoThi(doThi, dsKho[i])) cout << "Da them kho vao do thi.\n";
            else cout << "Khong them duoc kho.\n";
        } else if (chon == 2) {
            string nguon = nhapChuoi("Ma kho nguon: ");
            string dich = nhapChuoi("Ma kho dich: ");
            double km;
            cout << "Khoang cach (km): ";
            while (!(cin >> km) || km <= 0) {
                cout << "Khoang cach phai > 0. Nhap lai: ";
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            if (themTuyen(doThi, nguon, dich, km)) cout << "Cap nhat tuyen thanh cong.\n";
            else cout << "Khong them duoc tuyen. Kiem tra hai kho va khoang cach.\n";
        } else if (chon == 3) inDoThi(doThi);
        else if (chon == 4) {
            string nguon = nhapChuoi("Kho nguon: ");
            string dich = nhapChuoi("Kho dich: ");
            string duong[MAX_KHO];
            int soDinh;
            double tong;
            if (timDuongNganNhat(doThi, nguon, dich, duong, soDinh, tong)) {
                cout << "Duong di ngan nhat: ";
                for (int i = 0; i < soDinh; ++i) {
                    cout << duong[i];
                    if (i + 1 < soDinh) cout << " -> ";
                }
                cout << "\nTong khoang cach: " << tong << " km\n";
            } else cout << "Khong ton tai duong di hoac ma kho khong hop le.\n";
        } else if (chon != 0) cout << "Lua chon khong hop le!\n";
        dongBoDatabase();
    } while (chon != 0);
}

void giaiPhongDuLieu() {
    giaiPhongCay(cay);
    for (int i = 0; i < static_cast<int>(dsHangDoi.size()); ++i)
        giaiPhongHangDoi(dsHangDoi[i].hangDoi);
    
    dsHangDoi.clear();
    soHangDoi = 0;

    for (int i = 0; i < soKhoThucTe; ++i)
        giaiPhongHeThongChong(dsChong[i]);

    giaiPhongDoThi(doThi);
    giaiPhongStackHoanTac(stackHoanTac);
    giaiPhongLichSu(lichSu);
}

int main() {
    khoiTaoCay(cay);
    khoiTaoDoThi(doThi);
    khoiTaoLichSu(lichSu);
    khoiTaoStackHoanTac(stackHoanTac);

    string loiDatabase;
    if (!moCoSoDuLieu(database, TEN_DATABASE, loiDatabase)) {
        cerr << "Khong the mo co so du lieu SQLite: " << loiDatabase << "\n";
        giaiPhongDuLieu();
        return 1;
    }
    if (!taoBang(database, loiDatabase)) {
        cerr << "Khong the tao bang SQLite: " << loiDatabase << "\n";
        sqlite3_close(database); database = nullptr;
        giaiPhongDuLieu();
        return 1;
    }
    if (!taiDuLieu(database, cay, dsHangDoi, 
                   dsKho, dsSoDo, dsChong, soKhoThucTe,
                   doThi, lichSu, stackHoanTac, loiDatabase)) {
        cerr << "Khong the nap du lieu tu SQLite: " << loiDatabase << "\n";
        sqlite3_close(database); database = nullptr;
        giaiPhongDuLieu();
        return 1;
    }
    else {
        soHangDoi = static_cast<int>(dsHangDoi.size());
    }
    cout << "Da ket noi SQLite: " << TEN_DATABASE << "\n";
    cout << "Da nap " << cay.soPhanTu << " mat hang, " << soHangDoi
         << " hang doi lo va " << soKhoThucTe << " kho.\n";

    int luaChon;
    do {
        cout << "\n================ HE THONG QUAN LY KHO HANG ================\n"
             << "1. Quan ly mat hang (cay AVL)\n"
             << "2. Nhap / xuat kho theo (FIFO / FEFO)\n"
             << "3. Xep chong pallet (Stack)\n"
             << "4. Quan ly vi tri luu tru\n"
             << "5. Canh bao het han va ton kho thap\n"
             << "6. Sap xep va tim kiem\n"
             << "7. Lich su va hoan tac phieu\n"
             << "8. Dieu chuyen giua cac kho (Dijkstra)\n"
             << "0. Thoat va giai phong bo nho\n"
             << "===========================================================\n";
        luaChon = nhapSoNguyen("Nhap lua chon: ");
        switch (luaChon) {
            case 1: menuMatHang(); dongBoDatabase(); break;
            case 2: menuNhapXuat(); dongBoDatabase(); break;
            case 3: menuXepChong(); dongBoDatabase(); break;
            case 4: menuViTri(); dongBoDatabase(); break;
            case 5: menuCanhBao(); dongBoDatabase(); break;
            case 6: menuSapXepTimKiem(); dongBoDatabase(); break;
            case 7: menuLichSu(); dongBoDatabase(); break;
            case 8: menuDieuChuyen(); dongBoDatabase(); break;
            case 0: cout << "Dang giai phong du lieu...\n"; break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (luaChon != 0);

    dongBoDatabase();
    giaiPhongDuLieu();
    if (database) { sqlite3_close(database); database = nullptr; }
    cout << "Da thoat chuong trinh.\n";
    return 0;
}
