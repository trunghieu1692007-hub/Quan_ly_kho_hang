// main.cpp - Giao dien dong lenh, ghep 8 chuc nang + do hieu nang
// Du lieu nam trong cac CTDL tu cai; SQLite chi dung de luu xuong file sau moi thao tac.
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include "10.TatCa.h"
#include "11.DanhSachHangDoi.h"
#include "12.HieuNang.h"
#include "Database.h"

using namespace std;

// ==================== DU LIEU TOAN CUC ====================
CayMatHang cay;                       // mat hang: cay AVL theo ma (muc 6.3)
DanhSachHangDoi dsHangDoi;            // hang doi lo FIFO cua tung mat hang (muc 3.5)

Kho dsKho[MAX_KHO];
SoDoKho dsSoDo[MAX_KHO];                         // so do o [day][ke][tang] (muc 3.2)
ChongPallet dsChong[MAX_KHO][MAX_DAY][MAX_KE];   // moi o [day][ke] la mot chong pallet (muc 3.4)
int soKhoThucTe = 0;

DoThiKho doThi;                       // do thi kho + tuyen (muc 7.2)
DanhSachLichSu lichSu;                // DSLK phieu (muc 3.3)
StackHoanTac stackHoanTac;            // stack hoan tac (muc 3.4)
HangDoiYeuCau hangDoiYeuCau;          // yeu cau xuat dang cho: hang doi mang vong (muc 3.5.2)
string fileYeuCau;                    // file luu hang doi yeu cau, rieng cho tung bo du lieu

sqlite3* database = nullptr;
string tenDatabase;

// ==================== HAM NHAP LIEU ====================

// Doc so nguyen; nhap sai thi bao va doc lai. Het du lieu vao (Ctrl+Z / Ctrl+D) -> tra 0 de thoat menu.
int nhapSoNguyen(const string& thongBao) {
    int x;
    while (true) {
        cout << thongBao;
        if (cin >> x) return x;
        if (cin.eof()) { cout << "\n"; return 0; }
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
        if (cin.eof()) { cout << "\n"; return 0; }
        cout << "Du lieu khong hop le. Vui long nhap lai!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string nhapChuoi(const string& thongBao) {
    string s;
    cout << thongBao;
    if (!getline(cin >> ws, s)) return "";
    return s;
}

// So ngay cua thang (co tinh nam nhuan).
int soNgayTrongThang(int thang, int nam) {
    if (thang == 2) return ((nam % 4 == 0 && nam % 100 != 0) || nam % 400 == 0) ? 29 : 28;
    if (thang == 4 || thang == 6 || thang == 9 || thang == 11) return 30;
    return 31;
}

// Nhap ngay hop le; choPhepKhongCo = true thi nam = 0 nghia la "khong co" (vd: khong co HSD).
ngay nhapNgay(const string& thongBao, bool choPhepKhongCo = false) {
    ngay d;
    while (true) {
        cout << thongBao << "\n";
        d.date = nhapSoNguyen("  Ngay: ");
        d.month = nhapSoNguyen("  Thang: ");
        d.year = nhapSoNguyen(choPhepKhongCo ? "  Nam (0 neu khong co): " : "  Nam: ");
        if (cin.eof()) { d.date = d.month = d.year = 0; return d; }
        if (choPhepKhongCo && d.year == 0) { d.date = d.month = 0; return d; }
        if (d.year >= 1900 && d.year <= 2100 && d.month >= 1 && d.month <= 12 &&
            d.date >= 1 && d.date <= soNgayTrongThang(d.month, d.year)) return d;
        cout << "Ngay khong hop le, nhap lai!\n";
    }
}

// Nhap ma phieu chua ton tai. Tra ve "" neu bo trong (huy).
string nhapMaPhieuMoi(const string& thongBao) {
    while (true) {
        string ma = nhapChuoi(thongBao);
        if (ma.empty() || cin.eof()) return "";
        if (ma.find('#') != string::npos) { cout << "Ma phieu khong duoc chua ky tu '#'.\n"; continue; }
        if (timPhieu(lichSu, ma) != nullptr) { cout << "Ma phieu da ton tai, nhap ma khac!\n"; continue; }
        return ma;
    }
}

// ==================== HAM TIM KIEM PHU ====================

int timKho(const string& maKho) {
    for (int i = 0; i < soKhoThucTe; ++i)
        if (dsKho[i].maKho == maKho) return i;
    return -1;
}

// Tim kho chua pallet; tra vi tri qua tham so. -1 neu khong co.
int timKhoPallet(const string& maPallet, int& day, int& ke, int& tang) {
    for (int i = 0; i < soKhoThucTe; ++i)
        if (timViTriPallet(dsSoDo[i], maPallet, day, ke, tang)) return i;
    return -1;
}

// Tim o [day][ke] dau tien cua kho con cho xep them pallet nang trongLuongThem kg
// (chong chua day va khong vuot tai trong). false neu khong co.
bool timCotConCho(int ik, int& day, int& ke, int trongLuongThem = 0) {
    for (int d = 0; d < dsSoDo[ik].soDay; d++)
        for (int k = 0; k < dsSoDo[ik].soKe; k++)
            if (!chongDay(dsChong[ik][d][k]) &&
                tongTrongLuong(dsChong[ik][d][k]) + trongLuongThem <= TAI_TRONG_TOI_DA_CHONG) {
                day = d; ke = k; return true;
            }
    return false;
}

void ghiPhieu(const PhieuNhapXuat& p) {
    NodePhieu* node = themPhieu(lichSu, p);
    dayPhieuHoanTac(stackHoanTac, node);
}

PhieuNhapXuat taoPhieuRong() {
    PhieuNhapXuat p;
    p.soLuong = 0;
    p.daHoanTac = false;
    p.ngayLap.date = p.ngayLap.month = p.ngayLap.year = 0;
    p.ngayNhapLo = p.ngayLap;
    p.hanLo = p.ngayLap;
    return p;
}

void dongBoDatabase() {
    if (!database) return;
    string loi;
    if (!luuDuLieu(database, cay, dsHangDoi, dsKho, dsChong, soKhoThucTe, doThi, lichSu, loi))
        cerr << "\n[Loi] Khong the luu du lieu vao SQLite: " << loi << "\n";
    if (!fileYeuCau.empty() && !luuHangDoiYeuCau(hangDoiYeuCau, fileYeuCau))
        cerr << "\n[Loi] Khong the luu " << fileYeuCau << "\n";
}

// ==================== 1. QUAN LY MAT HANG ====================

void themMatHangMenu() {
    MatHang mh;
    mh.maHang = nhapChuoi("Ma hang: ");
    if (mh.maHang.empty()) return;
    if (timMatHang(cay, mh.maHang)) { cout << "Ma hang da ton tai!\n"; return; }
    mh.tenHang = nhapChuoi("Ten hang: ");
    mh.donViTinh = nhapChuoi("Don vi tinh: ");
    mh.donGia = nhapSoNguyenLon("Don gia: ");
    mh.mucTonToiThieu = nhapSoNguyen("Muc ton toi thieu: ");
    mh.soLuongTon = 0;
    mh.coHanSuDung = (nhapSoNguyen("Co han su dung? (1: Co, 0: Khong): ") == 1);
    if (mh.donGia < 0 || mh.mucTonToiThieu < 0) { cout << "Don gia va muc ton khong duoc am!\n"; return; }
    if (themMatHang(cay, mh)) cout << "Them mat hang thanh cong!\n";
    else cout << "Khong the them mat hang.\n";
}

void suaMatHangMenu() {
    string ma = nhapChuoi("Nhap ma hang can sua: ");
    MatHang* p = timMatHang(cay, ma);
    if (!p) { cout << "Khong tim thay mat hang!\n"; return; }
    MatHang mh = *p;
    cout << "Nhap thong tin moi (ma hang va so luong ton duoc giu nguyen).\n";
    mh.tenHang = nhapChuoi("Ten hang: ");
    mh.donViTinh = nhapChuoi("Don vi tinh: ");
    mh.donGia = nhapSoNguyenLon("Don gia: ");
    mh.mucTonToiThieu = nhapSoNguyen("Muc ton toi thieu: ");
    mh.coHanSuDung = (nhapSoNguyen("Co HSD? (1: Co, 0: Khong): ") == 1);
    if (mh.donGia < 0 || mh.mucTonToiThieu < 0) { cout << "Du lieu khong hop le!\n"; return; }
    suaMatHang(cay, mh);
    cout << "Cap nhat thanh cong!\n";
}

void xoaMatHangMenu() {
    string ma = nhapChuoi("Ma hang can xoa: ");
    MatHang* mh = timMatHang(cay, ma);
    if (!mh) { cout << "Khong tim thay mat hang!\n"; return; }
    if (mh->soLuongTon != 0) { cout << "Khong the xoa mat hang dang con ton kho!\n"; return; }
    if (xoaMatHang(cay, ma)) cout << "Da xoa mat hang.\n";
}

void menuMatHang() {
    int chon;
    do {
        cout << "\n===== QUAN LY MAT HANG (CAY AVL) =====\n"
             << "1. Them mat hang\n2. Sua mat hang\n3. Xoa mat hang\n"
             << "4. Tim mat hang theo ma\n5. Hien thi danh sach\n6. Ve cay AVL\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        switch (chon) {
            case 1: themMatHangMenu(); break;
            case 2: suaMatHangMenu(); break;
            case 3: xoaMatHangMenu(); break;
            case 4: {
                MatHang* mh = timMatHang(cay, nhapChuoi("Ma hang: "));
                if (mh) inMangMatHang(mh, 1);
                else cout << "Khong tim thay!\n";
                break;
            }
            case 5: inMatHang(cay); cout << "Chieu cao cay AVL: " << chieuCaoCay(cay) << "\n"; break;
            case 6: inHinhCay(cay); break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
        if (chon >= 1 && chon <= 3) dongBoDatabase();
    } while (chon != 0);
}

// ==================== 2. NHAP / XUAT FIFO ====================

void nhapLoHangMenu() {
    string maHang = nhapChuoi("Ma hang can nhap: ");
    MatHang* mh = timMatHang(cay, maHang);
    if (!mh) { cout << "Mat hang chua ton tai. Hay them mat hang truoc.\n"; return; }
    LoHang lo;
    lo.maHang = maHang;
    lo.maLo = nhapChuoi("Ma lo: ");
    if (lo.maLo.empty()) return;
    if (timHangDoiChuaLo(dsHangDoi, lo.maLo) != -1) { cout << "Ma lo da ton tai!\n"; return; }
    lo.soLuong = nhapSoNguyen("So luong nhap: ");
    if (lo.soLuong <= 0) { cout << "So luong phai lon hon 0!\n"; return; }
    lo.ngayNhap = nhapNgay("Ngay nhap:");
    if (mh->coHanSuDung) lo.hanSuDung = nhapNgay("Han su dung:");
    else lo.hanSuDung.date = lo.hanSuDung.month = lo.hanSuDung.year = 0;
    string maPhieu = nhapMaPhieuMoi("Ma phieu nhap (bo trong de huy): ");
    if (maPhieu.empty()) { cout << "Da huy.\n"; return; }

    int idx = timHoacTaoHangDoi(dsHangDoi, maHang);
    int soLoCu = dsHangDoi.a[idx].hangDoi.soLo;
    nhapLoVaoHangDoi(dsHangDoi.a[idx].hangDoi, lo);
    if (dsHangDoi.a[idx].hangDoi.soLo == soLoCu) { cout << "Nhap lo that bai.\n"; return; }
    mh->soLuongTon += lo.soLuong;

    PhieuNhapXuat p = taoPhieuRong();
    p.maPhieu = maPhieu; p.loaiPhieu = "NHAP"; p.maHang = maHang; p.maLo = lo.maLo;
    p.soLuong = lo.soLuong; p.ngayLap = lo.ngayNhap;
    p.ngayNhapLo = lo.ngayNhap; p.hanLo = lo.hanSuDung;
    ghiPhieu(p);
    cout << "Nhap kho thanh cong. Ton hien tai: " << mh->soLuongTon << "\n";
}

// Xuat theo FIFO. Moi lo bi lay se co MOT phieu rieng (ma PX01, hoac PX01#1, PX01#2...)
// de khi hoan tac tra dung so luong ve dung lo.
// Ma phieu (va cac ma con maPhieu#1..#soLoDung neu xuat nhieu lo) chua ton tai
bool maPhieuConTrong(const string& maPhieu, int soLoDung) {
    if (maPhieu.empty() || maPhieu.find('#') != string::npos) return false;
    if (timPhieu(lichSu, maPhieu)) return false;
    for (int i = 1; i <= soLoDung && soLoDung > 1; i++)
        if (timPhieu(lichSu, maPhieu + "#" + to_string(i))) return false;
    return true;
}

// Lay sl tu cac lo dau hang doi; moi lo bi lay ghi mot phieu (loai XUAT hoac KIEM_KE_THIEU)
// de hoan tac tra dung lo. Ra: so luong da lay.
int xuatFIFOVaGhiPhieu(MatHang& mh, HangDoiLo& q, int sl, const string& maPhieu,
                       const string& loai, const string& maKho, const ngay& ngayLap) {
    int soLoDung = 0, conLai = sl;                       // dem so lo se bi lay
    for (NodeLo* n = q.front; n && conLai > 0; n = n->next) { conLai -= n->data.soLuong; soLoDung++; }
    int daXuat = 0;
    for (int i = 1; daXuat < sl && !hangDoiRong(q); i++) {
        LoHang loDau = *xemLoXuatTruoc(q);                    // chep thong tin lo truoc khi lay
        int lay = (loDau.soLuong < sl - daXuat) ? loDau.soLuong : sl - daXuat;
        xuatKhoFIFO(q, lay);
        daXuat += lay;
        PhieuNhapXuat p = taoPhieuRong();
        p.maPhieu = (soLoDung > 1) ? maPhieu + "#" + to_string(i) : maPhieu;
        p.loaiPhieu = loai; p.maHang = mh.maHang; p.maLo = loDau.maLo; p.maKho = maKho;
        p.soLuong = lay; p.ngayLap = ngayLap;
        p.ngayNhapLo = loDau.ngayNhap; p.hanLo = loDau.hanSuDung;
        ghiPhieu(p);
        cout << "  Lay " << lay << " tu lo " << loDau.maLo << "\n";
    }
    mh.soLuongTon -= daXuat;
    return daXuat;
}

void xuatLoHangMenu() {
    string maHang = nhapChuoi("Ma hang can xuat: ");
    MatHang* mh = timMatHang(cay, maHang);
    if (!mh) { cout << "Khong tim thay mat hang!\n"; return; }
    int idx = timHangDoiTheoMa(dsHangDoi, maHang);
    if (idx == -1 || hangDoiRong(dsHangDoi.a[idx].hangDoi)) { cout << "Mat hang chua co lo nao trong kho.\n"; return; }
    HangDoiLo& q = dsHangDoi.a[idx].hangDoi;
    int tonLo = tongTonHangDoi(q);
    int sl = nhapSoNguyen("So luong can xuat: ");
    if (sl <= 0 || sl > mh->soLuongTon || sl > tonLo) {
        cout << "So luong xuat khong hop le hoac vuot ton kho (ton: " << mh->soLuongTon << ")!\n";
        return;
    }
    // Xuat thu: xem truoc lo nao bi lay, roi moi xac nhan
    int soLoDung = 0;
    xuatThuFIFO(q, sl, soLoDung);
    if (nhapSoNguyen("Xac nhan xuat? (1: Co, 0: Huy): ") != 1) { cout << "Da huy.\n"; return; }
    string maPhieu;
    while (true) {
        maPhieu = nhapMaPhieuMoi("Ma phieu xuat (bo trong de huy): ");
        if (maPhieu.empty()) { cout << "Da huy.\n"; return; }
        bool trung = false;
        for (int i = 1; i <= soLoDung && soLoDung > 1; i++)
            if (timPhieu(lichSu, maPhieu + "#" + to_string(i))) trung = true;
        if (!trung) break;
        cout << "Ma phieu da duoc dung, nhap ma khac!\n";
    }
    string maKho = nhapChuoi("Ma kho xuat: ");
    ngay ngayLap = nhapNgay("Ngay lap phieu:");
    int daXuat = xuatFIFOVaGhiPhieu(*mh, q, sl, maPhieu, "XUAT", maKho, ngayLap);
    cout << "Da xuat " << daXuat << ". Ton con lai: " << mh->soLuongTon << "\n";
}

void menuNhapXuat() {
    int chon;
    do {
        cout << "\n===== NHAP XUAT KHO (HANG DOI FIFO) =====\n"
             << "1. Nhap lo hang\n2. Xuat hang theo FIFO\n"
             << "3. Xem hang doi lo cua mot mat hang\n4. Xuat thu (xem truoc, khong tru kho)\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        switch (chon) {
            case 1: nhapLoHangMenu(); break;
            case 2: xuatLoHangMenu(); break;
            case 3: {
                int i = timHangDoiTheoMa(dsHangDoi, nhapChuoi("Ma hang: "));
                if (i == -1) cout << "Chua co lo hang nao.\n";
                else inHangDoi(dsHangDoi.a[i].hangDoi);
                break;
            }
            case 4: {
                int i = timHangDoiTheoMa(dsHangDoi, nhapChuoi("Ma hang: "));
                if (i == -1) { cout << "Chua co lo hang nao.\n"; break; }
                int soLo, sl = nhapSoNguyen("So luong muon xuat: ");
                int duoc = xuatThuFIFO(dsHangDoi.a[i].hangDoi, sl, soLo);
                cout << "=> Xuat duoc " << duoc << ", dung " << soLo << " lo.\n";
                break;
            }
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
        if (chon == 1 || chon == 2) dongBoDatabase();
    } while (chon != 0);
}

// ==================== 3. XEP CHONG PALLET ====================

void xepPalletMenu() {
    int ik = timKho(nhapChuoi("Ma kho: "));
    if (ik == -1) { cout << "Kho chua ton tai!\n"; return; }
    Pallet p;
    p.maPallet = nhapChuoi("Ma pallet: ");
    if (p.maPallet.empty()) return;
    int d0, k0, t0;
    if (timKhoPallet(p.maPallet, d0, k0, t0) != -1) { cout << "Ma pallet da ton tai!\n"; return; }
    p.maLo = nhapChuoi("Ma lo: ");
    p.maKho = dsKho[ik].maKho;
    p.soLuong = nhapSoNguyen("So luong tren pallet: ");
    p.trongLuong = nhapSoNguyen("Trong luong: ");
    if (p.soLuong <= 0 || p.trongLuong <= 0) { cout << "So luong va trong luong phai > 0!\n"; return; }
    if (p.trongLuong > TAI_TRONG_TOI_DA_CHONG) { cout << "Pallet nang hon tai trong mot chong!\n"; return; }
    int d, k;
    if (!timCotConCho(ik, d, k, p.trongLuong)) { cout << "Kho da het cho (hoac cac chong da qua tai)!\n"; return; }
    p.day = d; p.ke = k;
    xepLenChong(dsChong[ik][d][k], p);                    // stack tu gan tang
    int t = dsChong[ik][d][k].top->data.tang;
    datPallet(dsSoDo[ik], d, k, t, p.maPallet);
    cout << "Xep pallet thanh cong tai day " << d + 1 << ", ke " << k + 1 << ", tang " << t + 1 << ".\n";
}

void layPalletMenu() {
    int ik = timKho(nhapChuoi("Ma kho: "));
    if (ik == -1) { cout << "Kho chua ton tai!\n"; return; }
    int d = nhapSoNguyen("Day (tu 1): ") - 1;
    int k = nhapSoNguyen("Ke (tu 1): ") - 1;
    if (d < 0 || d >= dsSoDo[ik].soDay || k < 0 || k >= dsSoDo[ik].soKe) { cout << "Vi tri khong hop le!\n"; return; }
    Pallet p;
    if (!layRaKhoiChong(dsChong[ik][d][k], p)) { cout << "Chong pallet o vi tri nay rong!\n"; return; }
    giaiPhongO(dsSoDo[ik], d, k, p.tang);
    cout << "Da lay pallet " << p.maPallet << " (tang " << p.tang + 1 << ") khoi chong.\n";
}

void xemChongMenu() {
    int ik = timKho(nhapChuoi("Ma kho: "));
    if (ik == -1) { cout << "Kho chua ton tai!\n"; return; }
    bool co = false;
    for (int d = 0; d < dsSoDo[ik].soDay; d++)
        for (int k = 0; k < dsSoDo[ik].soKe; k++)
            if (!chongRong(dsChong[ik][d][k])) {
                co = true;
                cout << "\n-- Day " << d + 1 << ", ke " << k + 1 << " --\n";
                veChong(dsChong[ik][d][k]);
            }
    if (!co) cout << "Kho chua co pallet nao.\n";
}

void menuXepChong() {
    int chon;
    do {
        cout << "\n===== XEP CHONG PALLET (STACK) =====\n"
             << "1. Xep pallet vao kho (tu tim o con cho)\n2. Lay pallet tren cung cua mot o\n"
             << "3. Xem cac chong pallet cua kho\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        switch (chon) {
            case 1: xepPalletMenu(); break;
            case 2: layPalletMenu(); break;
            case 3: xemChongMenu(); break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
        if (chon == 1 || chon == 2) dongBoDatabase();
    } while (chon != 0);
}

// ==================== 4. VI TRI LUU TRU ====================

void taoKhoMenu() {
    if (soKhoThucTe >= MAX_KHO) { cout << "Da dat gioi han so kho!\n"; return; }
    Kho k;
    k.maKho = nhapChuoi("Ma kho: ");
    if (k.maKho.empty()) return;
    if (timKho(k.maKho) != -1) { cout << "Ma kho da ton tai!\n"; return; }
    k.tenKho = nhapChuoi("Ten kho: ");
    k.diaChi = nhapChuoi("Dia chi: ");
    k.soDay = nhapSoNguyen("So day (toi da 10): ");
    k.soKe = nhapSoNguyen("So ke moi day (toi da 10): ");
    k.soTang = nhapSoNguyen("So tang moi ke (toi da 5): ");
    if (k.soDay <= 0 || k.soKe <= 0 || k.soTang <= 0 ||
        k.soDay > MAX_DAY || k.soKe > MAX_KE || k.soTang > MAX_TANG) {
        cout << "Kich thuoc kho khong hop le!\n"; return;
    }
    if (!themKhoVaoDoThi(doThi, k)) { cout << "Khong them duoc kho vao do thi!\n"; return; }
    int i = soKhoThucTe++;
    dsKho[i] = k;
    khoiTaoSoDo(dsSoDo[i], k);
    for (int d = 0; d < MAX_DAY; d++)
        for (int e = 0; e < MAX_KE; e++) khoiTaoChong(dsChong[i][d][e], k.soTang);
    cout << "Tao kho thanh cong (da them vao do thi dieu chuyen).\n";
}

void menuViTri() {
    int chon;
    do {
        cout << "\n===== QUAN LY VI TRI LUU TRU (MANG 3 CHIEU) =====\n"
             << "1. Tao kho va so do vi tri\n2. Xem so do kho (dang luoi)\n3. Tim vi tri pallet\n"
             << "4. Danh sach kho\n5. Xem so do chi tiet tung o\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) taoKhoMenu();
        else if (chon == 2) {
            int i = timKho(nhapChuoi("Ma kho: "));
            if (i == -1) cout << "Khong tim thay kho!\n";
            else inSoDoLuoi(dsSoDo[i]);
        } else if (chon == 3) {
            int d, k, t, i = timKhoPallet(nhapChuoi("Ma pallet: "), d, k, t);
            if (i == -1) cout << "Khong tim thay pallet!\n";
            else cout << "Pallet o kho " << dsKho[i].maKho << ", day " << d + 1
                      << ", ke " << k + 1 << ", tang " << t + 1 << ".\n";
        } else if (chon == 4) {
            for (int i = 0; i < soKhoThucTe; i++)
                cout << " " << left << setw(6) << dsKho[i].maKho << setw(20) << dsKho[i].tenKho
                     << dsKho[i].soDay << "x" << dsKho[i].soKe << "x" << dsKho[i].soTang
                     << "  (da dung " << demODaDung(dsSoDo[i]) << " o)\n";
            if (soKhoThucTe == 0) cout << "Chua co kho nao.\n";
        } else if (chon == 5) {
            int i = timKho(nhapChuoi("Ma kho: "));
            if (i == -1) cout << "Khong tim thay kho!\n";
            else inSoDo(dsSoDo[i]);
        } else if (chon != 0) cout << "Lua chon khong hop le!\n";
        if (chon == 1) dongBoDatabase();
    } while (chon != 0);
}

// ==================== 5. CANH BAO ====================

void menuCanhBao() {
    int chon;
    do {
        cout << "\n===== CANH BAO KHO HANG =====\n"
             << "1. Canh bao lo sap/da het han\n2. Canh bao ton kho thap\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) {
            ngay homNay = nhapNgay("Nhap ngay hien tai:");
            int soNgay = nhapSoNguyen("Canh bao truoc bao nhieu ngay? ");
            inTieuDeCanhBaoHetHan();
            int tong = 0;
            for (int i = 0; i < dsHangDoi.soLuong; ++i)
                tong += quetCanhBaoHetHan(dsHangDoi.a[i].hangDoi, homNay, soNgay);
            if (tong == 0) cout << ">> Khong co lo nao sap het han hoac da het han.\n";
            else cout << ">> Tong: " << tong << " lo can chu y.\n";
        } else if (chon == 2) quetCanhBaoTonThap(cay);
        else if (chon != 0) cout << "Lua chon khong hop le!\n";
    } while (chon != 0);
}

// ==================== 6. SAP XEP VA TIM KIEM ====================

void menuSapXepTimKiem() {
    int chon;
    do {
        cout << "\n===== SAP XEP VA TIM KIEM =====\n"
             << "1. Sap xep theo ma (tang dan)\n2. Sap xep theo ten (A-Z)\n"
             << "3. Sap xep theo ton kho (giam dan)\n4. Sap xep theo don gia (giam dan)\n"
             << "5. Tim nhi phan theo ma\n6. Tim tuan tu theo ten\n"
             << "7. Top 10 mat hang gia tri ton cao nhat\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon < 1 || chon > 7) {
            if (chon != 0) cout << "Lua chon khong hop le!\n";
            continue;
        }
        MatHang* a = new MatHang[cay.soPhanTu > 0 ? cay.soPhanTu : 1];   // mang dong, khong dung vector
        int n = layTatCaMatHang(cay, a, cay.soPhanTu);
        if (chon <= 4) {
            if (chon == 1) sapXepTheoMa(a, n);
            if (chon == 2) sapXepTheoTen(a, n);
            if (chon == 3) sapXepTheoTon(a, n);
            if (chon == 4) sapXepTheoDonGia(a, n);
            inMangMatHang(a, n);
        } else if (chon == 5) {
            sapXepTheoMa(a, n);
            int pos = timNhiPhanTheoMa(a, n, nhapChuoi("Ma hang can tim: "));
            if (pos == -1) cout << "Khong tim thay!\n";
            else inMangMatHang(&a[pos], 1);
        } else if (chon == 7) {
            inTopGiaTriTon(a, n, 10);
        } else {
            int pos = timTheoTen(a, n, nhapChuoi("Ten hang can tim: "));
            if (pos == -1) cout << "Khong tim thay!\n";
            else inMangMatHang(&a[pos], 1);
        }
        delete[] a;
    } while (chon != 0);
}

// ==================== 8. DIEU CHUYEN (dung chung cho hoan tac) ====================

// Chuyen pallet dang nam TREN CUNG mot chong tu kho ikNguon sang kho ikDich.
// Ra: false (kem ly do) neu pallet khong o dinh chong hoac kho dich het cho.
bool chuyenPallet(const string& maPallet, int ikNguon, int ikDich, string& lyDo) {
    int d, k, t;
    if (!timViTriPallet(dsSoDo[ikNguon], maPallet, d, k, t)) { lyDo = "Pallet khong nam o kho nguon."; return false; }
    Pallet* dinh = xemDinhChong(dsChong[ikNguon][d][k]);
    if (dinh == nullptr || dinh->maPallet != maPallet) {
        lyDo = "Pallet dang bi pallet khac de len (LIFO): phai lay pallet " +
               (dinh ? dinh->maPallet : string("?")) + " ra truoc.";
        return false;
    }
    int dm, km;
    if (!timCotConCho(ikDich, dm, km, dinh->trongLuong)) { lyDo = "Kho dich het cho."; return false; }
    Pallet p;
    layRaKhoiChong(dsChong[ikNguon][d][k], p);
    giaiPhongO(dsSoDo[ikNguon], d, k, p.tang);
    p.maKho = dsKho[ikDich].maKho;
    p.day = dm; p.ke = km;
    xepLenChong(dsChong[ikDich][dm][km], p);
    datPallet(dsSoDo[ikDich], dm, km, dsChong[ikDich][dm][km].top->data.tang, p.maPallet);
    return true;
}

void dieuChuyenPalletMenu() {
    string maPallet = nhapChuoi("Ma pallet can dieu chuyen: ");
    int d, k, t;
    int ikNguon = timKhoPallet(maPallet, d, k, t);
    if (ikNguon == -1) { cout << "Khong tim thay pallet!\n"; return; }
    cout << "Pallet dang o kho " << dsKho[ikNguon].maKho << ".\n";
    // Goi y: kho gan nhat (Dijkstra) con cho trong
    bool conCho[MAX_KHO];
    int trongLuong = 0;                                   // trong luong pallet can chuyen
    for (NodePallet* q = dsChong[ikNguon][d][k].top; q != nullptr; q = q->next)
        if (q->data.maPallet == maPallet) trongLuong = q->data.trongLuong;
    for (int i = 0; i < soKhoThucTe; i++) { int dd, kk; conCho[i] = timCotConCho(i, dd, kk, trongLuong); }
    double kmGoiY;
    int goiY = timKhoGanNhat(doThi, dsKho[ikNguon].maKho, conCho, kmGoiY);
    if (goiY != -1) cout << "Goi y: kho gan nhat con cho la " << dsKho[goiY].maKho
                         << " (" << kmGoiY << " km). Nhap 0 de chon kho nay.\n";
    string maDich = nhapChuoi("Ma kho dich: ");
    if (maDich == "0" && goiY != -1) maDich = dsKho[goiY].maKho;
    int ikDich = timKho(maDich);
    if (ikDich == -1) { cout << "Kho dich khong ton tai!\n"; return; }
    if (ikDich == ikNguon) { cout << "Kho dich trung kho nguon!\n"; return; }

    string duong[MAX_KHO];
    int soDinh;
    double tongKm;
    if (!timDuongNganNhat(doThi, dsKho[ikNguon].maKho, dsKho[ikDich].maKho, duong, soDinh, tongKm)) {
        cout << "Khong co tuyen van chuyen giua hai kho!\n"; return;
    }
    Pallet* dinh = xemDinhChong(dsChong[ikNguon][d][k]);
    int dm, km;
    if (dinh->maPallet != maPallet) {
        cout << "Pallet dang bi pallet " << dinh->maPallet << " de len (LIFO), phai lay pallet do ra truoc!\n"; return;
    }
    if (!timCotConCho(ikDich, dm, km, dinh->trongLuong)) { cout << "Kho dich het cho!\n"; return; }
    string maPhieu = nhapMaPhieuMoi("Ma phieu dieu chuyen (bo trong de huy): ");
    if (maPhieu.empty()) { cout << "Da huy.\n"; return; }
    ngay ngayLap = nhapNgay("Ngay dieu chuyen:");

    Pallet banSao = *dinh;
    string lyDo;
    if (!chuyenPallet(maPallet, ikNguon, ikDich, lyDo)) { cout << lyDo << "\n"; return; }
    PhieuNhapXuat p = taoPhieuRong();
    p.maPhieu = maPhieu; p.loaiPhieu = "DIEU_CHUYEN"; p.maPallet = maPallet; p.maLo = banSao.maLo;
    p.maKho = dsKho[ikNguon].maKho; p.maKhoDich = dsKho[ikDich].maKho;
    p.soLuong = banSao.soLuong; p.ngayLap = ngayLap;
    ghiPhieu(p);

    cout << "Duong di ngan nhat: ";
    for (int i = 0; i < soDinh; ++i) cout << duong[i] << (i + 1 < soDinh ? " -> " : "\n");
    cout << "Tong quang duong: " << tongKm << " km\n";
    int d2, k2, t2;
    timViTriPallet(dsSoDo[ikDich], maPallet, d2, k2, t2);
    cout << "Da chuyen pallet " << maPallet << " sang kho " << dsKho[ikDich].maKho
         << " (day " << d2 + 1 << ", ke " << k2 + 1 << ", tang " << t2 + 1 << ").\n";
}

void menuDieuChuyen() {
    int chon;
    do {
        cout << "\n===== DIEU CHUYEN GIUA CAC KHO (DO THI + DIJKSTRA) =====\n"
             << "1. Them/cap nhat tuyen van chuyen\n2. Xem do thi kho\n"
             << "3. Tim duong di ngan nhat\n4. Dieu chuyen pallet sang kho khac\n"
             << "5. Bang khoang cach tu mot kho\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) {
            string nguon = nhapChuoi("Ma kho nguon: ");
            string dich = nhapChuoi("Ma kho dich: ");
            double km;
            cout << "Khoang cach (km): ";
            while (!(cin >> km) || km <= 0) {
                if (cin.eof()) return;
                cout << "Khoang cach phai > 0. Nhap lai: ";
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            if (themTuyen(doThi, nguon, dich, km)) cout << "Cap nhat tuyen thanh cong.\n";
            else cout << "Khong them duoc tuyen. Kiem tra hai ma kho.\n";
        } else if (chon == 2) inDoThi(doThi);
        else if (chon == 3) {
            string nguon = nhapChuoi("Kho nguon: ");
            string dich = nhapChuoi("Kho dich: ");
            string duong[MAX_KHO];
            int soDinh;
            double tong;
            if (timDuongNganNhat(doThi, nguon, dich, duong, soDinh, tong)) {
                cout << "Duong di ngan nhat: ";
                for (int i = 0; i < soDinh; ++i) cout << duong[i] << (i + 1 < soDinh ? " -> " : "\n");
                cout << "Tong khoang cach: " << tong << " km\n";
            } else cout << "Khong ton tai duong di hoac ma kho khong hop le.\n";
        } else if (chon == 4) dieuChuyenPalletMenu();
        else if (chon == 5) inBangKhoangCach(doThi, nhapChuoi("Ma kho nguon: "));
        else if (chon != 0) cout << "Lua chon khong hop le!\n";
        if (chon == 1 || chon == 4) dongBoDatabase();
    } while (chon != 0);
}

// ==================== 7. LICH SU VA HOAN TAC ====================

// Kiem tra phieu co hoan tac duoc khong, chua thay doi gi. Ra: "" neu duoc, nguoc lai la ly do.
string lyDoKhongHoanTac(const PhieuNhapXuat& p) {
    // Kiem ke thua = them lo (giong NHAP), kiem ke thieu = lay lo (giong XUAT)
    if (p.loaiPhieu == "NHAP" || p.loaiPhieu == "KIEM_KE_THUA") {
        MatHang* mh = timMatHang(cay, p.maHang);
        int i = timHangDoiTheoMa(dsHangDoi, p.maHang);
        LoHang* lo = (i == -1) ? nullptr : timLoTheoMa(dsHangDoi.a[i].hangDoi, p.maLo);
        if (!mh) return "Mat hang " + p.maHang + " khong con ton tai.";
        if (!lo || lo->soLuong != p.soLuong)
            return "Lo " + p.maLo + " da duoc xuat (mot phan hoac het), khong the huy nhap.";
        if (mh->soLuongTon < p.soLuong) return "Ton kho khong du de tru.";
        return "";
    }
    if (p.loaiPhieu == "XUAT" || p.loaiPhieu == "KIEM_KE_THIEU") {
        if (!timMatHang(cay, p.maHang)) return "Mat hang " + p.maHang + " khong con ton tai.";
        return "";
    }
    if (p.loaiPhieu == "DIEU_CHUYEN") {
        int ikNguon = timKho(p.maKho), ikDich = timKho(p.maKhoDich);
        if (ikNguon == -1 || ikDich == -1) return "Kho khong con ton tai.";
        int d, k, t;
        if (!timViTriPallet(dsSoDo[ikDich], p.maPallet, d, k, t)) return "Pallet khong con o kho dich.";
        Pallet* dinh = xemDinhChong(dsChong[ikDich][d][k]);
        if (!dinh || dinh->maPallet != p.maPallet) return "Pallet dang bi pallet khac de len.";
        int dm, km;
        if (!timCotConCho(ikNguon, dm, km, dinh->trongLuong)) return "Kho nguon het cho.";
        return "";
    }
    return "Loai phieu khong ho tro hoan tac.";
}

// Thuc hien hoan tac mot phieu (da kiem tra hop le).
void thucHienHoanTac(const PhieuNhapXuat& p) {
    if (p.loaiPhieu == "NHAP" || p.loaiPhieu == "KIEM_KE_THUA") {
        LoHang bo;
        goLoTheoMa(dsHangDoi.a[timHangDoiTheoMa(dsHangDoi, p.maHang)].hangDoi, p.maLo, bo);
        timMatHang(cay, p.maHang)->soLuongTon -= p.soLuong;
    } else if (p.loaiPhieu == "XUAT" || p.loaiPhieu == "KIEM_KE_THIEU") {
        LoHang lo;
        lo.maHang = p.maHang;
        lo.soLuong = p.soLuong;
        if (p.maLo != p.maHang) {                         // phieu moi: co du thong tin lo
            lo.maLo = p.maLo; lo.ngayNhap = p.ngayNhapLo; lo.hanSuDung = p.hanLo;
        } else {                                          // phieu cu (truoc khi bo sung): khong ro lo goc
            lo.maLo = "HT_" + p.maPhieu; lo.ngayNhap = p.ngayLap;
            lo.hanSuDung.date = lo.hanSuDung.month = lo.hanSuDung.year = 0;
            cout << "  (Phieu cu khong luu lo goc: tao lo " << lo.maLo << " de tra hang.)\n";
        }
        traLoVeDauHangDoi(dsHangDoi.a[timHoacTaoHangDoi(dsHangDoi, p.maHang)].hangDoi, lo);
        timMatHang(cay, p.maHang)->soLuongTon += p.soLuong;
    } else if (p.loaiPhieu == "DIEU_CHUYEN") {
        string lyDo;
        chuyenPallet(p.maPallet, timKho(p.maKhoDich), timKho(p.maKho), lyDo);
    }
}

// Lay phan ma goc cua phieu (truoc dau '#'), vd "PX01#2" -> "PX01".
string maGoc(const string& maPhieu) {
    size_t vt = maPhieu.find('#');
    return (vt == string::npos) ? maPhieu : maPhieu.substr(0, vt);
}

void hoanTacMenu() {
    NodePhieu* dinh = xemPhieuHoanTac(stackHoanTac);
    if (!dinh) { cout << "Khong con phieu nao co the hoan tac.\n"; return; }
    string goc = maGoc(dinh->data.maPhieu);
    int dem = 0;
    // Hoan tac phieu tren dinh; neu la phieu xuat nhieu lo (PX01#k) thi hoan tac het cac phan cung ma goc
    while ((dinh = xemPhieuHoanTac(stackHoanTac)) != nullptr && maGoc(dinh->data.maPhieu) == goc) {
        string lyDo = lyDoKhongHoanTac(dinh->data);
        if (!lyDo.empty()) {
            cout << "Khong the hoan tac phieu " << dinh->data.maPhieu << ": " << lyDo << "\n";
            break;
        }
        hoanTacPhieuGanNhat(stackHoanTac);               // pop + danh dau daHoanTac
        thucHienHoanTac(dinh->data);
        cout << "Da hoan tac phieu " << dinh->data.maPhieu << " (" << dinh->data.loaiPhieu
             << ", SL " << dinh->data.soLuong << ").\n";
        dem++;
        if (dinh->data.maPhieu.find('#') == string::npos) break;   // phieu don: chi 1 lan
    }
    if (dem == 0) return;
}

void menuLichSu() {
    int chon;
    do {
        cout << "\n===== LICH SU VA HOAN TAC (DSLK + STACK) =====\n"
             << "1. Xem lich su phieu\n2. Hoan tac phieu gan nhat\n3. Loc lich su\n0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        if (chon == 1) inLichSu(lichSu);
        else if (chon == 2) { hoanTacMenu(); dongBoDatabase(); }
        else if (chon == 3) {
            cout << "Nhap 0 de bo qua mot tieu chi.\n";
            string ma = nhapChuoi("Ma hang: ");
            int loai = nhapSoNguyen("Loai phieu (1: NHAP, 2: XUAT, 3: DIEU_CHUYEN, 4: KIEM_KE_THIEU, 5: KIEM_KE_THUA, 0: tat ca): ");
            string tenLoai = (loai == 1) ? "NHAP" : (loai == 2) ? "XUAT" : (loai == 3) ? "DIEU_CHUYEN"
                           : (loai == 4) ? "KIEM_KE_THIEU" : (loai == 5) ? "KIEM_KE_THUA" : "";
            inLichSuLoc(lichSu, ma == "0" ? "" : ma, tenLoai);
        }
        else if (chon != 0) cout << "Lua chon khong hop le!\n";
    } while (chon != 0);
}

// ==================== 9. KIEM KE ====================

// Dua ton ve dung so dem. Thieu: lay tu lo cu nhat (phieu KIEM_KE_THIEU).
// Thua: them lo dieu chinh mang ma phieu (phieu KIEM_KE_THUA).
void dieuChinhTheoKiemKe(const DongKiemKe& d, const string& maPhieu, const ngay& ngayKK) {
    MatHang* mh = timMatHang(cay, d.maHang);
    if (!mh) return;
    int lech = d.soThucTe - mh->soLuongTon;
    if (lech == 0) return;
    HangDoiLo& q = dsHangDoi.a[timHoacTaoHangDoi(dsHangDoi, d.maHang)].hangDoi;
    if (lech < 0) {
        int lay = xuatFIFOVaGhiPhieu(*mh, q, -lech, maPhieu, "KIEM_KE_THIEU", "", ngayKK);
        mh->soLuongTon = d.soThucTe;                 // ton tong theo so dem, ke ca khi lo khong du
        if (lay < -lech) cout << "  (Lo chi con " << lay << ", da lay het.)\n";
    } else {
        LoHang lo;
        lo.maLo = maPhieu; lo.maHang = d.maHang; lo.soLuong = lech; lo.ngayNhap = ngayKK;
        if (q.rear) lo.hanSuDung = q.rear->data.hanSuDung;      // lay han cua lo moi nhat
        else lo.hanSuDung.date = lo.hanSuDung.month = lo.hanSuDung.year = 0;
        nhapLoVaoHangDoi(q, lo);
        PhieuNhapXuat p = taoPhieuRong();
        p.maPhieu = maPhieu; p.loaiPhieu = "KIEM_KE_THUA"; p.maHang = d.maHang; p.maLo = maPhieu;
        p.soLuong = lech; p.ngayLap = ngayKK; p.ngayNhapLo = ngayKK; p.hanLo = lo.hanSuDung;
        ghiPhieu(p);
        mh->soLuongTon += lech;
    }
    cout << "  " << maPhieu << ": " << d.maHang << " " << (lech > 0 ? "+" : "") << lech
         << " -> ton moi " << mh->soLuongTon << "\n";
}

void menuKiemKe() {
    if (cay.soPhanTu == 0) { cout << "Chua co mat hang nao!\n"; return; }
    PhienKiemKe phien;
    khoiTaoPhienKiemKe(phien, cay.soPhanTu);
    cout << "\n===== KIEM KE KHO =====\n"
         << "Nhap ma hang va so dem thuc te. Nhap ma 0 de ket thuc.\n";
    while (!cin.eof()) {
        string ma = nhapChuoi("Ma hang (0 = ket thuc): ");
        if (ma == "0" || ma.empty()) break;
        MatHang* mh = timMatHang(cay, ma);
        if (!mh) { cout << "  Khong tim thay mat hang!\n"; continue; }
        cout << "  " << mh->tenHang << " (" << mh->donViTinh << ")\n";
        int dem = nhapSoNguyen("  So dem thuc te: ");
        if (dem < 0) { cout << "  So dem khong duoc am!\n"; continue; }
        if (timDongKiemKe(phien, ma) != -1) cout << "  Da dem truoc do, ghi de so moi.\n";
        ghiSoDem(phien, *mh, dem);
    }
    inBienBanKiemKe(phien);
    int soLech = soDongLech(phien);
    if (soLech > 0 && nhapSoNguyen("Tao phieu dieu chinh ton kho? (1 = Co, 0 = Khong): ") == 1) {
        string maGocKK = nhapChuoi("Ma phieu kiem ke (vd KK01, khong dau cach): ");
        bool hopLe = !maGocKK.empty() && maGocKK.find(' ') == string::npos;
        for (int i = 1; i <= soLech && hopLe; ++i) {
            string ma = maGocKK + "-" + to_string(i);
            // ma con #k (neu lay nhieu lo) toi da bang so lo cua mat hang
            if (!maPhieuConTrong(ma, MAX_YEU_CAU) || timHangDoiChuaLo(dsHangDoi, ma) != -1) hopLe = false;
        }
        if (!hopLe) cout << "Ma phieu khong hop le hoac da ton tai. Chua dieu chinh.\n";
        else {
            ngay ngayKK = nhapNgay("Ngay kiem ke:");
            int k = 0;
            for (int i = 0; i < phien.soDong; ++i)
                if (chenhLech(phien.ds[i]) != 0)
                    dieuChinhTheoKiemKe(phien.ds[i], maGocKK + "-" + to_string(++k), ngayKK);
            cout << "Da dieu chinh " << k << " mat hang (hoan tac duoc o menu 7).\n";
            dongBoDatabase();
        }
    } else if (soLech == 0 && phien.soDong > 0) {
        cout << "Kho khop so lieu, khong can dieu chinh.\n";
    }
    giaiPhongPhienKiemKe(phien);
}

// ==================== 10. PHAN LOAI ABC ====================

void phanLoaiABCMenu() {
    if (cay.soPhanTu == 0) { cout << "Chua co mat hang nao!\n"; return; }
    MatHang* ds = new MatHang[cay.soPhanTu];
    MucABC* kq = new MucABC[cay.soPhanTu];
    int n = layTatCaMatHang(cay, ds, cay.soPhanTu);
    long long tong = phanLoaiABC(ds, n, kq);
    inBangABC(kq, n, tong);
    delete[] ds;
    delete[] kq;
}

// ==================== 11. HANG DOI YEU CAU XUAT ====================

void themYeuCauMenu() {
    if (hangDoiYeuCauDay(hangDoiYeuCau)) { cout << "Hang doi yeu cau da day!\n"; return; }
    YeuCauXuat yc;
    yc.maYeuCau = nhapChuoi("Ma yeu cau (cung la ma phieu xuat, khong dau cach): ");
    if (yc.maYeuCau.empty() || yc.maYeuCau.find(' ') != string::npos || yc.maYeuCau.find('#') != string::npos) {
        cout << "Ma khong hop le!\n"; return;
    }
    if (coMaYeuCau(hangDoiYeuCau, yc.maYeuCau) || !maPhieuConTrong(yc.maYeuCau, MAX_YEU_CAU)) {
        cout << "Ma yeu cau da ton tai!\n"; return;
    }
    yc.maHang = nhapChuoi("Ma hang: ");
    if (!timMatHang(cay, yc.maHang)) { cout << "Khong tim thay mat hang!\n"; return; }
    yc.soLuong = nhapSoNguyen("So luong can xuat: ");
    if (yc.soLuong <= 0) { cout << "So luong phai lon hon 0!\n"; return; }
    yc.ngayYeuCau = nhapNgay("Ngay yeu cau:");
    themYeuCau(hangDoiYeuCau, yc);
    cout << "Da xep yeu cau vao cuoi hang doi (vi tri " << hangDoiYeuCau.soPhanTu << ").\n";
}

// Xu ly yeu cau o dau hang. true neu da lay ra khoi hang doi (xuat duoc hoac mat hang da bi xoa).
bool xuLyYeuCauDau(const string& maKho, const ngay& ngayXuat) {
    YeuCauXuat* yc = xemYeuCauDau(hangDoiYeuCau);
    if (!yc) return false;
    YeuCauXuat boQua;
    MatHang* mh = timMatHang(cay, yc->maHang);
    if (!mh) {
        cout << "Yeu cau " << yc->maYeuCau << ": mat hang " << yc->maHang << " da bi xoa, bo yeu cau.\n";
        layYeuCauDau(hangDoiYeuCau, boQua);
        return true;
    }
    int idx = timHangDoiTheoMa(dsHangDoi, yc->maHang);
    int tonLo = (idx == -1) ? 0 : tongTonHangDoi(dsHangDoi.a[idx].hangDoi);
    if (tonLo < yc->soLuong || mh->soLuongTon < yc->soLuong) {
        cout << "Yeu cau " << yc->maYeuCau << " can " << yc->soLuong << " " << mh->maHang
             << ", kho chi con " << (tonLo < mh->soLuongTon ? tonLo : mh->soLuongTon) << ". Tiep tuc cho.\n";
        return false;
    }
    if (!maPhieuConTrong(yc->maYeuCau, MAX_YEU_CAU)) {
        cout << "Ma " << yc->maYeuCau << " da bi dung cho phieu khac, bo yeu cau nay.\n";
        layYeuCauDau(hangDoiYeuCau, boQua);
        return true;
    }
    cout << "Xuat yeu cau " << yc->maYeuCau << ":\n";
    int daXuat = xuatFIFOVaGhiPhieu(*mh, dsHangDoi.a[idx].hangDoi, yc->soLuong, yc->maYeuCau,
                                    "XUAT", maKho, ngayXuat);
    cout << "  Da xuat " << daXuat << " " << mh->maHang << ". Ton con: " << mh->soLuongTon << "\n";
    layYeuCauDau(hangDoiYeuCau, boQua);
    return true;
}

void menuYeuCauXuat() {
    int chon;
    do {
        cout << "\n===== HANG DOI YEU CAU XUAT (mang vong) =====\n"
             << "1. Them yeu cau xuat vao hang doi\n2. Xem hang doi\n"
             << "3. Xu ly yeu cau dau hang\n4. Xu ly lan luot den khi gap yeu cau chua du hang\n"
             << "0. Quay lai\n";
        chon = nhapSoNguyen("Lua chon: ");
        switch (chon) {
            case 1: themYeuCauMenu(); break;
            case 2: inHangDoiYeuCau(hangDoiYeuCau); break;
            case 3:
            case 4: {
                if (hangDoiYeuCauRong(hangDoiYeuCau)) { cout << "Khong co yeu cau nao dang cho.\n"; break; }
                string maKho = nhapChuoi("Ma kho xuat: ");
                ngay ngayXuat = nhapNgay("Ngay xuat:");
                if (chon == 3) xuLyYeuCauDau(maKho, ngayXuat);
                else {
                    int dem = 0;
                    while (!hangDoiYeuCauRong(hangDoiYeuCau) && xuLyYeuCauDau(maKho, ngayXuat)) dem++;
                    cout << "Da xu ly " << dem << " yeu cau. Con cho: " << hangDoiYeuCau.soPhanTu << "\n";
                }
                break;
            }
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
        dongBoDatabase();
    } while (chon != 0 && !cin.eof());
}

// ==================== KHOI DONG / KET THUC ====================

void giaiPhongDuLieu() {
    giaiPhongCay(cay);
    giaiPhongDanhSachHangDoi(dsHangDoi);
    for (int i = 0; i < soKhoThucTe; ++i)
        for (int d = 0; d < MAX_DAY; d++)
            for (int k = 0; k < MAX_KE; k++) giaiPhongChong(dsChong[i][d][k]);
    soKhoThucTe = 0;
    giaiPhongDoThi(doThi);
    giaiPhongStackHoanTac(stackHoanTac);
    giaiPhongLichSu(lichSu);
}

// Cho nguoi dung chon file du lieu. Ra: ten file.
string chonDatabase() {
    cout << "===== CHON BO DU LIEU =====\n"
         << "1. QuanLyKho_Mau.db        (3 mat hang, 2 kho)\n"
         << "2. QuanLyKho_Nho.db        (10 mat hang, 2 kho)\n"
         << "3. QuanLyKho_TrungBinh.db  (100 mat hang, 5 kho)\n"
         << "4. QuanLyKho_Lon.db        (1000 mat hang, 10 kho)\n"
         << "5. Nhap ten file khac (chua co thi tao moi)\n";
    int chon = nhapSoNguyen("Lua chon: ");
    switch (chon) {
        case 1: return "QuanLyKho_Mau.db";
        case 2: return "QuanLyKho_Nho.db";
        case 3: return "QuanLyKho_TrungBinh.db";
        case 5: {
            string ten = nhapChuoi("Ten file (.db): ");
            if (!ten.empty()) return ten;
            return "QuanLyKho_Lon.db";
        }
        default: return "QuanLyKho_Lon.db";
    }
}

int main() {
    khoiTaoCay(cay);
    khoiTaoDanhSachHangDoi(dsHangDoi);
    khoiTaoDoThi(doThi);
    khoiTaoLichSu(lichSu);
    khoiTaoStackHoanTac(stackHoanTac);

    tenDatabase = chonDatabase();
    string loi;
    if (!moCoSoDuLieu(database, tenDatabase.c_str(), loi) || !taoBang(database, loi) ||
        !taiDuLieu(database, cay, dsHangDoi, dsKho, dsSoDo, dsChong, soKhoThucTe,
                   doThi, lichSu, stackHoanTac, loi)) {
        cerr << "Khong the mo/nap co so du lieu " << tenDatabase << ": " << loi << "\n";
        if (database) sqlite3_close(database);
        giaiPhongDuLieu();
        return 1;
    }
    fileYeuCau = tenDatabase;
    if (fileYeuCau.size() > 3 && fileYeuCau.substr(fileYeuCau.size() - 3) == ".db")
        fileYeuCau = fileYeuCau.substr(0, fileYeuCau.size() - 3);
    fileYeuCau += "_YeuCauXuat.txt";
    docHangDoiYeuCau(hangDoiYeuCau, fileYeuCau);
    cout << "Da ket noi SQLite: " << tenDatabase << "\n";
    cout << "Da nap " << cay.soPhanTu << " mat hang, " << dsHangDoi.soLuong
         << " hang doi lo, " << soKhoThucTe << " kho, " << lichSu.soPhieu << " phieu, "
         << hangDoiYeuCau.soPhanTu << " yeu cau xuat dang cho.\n";

    int luaChon;
    do {
        cout << "\n================ HE THONG QUAN LY KHO HANG ================\n"
             << "1. Quan ly mat hang (cay AVL)\n"
             << "2. Nhap / xuat kho theo FIFO (hang doi)\n"
             << "3. Xep chong pallet (ngan xep)\n"
             << "4. Quan ly vi tri luu tru (mang 3 chieu)\n"
             << "5. Canh bao het han va ton kho thap\n"
             << "6. Sap xep va tim kiem\n"
             << "7. Lich su va hoan tac phieu (DSLK + ngan xep)\n"
             << "8. Dieu chuyen giua cac kho (do thi + Dijkstra)\n"
             << "9. Kiem ke kho (so dem thuc te)\n"
             << "10. Phan loai ABC theo gia tri ton\n"
             << "11. Hang doi yeu cau xuat cho (mang vong)\n"
             << "12. Do va so sanh hieu nang\n"
             << "0. Thoat\n"
             << "===========================================================\n";
        luaChon = nhapSoNguyen("Nhap lua chon: ");
        switch (luaChon) {
            case 1: menuMatHang(); break;
            case 2: menuNhapXuat(); break;
            case 3: menuXepChong(); break;
            case 4: menuViTri(); break;
            case 5: menuCanhBao(); break;
            case 6: menuSapXepTimKiem(); break;
            case 7: menuLichSu(); break;
            case 8: menuDieuChuyen(); break;
            case 9: menuKiemKe(); break;
            case 10: phanLoaiABCMenu(); break;
            case 11: menuYeuCauXuat(); break;
            case 12: chayDoHieuNang(); break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (luaChon != 0);

    dongBoDatabase();
    giaiPhongDuLieu();
    if (database) { sqlite3_close(database); database = nullptr; }
    cout << "Da luu du lieu va thoat chuong trinh.\n";
    return 0;
}
