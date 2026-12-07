// 12.HieuNang.cpp - Do va so sanh hieu nang (yeu cau "bo du lieu du lon de so sanh hieu nang")
// Moi phep do chay tren CUNG mot bo du lieu sinh ngau nhien, do thoi gian bang <chrono>
// (<chrono> chi dung de bam gio, khong phai CTDL hay thuat toan).
#include "12.HieuNang.h"
#include <chrono>
#include <iomanip>
#include <limits>

using namespace std;

// ---------- Ham phu ----------

// Muc dich: sinh so gia ngau nhien (phuong phap dong du tuyen tinh - LCG).
static unsigned int soNgauNhien(unsigned int& trangThai) {
    trangThai = trangThai * 1103515245u + 12345u;
    return (trangThai >> 8) & 0xFFFFFF;
}

// Muc dich: tao ma "MH" + 7 chu so tu so nguyen.
static string taoMa(int so) {
    string s = to_string(so);
    while (s.size() < 7) s = "0" + s;
    return "MH" + s;
}

// Muc dich: sinh n mat hang ma 0..n-1 roi tron ngau nhien (Fisher-Yates).
void sinhMatHangNgauNhien(MatHang a[], int n, unsigned int seed) {
    unsigned int tt = seed;
    for (int i = 0; i < n; i++) {
        a[i].maHang = taoMa(i);
        a[i].tenHang = "Hang " + to_string(i);
        a[i].donViTinh = "Cai";
        a[i].donGia = 1000 + soNgauNhien(tt) % 1000000;
        a[i].coHanSuDung = false;
        a[i].mucTonToiThieu = 10;
        a[i].soLuongTon = soNgauNhien(tt) % 500;
    }
    for (int i = n - 1; i > 0; i--) {             // tron Fisher-Yates
        int j = soNgauNhien(tt) % (i + 1);
        MatHang tam = a[i]; a[i] = a[j]; a[j] = tam;
    }
}

// Muc dich: sap xep chen tang dan theo ma (sach muc 5.2.1).
void sapXepChenTheoMa(MatHang a[], int n) {
    for (int i = 1; i < n; i++) {
        MatHang khoa = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].maHang > khoa.maHang) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = khoa;
    }
}

// Muc dich: tim tuan tu theo ma (muc 6.1.1).
int timTuanTuTheoMa(const MatHang a[], int n, const string& maHang) {
    for (int i = 0; i < n; i++)
        if (a[i].maHang == maHang) return i;
    return -1;
}

// Dong ho bam gio (mili giay).
static double msTu(chrono::steady_clock::time_point batDau) {
    return chrono::duration<double, milli>(chrono::steady_clock::now() - batDau).count();
}

static void inDong(const string& thaoTac, const string& cach1, double t1, const string& cach2, double t2, bool uocTinh2 = false) {
    cout << left << setw(26) << thaoTac
         << setw(18) << cach1 << right << setw(11) << fixed << setprecision(3) << t1 << "   "
         << left << setw(18) << cach2 << right << setw(11) << t2 << (uocTinh2 ? "*" : " ");
    if (t1 > 0) cout << setw(10) << setprecision(1) << (t2 / t1) << "x";
    cout << "\n";
}

// Muc dich: do mot bo du lieu kich thuoc n.
static void doMotKichThuoc(int n) {
    const int SO_TRUY_VAN = 1000;
    MatHang* goc = new MatHang[n];
    sinhMatHangNgauNhien(goc, n, 20261207u);
    string* truyVan = new string[SO_TRUY_VAN];
    unsigned int tt = 12345u;
    for (int i = 0; i < SO_TRUY_VAN; i++)          // 1/2 truy van co ton tai, 1/2 khong
        truyVan[i] = (i % 2 == 0) ? taoMa(soNgauNhien(tt) % n) : taoMa(n + (int)(soNgauNhien(tt) % n));

    cout << "\n--- n = " << n << " mat hang, " << SO_TRUY_VAN << " lan tim ---\n";
    cout << left << setw(26) << "Thao tac" << setw(18) << "Cach 1" << right << setw(11) << "ms" << "   "
         << left << setw(18) << "Cach 2" << right << setw(11) << "ms" << " " << setw(11) << "C2/C1" << "\n";
    cout << string(98, '-') << "\n";

    // 1. Xay cay AVL
    CayMatHang cay;
    khoiTaoCay(cay);
    auto t = chrono::steady_clock::now();
    for (int i = 0; i < n; i++) themMatHang(cay, goc[i]);
    double tXayCay = msTu(t);

    // 2. Tim theo ma
    int timThay1 = 0, timThay2 = 0;
    t = chrono::steady_clock::now();
    for (int i = 0; i < SO_TRUY_VAN; i++) if (timMatHang(cay, truyVan[i])) timThay1++;
    double tAVL = msTu(t);
    t = chrono::steady_clock::now();
    for (int i = 0; i < SO_TRUY_VAN; i++) if (timTuanTuTheoMa(goc, n, truyVan[i]) != -1) timThay2++;
    double tTuanTu = msTu(t);
    inDong("Tim theo ma", "Cay AVL", tAVL, "Tuan tu", tTuanTu);

    // 3. Sap xep theo ma
    MatHang* a = new MatHang[n];
    for (int i = 0; i < n; i++) a[i] = goc[i];
    t = chrono::steady_clock::now();
    sapXepTheoMa(a, n);
    double tQuick = msTu(t);
    double tChen;
    bool uocTinh = false;
    const int GIOI_HAN_CHEN = 20000;               // chen O(n^2) qua cham voi n lon
    if (n <= GIOI_HAN_CHEN) {
        MatHang* b = new MatHang[n];
        for (int i = 0; i < n; i++) b[i] = goc[i];
        t = chrono::steady_clock::now();
        sapXepChenTheoMa(b, n);
        tChen = msTu(t);
        delete[] b;
    } else {                                        // uoc tinh: do tren m phan tu roi nhan (n/m)^2
        int m = 10000;
        MatHang* b = new MatHang[m];
        for (int i = 0; i < m; i++) b[i] = goc[i];
        t = chrono::steady_clock::now();
        sapXepChenTheoMa(b, m);
        tChen = msTu(t) * (double)n / m * (double)n / m;
        delete[] b;
        uocTinh = true;
    }
    inDong("Sap xep theo ma", "Quick sort", tQuick, "Sap xep chen", tChen, uocTinh);

    // 4. Tim tren mang da sap
    int timThay3 = 0, timThay4 = 0;
    t = chrono::steady_clock::now();
    for (int i = 0; i < SO_TRUY_VAN; i++) if (timNhiPhanTheoMa(a, n, truyVan[i]) != -1) timThay3++;
    double tNhiPhan = msTu(t);
    t = chrono::steady_clock::now();
    for (int i = 0; i < SO_TRUY_VAN; i++) if (timTuanTuTheoMa(a, n, truyVan[i]) != -1) timThay4++;
    double tTuanTu2 = msTu(t);
    inDong("Tim tren mang da sap", "Nhi phan", tNhiPhan, "Tuan tu", tTuanTu2);

    cout << "Xay cay AVL " << n << " phan tu: " << setprecision(3) << tXayCay << " ms, chieu cao = "
         << chieuCaoCay(cay) << " (log2 n ~ ";
    int lg = 0;
    for (int x = n; x > 1; x /= 2) lg++;
    cout << lg << ")\n";
    if (timThay1 != timThay2 || timThay3 != timThay4 || timThay1 != SO_TRUY_VAN / 2)
        cout << "[!] Ket qua tim kiem giua hai cach KHONG khop!\n";
    else cout << "Kiem tra: hai cach tim cho cung ket qua (" << timThay1 << "/" << SO_TRUY_VAN << " tim thay).\n";
    if (uocTinh) cout << "(*) Uoc tinh tu lan do voi 10.000 phan tu, vi O(n^2) chay qua lau.\n";
    cout.unsetf(ios::fixed);

    giaiPhongCay(cay);
    delete[] a;
    delete[] truyVan;
    delete[] goc;
}

// Muc dich: menu do hieu nang.
void chayDoHieuNang() {
    cout << "\n===== DO VA SO SANH HIEU NANG =====\n"
         << "1. Chay voi n = 1.000, 10.000, 100.000\n2. Tu nhap n\n0. Quay lai\n"
         << "Lua chon: ";
    int chon;
    if (!(cin >> chon)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return; }
    if (chon == 1) {
        int ds[3] = {1000, 10000, 100000};
        for (int i = 0; i < 3; i++) doMotKichThuoc(ds[i]);
        cout << "\nNhan xet: khi n tang 10 lan, thoi gian AVL/nhi phan tang rat it (O(log n)),\n"
             << "tim tuan tu tang ~10 lan (O(n)), sap xep chen tang ~100 lan (O(n^2)).\n";
    } else if (chon == 2) {
        int n;
        cout << "n (100 - 1.000.000): ";
        if (cin >> n && n >= 100 && n <= 1000000) doMotKichThuoc(n);
        else { cout << "n khong hop le.\n"; cin.clear(); }
    }
}
