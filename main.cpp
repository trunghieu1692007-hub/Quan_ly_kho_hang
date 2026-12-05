// main.cpp - Menu chinh: goi cac ham cua kho tong (11.KhoTong) va luu file (12.LuuFile)
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "12.LuuFile.h"
using namespace std;

const string THU_MUC_DU_LIEU = "data/";

// ================= Ham nhap lieu an toan =================

// Nhap so nguyen; go chu thi bao loi va nhap lai (khong bi thoat chuong trinh).
static long long nhapSo(const string& loiNhac) {
    long long x;
    while (true) {
        cout << loiNhac;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Vui long nhap so!\n";
    }
}

// Nhap chuoi khong rong, khong chua '|' (dau '|' dung de tach truong trong file).
static string nhapChuoi(const string& loiNhac) {
    string s;
    while (true) {
        cout << loiNhac;
        if (!getline(cin, s)) exit(0);
        if (!s.empty() && s[s.length() - 1] == '\r') s.erase(s.length() - 1);
        if (s.empty()) { cout << "  Khong duoc de trong!\n"; continue; }
        if (s.find('|') != string::npos) { cout << "  Khong duoc chua dau '|'!\n"; continue; }
        return s;
    }
}

static ngay nhapNgay(const string& loiNhac) {
    ngay n;
    cout << loiNhac << "\n";
    n.date = (int)nhapSo("  Ngay: ");
    n.month = (int)nhapSo("  Thang: ");
    n.year = (int)nhapSo("  Nam: ");
    return n;
}

static void inKetQua(KetQuaKho kq) { cout << ">> " << ktThongBao(kq) << "\n"; }

// ================= Cac chuc nang =================

static void chucNangThemMatHang(KhoTong& kt) {
    MatHang mh;
    mh.maHang = nhapChuoi("Ma hang: ");
    mh.tenHang = nhapChuoi("Ten hang: ");
    mh.donViTinh = nhapChuoi("Don vi tinh: ");
    mh.donGia = nhapSo("Don gia: ");
    mh.coHanSuDung = (nhapSo("Co han su dung? (1 = co, 0 = khong): ") == 1);
    mh.mucTonToiThieu = (int)nhapSo("Muc ton toi thieu: ");
    inKetQua(ktThemMatHang(kt, mh));
}

static void chucNangSuaMatHang(KhoTong& kt) {
    MatHang mh;
    mh.maHang = nhapChuoi("Ma hang can sua: ");
    if (timMatHang(kt.cayMH, mh.maHang) == nullptr) { inKetQua(KT_KHONG_CO_MAT_HANG); return; }
    mh.tenHang = nhapChuoi("Ten moi: ");
    mh.donViTinh = nhapChuoi("Don vi tinh moi: ");
    mh.donGia = nhapSo("Don gia moi: ");
    mh.coHanSuDung = (nhapSo("Co han su dung? (1/0): ") == 1);
    mh.mucTonToiThieu = (int)nhapSo("Muc ton toi thieu moi: ");
    inKetQua(ktSuaMatHang(kt, mh));
}

static void chucNangTimTheoTen(const KhoTong& kt) {
    string ten = nhapChuoi("Ten hang can tim (dung ca chu hoa/thuong): ");
    MatHang* ds = new MatHang[MAX_MAT_HANG];
    int n = ktLayMangMatHang(kt, ds);
    int i = timTheoTen(ds, n, ten);
    if (i == -1) cout << ">> Khong tim thay.\n";
    else inMangMatHang(ds + i, 1);
    delete[] ds;
}

static void chucNangNhapLo(KhoTong& kt) {
    LoHang lo;
    lo.maHang = nhapChuoi("Ma hang: ");
    MatHang* mh = timMatHang(kt.cayMH, lo.maHang);
    if (mh == nullptr) { inKetQua(KT_KHONG_CO_MAT_HANG); return; }
    lo.maLo = nhapChuoi("Ma lo: ");
    lo.soLuong = (int)nhapSo("So luong: ");
    lo.ngayNhap = kt.homNay;
    if (mh->coHanSuDung) lo.hanSuDung = nhapNgay("Han su dung:");
    else lo.hanSuDung = {0, 0, 0};                    // nam = 0 nghia la khong co han
    inKetQua(ktNhapLo(kt, lo));
}

static void chucNangSapXep(const KhoTong& kt) {
    cout << "  1. Theo ma (tang)   2. Theo ten (tang)\n"
         << "  3. Theo ton (giam)  4. Theo don gia (giam)\n";
    int chon = (int)nhapSo("  Chon: ");
    MatHang* ds = new MatHang[MAX_MAT_HANG];
    int n = ktLayMangMatHang(kt, ds);
    if (chon == 1) sapXepTheoMa(ds, n);
    else if (chon == 2) sapXepTheoTen(ds, n);
    else if (chon == 3) sapXepTheoTon(ds, n);
    else if (chon == 4) sapXepTheoDonGia(ds, n);
    else { cout << ">> Lua chon khong hop le.\n"; delete[] ds; return; }
    inMangMatHang(ds, n);
    delete[] ds;
}

static void chucNangDuongDi(const KhoTong& kt) {
    string nguon = nhapChuoi("Kho nguon: ");
    string dich = nhapChuoi("Kho dich: ");
    string duongDi[MAX_KHO];
    int soDinh = 0;
    double tong = 0;
    if (!timDuongNganNhat(kt.doThi, nguon, dich, duongDi, soDinh, tong)) {
        cout << ">> Khong co duong di (hoac sai ma kho).\n";
        return;
    }
    cout << ">> Duong ngan nhat: ";
    for (int i = 0; i < soDinh; i++) cout << duongDi[i] << (i + 1 < soDinh ? " -> " : "");
    cout << "  (" << tong << " km)\n";
}

static void inMenu(const KhoTong& kt) {
    cout << "\n=========== HE THONG QUAN LY KHO HANG (" << kt.soDo.maKho << ", ngay "
         << kt.homNay.date << "/" << kt.homNay.month << "/" << kt.homNay.year << ") ===========\n"
         << " MAT HANG   [1] Them   [2] Sua   [3] Xoa   [4] Danh sach\n"
         << "            [5] Tim theo ma   [6] Tim theo ten   [7] Sap xep\n"
         << " NHAP XUAT  [8] Nhap lo   [9] Xuat FIFO   [10] Xem lo cua mat hang\n"
         << "            [11] Hoan tac phieu nhap   [12] Lich su phieu\n"
         << " CANH BAO   [13] Sap/da het han   [14] Ton kho thap\n"
         << " VI TRI     [15] Xep pallet   [16] Lay pallet   [17] Xem chong   [18] So do kho\n"
         << " DIEU CHUYEN [19] Them kho   [20] Them tuyen   [21] Duong ngan nhat   [22] Xem cac kho\n"
         << " FILE       [23] Luu file\n"
         << " [0] Thoat\n"
         << "==========================================================================\n";
}

int main() {
    KhoTong* kt = new KhoTong;   // KhoTong lon (so do + chong), dat tren heap
    if (docKhoTuFile(*kt, THU_MUC_DU_LIEU)) {
        cout << "Da doc du lieu tu " << THU_MUC_DU_LIEU << " (" << kt->cayMH.soPhanTu << " mat hang).\n";
    } else {
        Kho macDinh = {"K01", "Kho chinh", "Ha Noi", 3, 4, 5};
        ktKhoiTao(*kt, macDinh);
        cout << "Khong tim thay " << THU_MUC_DU_LIEU << "kho.txt -> tao kho rong K01 (3 day, 4 ke, 5 tang).\n";
    }
    kt->homNay = nhapNgay("Nhap ngay lam viec hom nay:");

    int chon;
    do {
        inMenu(*kt);
        chon = (int)nhapSo("Nhap lua chon: ");
        switch (chon) {
            case 1: chucNangThemMatHang(*kt); break;
            case 2: chucNangSuaMatHang(*kt); break;
            case 3: inKetQua(ktXoaMatHang(*kt, nhapChuoi("Ma hang can xoa: "))); break;
            case 4: inMatHang(kt->cayMH); break;
            case 5: {
                MatHang* mh = timMatHang(kt->cayMH, nhapChuoi("Ma hang: "));
                if (mh == nullptr) cout << ">> Khong tim thay.\n"; else inMangMatHang(mh, 1);
                break;
            }
            case 6: chucNangTimTheoTen(*kt); break;
            case 7: chucNangSapXep(*kt); break;
            case 8: chucNangNhapLo(*kt); break;
            case 9: {
                string ma = nhapChuoi("Ma hang: ");
                int sl = (int)nhapSo("So luong xuat: ");
                inKetQua(ktXuatHang(*kt, ma, sl));
                break;
            }
            case 10: {
                HangDoiLo* q = ktLayHangDoi(*kt, nhapChuoi("Ma hang: "));
                if (q == nullptr) inKetQua(KT_KHONG_CO_MAT_HANG); else inHangDoi(*q);
                break;
            }
            case 11: {
                PhieuNhapXuat p;
                KetQuaKho kq = ktHoanTac(*kt, p);
                inKetQua(kq);
                if (kq == KT_OK) cout << "   Da hoan tac phieu " << p.maPhieu << " (lo " << p.maLo
                                      << ", " << p.soLuong << ")\n";
                break;
            }
            case 12: inLichSu(kt->lichSu); break;
            case 13: ktCanhBaoHetHan(*kt, (int)nhapSo("Canh bao truoc bao nhieu ngay: ")); break;
            case 14: quetCanhBaoTonThap(kt->cayMH); break;
            case 15: {
                Pallet p;
                p.maPallet = nhapChuoi("Ma pallet: ");
                p.maLo = nhapChuoi("Ma lo tren pallet: ");
                p.soLuong = (int)nhapSo("So luong: ");
                p.trongLuong = (int)nhapSo("Trong luong (kg): ");
                p.day = (int)nhapSo("Day (tu 1): ");
                p.ke = (int)nhapSo("Ke (tu 1): ");
                p.tang = 0;
                inKetQua(ktXepPallet(*kt, p));
                break;
            }
            case 16: {
                Pallet p;
                int d = (int)nhapSo("Day (tu 1): ");
                int k = (int)nhapSo("Ke (tu 1): ");
                KetQuaKho kq = ktLayPallet(*kt, d, k, p);
                inKetQua(kq);
                if (kq == KT_OK) cout << "   Da lay pallet " << p.maPallet << " o tang " << p.tang << "\n";
                break;
            }
            case 17: {
                int d = (int)nhapSo("Day (tu 1): ");
                int k = (int)nhapSo("Ke (tu 1): ");
                if (!oHopLe(kt->soDo, d - 1, k - 1, 0)) inKetQua(KT_SAI_VI_TRI);
                else inChong(kt->chong[d - 1][k - 1]);
                break;
            }
            case 18: inSoDo(kt->soDo); break;
            case 19: {
                Kho k;
                k.maKho = nhapChuoi("Ma kho: ");
                k.tenKho = nhapChuoi("Ten kho: ");
                k.diaChi = nhapChuoi("Dia chi: ");
                k.soDay = k.soKe = k.soTang = 0;
                cout << (themKhoVaoDoThi(kt->doThi, k) ? ">> Thanh cong.\n" : ">> Loi: trung ma hoac da day.\n");
                break;
            }
            case 20: {
                string a = nhapChuoi("Kho 1: ");
                string b = nhapChuoi("Kho 2: ");
                long long km = nhapSo("Khoang cach (km): ");
                cout << (themTuyen(kt->doThi, a, b, (double)km) ? ">> Thanh cong.\n" : ">> Loi: sai ma kho / km <= 0.\n");
                break;
            }
            case 21: chucNangDuongDi(*kt); break;
            case 22: inDoThi(kt->doThi); break;
            case 23:
                cout << (ghiKhoRaFile(*kt, THU_MUC_DU_LIEU) ? ">> Da luu vao " + THU_MUC_DU_LIEU + "\n"
                                                            : ">> Loi: khong ghi duoc file (thu muc data/ co ton tai?)\n");
                break;
            case 0:
                if (nhapSo("Luu truoc khi thoat? (1 = co, 0 = khong): ") == 1)
                    cout << (ghiKhoRaFile(*kt, THU_MUC_DU_LIEU) ? ">> Da luu.\n" : ">> Loi ghi file.\n");
                break;
            default: cout << ">> Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    ktGiaiPhong(*kt);
    delete kt;
    return 0;
}
