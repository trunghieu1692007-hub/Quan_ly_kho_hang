// 12.LuuFile.cpp - Doc / ghi kho ra file .txt
#include "12.LuuFile.h"
#include <iostream>
#include <fstream>
using namespace std;

// Muc dich: tach 1 dong thanh cac truong theo dau '|'.
// Vao: dong, mang truong[], toiDa. Ra: so truong tach duoc. Do phuc tap O(do dai dong).
int tachTruong(const string& dong, string truong[], int toiDa) {
    int dem = 0;
    size_t batDau = 0;
    while (dem < toiDa) {
        size_t viTri = dong.find('|', batDau);
        if (viTri == string::npos) {
            truong[dem++] = dong.substr(batDau);
            break;
        }
        truong[dem++] = dong.substr(batDau, viTri - batDau);
        batDau = viTri + 1;
    }
    return dem;
}

// Doi chuoi -> so, tra ve false neu chuoi khong phai so (khong de chuong trinh bi dung).
static bool doiSo(const string& s, long long& kq) {
    try {
        size_t daDoc = 0;
        kq = stoll(s, &daDoc);
        return daDoc == s.length();
    } catch (...) {
        return false;
    }
}

static bool doiSoInt(const string& s, int& kq) {
    long long t;
    if (!doiSo(s, t)) return false;
    kq = (int)t;
    return true;
}

static bool doiNgay(const string t[], ngay& n) {
    return doiSoInt(t[0], n.date) && doiSoInt(t[1], n.month) && doiSoInt(t[2], n.year);
}

static void boKyTuCR(string& dong) {                // file tao tren Windows co '\r' cuoi dong
    if (!dong.empty() && dong[dong.length() - 1] == '\r') dong.erase(dong.length() - 1);
}

// Muc dich: doc toan bo kho tu thu muc. kt phai CHUA khoi tao (ham tu khoi tao).
// Dong sai dinh dang thi bo qua va bao so dong. Do phuc tap O(tong so dong * chi phi chen).
bool docKhoTuFile(KhoTong& kt, const string& thuMuc) {
    string dong, t[12];
    int soDongLoi = 0;

    // 1. kho.txt: dong KHO dau tien la kho chinh (dung de khoi tao so do)
    ifstream fKho((thuMuc + "kho.txt").c_str());
    if (!fKho) return false;
    bool daKhoiTao = false;
    while (getline(fKho, dong)) {
        boKyTuCR(dong);
        if (dong.empty()) continue;
        int n = tachTruong(dong, t, 12);
        if (t[0] == "KHO" && n == 7) {
            Kho k;
            k.maKho = t[1]; k.tenKho = t[2]; k.diaChi = t[3];
            if (!doiSoInt(t[4], k.soDay) || !doiSoInt(t[5], k.soKe) || !doiSoInt(t[6], k.soTang)) {
                soDongLoi++; continue;
            }
            if (!daKhoiTao) { ktKhoiTao(kt, k); daKhoiTao = true; }
            else themKhoVaoDoThi(kt.doThi, k);
        } else if (t[0] == "TUYEN" && n == 4 && daKhoiTao) {
            long long km;
            if (!doiSo(t[3], km) || !themTuyen(kt.doThi, t[1], t[2], (double)km)) soDongLoi++;
        } else {
            soDongLoi++;
        }
    }
    if (!daKhoiTao) return false;

    // 2. mathang.txt (ton doc tu file chi de tham khao; ton that = tong cac lo)
    ifstream fMH((thuMuc + "mathang.txt").c_str());
    while (fMH && getline(fMH, dong)) {
        boKyTuCR(dong);
        if (dong.empty()) continue;
        MatHang mh;
        int hsd;
        if (tachTruong(dong, t, 12) != 7 || !doiSo(t[3], mh.donGia) || !doiSoInt(t[4], hsd)
            || !doiSoInt(t[5], mh.mucTonToiThieu)) { soDongLoi++; continue; }
        mh.maHang = t[0]; mh.tenHang = t[1]; mh.donViTinh = t[2];
        mh.coHanSuDung = (hsd == 1);
        if (ktThemMatHang(kt, mh) != KT_OK) soDongLoi++;
    }

    // 3. lo.txt: doc theo dung thu tu -> giu thu tu FIFO
    ifstream fLo((thuMuc + "lo.txt").c_str());
    while (fLo && getline(fLo, dong)) {
        boKyTuCR(dong);
        if (dong.empty()) continue;
        LoHang lo;
        if (tachTruong(dong, t, 12) != 9 || !doiSoInt(t[2], lo.soLuong)
            || !doiNgay(t + 3, lo.ngayNhap) || !doiNgay(t + 6, lo.hanSuDung)) { soDongLoi++; continue; }
        lo.maLo = t[0]; lo.maHang = t[1];
        MatHang* mh = timMatHang(kt.cayMH, lo.maHang);
        HangDoiLo* q = ktLayHangDoi(kt, lo.maHang);
        if (mh == nullptr || q == nullptr || lo.soLuong <= 0) { soDongLoi++; continue; }
        nhapLoVaoHangDoi(*q, lo);                  // khong ghi phieu: day la du lieu cu
        mh->soLuongTon += lo.soLuong;
    }

    // 4. pallet.txt: doc tu day len dinh -> xep lai dung thu tu
    ifstream fPal((thuMuc + "pallet.txt").c_str());
    while (fPal && getline(fPal, dong)) {
        boKyTuCR(dong);
        if (dong.empty()) continue;
        Pallet p;
        if (tachTruong(dong, t, 12) != 6 || !doiSoInt(t[2], p.soLuong) || !doiSoInt(t[3], p.trongLuong)
            || !doiSoInt(t[4], p.day) || !doiSoInt(t[5], p.ke)) { soDongLoi++; continue; }
        p.maPallet = t[0]; p.maLo = t[1]; p.tang = 0;
        if (ktXepPallet(kt, p) != KT_OK) soDongLoi++;
    }

    // 5. lichsu.txt
    ifstream fLS((thuMuc + "lichsu.txt").c_str());
    while (fLS && getline(fLS, dong)) {
        boKyTuCR(dong);
        if (dong.empty()) continue;
        PhieuNhapXuat p;
        int daHT;
        if (tachTruong(dong, t, 12) != 10 || !doiNgay(t + 5, p.ngayLap) || !doiSoInt(t[8], p.soLuong)
            || !doiSoInt(t[9], daHT)) { soDongLoi++; continue; }
        p.maPhieu = t[0]; p.maLo = t[1]; p.maKho = t[2]; p.maKhoDich = t[3]; p.loaiPhieu = t[4];
        p.daHoanTac = (daHT == 1);
        ktThemPhieuLichSu(kt, p);
    }

    if (soDongLoi > 0) cout << "Canh bao: bo qua " << soDongLoi << " dong sai dinh dang.\n";
    return true;
}

// Muc dich: ghi pallet cua 1 chong tu DAY len DINH. Stack chi biet dinh,
// nen chep ra mang tam (toi da MAX_TANG phan tu) roi ghi nguoc. O(so tang).
static void ghiMotChong(ofstream& f, const ChongPallet& st) {
    const Pallet* tam[MAX_TANG];
    int n = 0;
    for (NodePallet* p = st.top; p != nullptr && n < MAX_TANG; p = p->next) tam[n++] = &p->data;
    for (int i = n - 1; i >= 0; i--)
        f << tam[i]->maPallet << '|' << tam[i]->maLo << '|' << tam[i]->soLuong << '|'
          << tam[i]->trongLuong << '|' << tam[i]->day << '|' << tam[i]->ke << '\n';
}

// Muc dich: ghi toan bo kho ra 5 file. Ra: false neu khong mo duoc file.
// Do phuc tap O(tong so ban ghi).
bool ghiKhoRaFile(const KhoTong& kt, const string& thuMuc) {
    ofstream fKho((thuMuc + "kho.txt").c_str());
    ofstream fMH((thuMuc + "mathang.txt").c_str());
    ofstream fLo((thuMuc + "lo.txt").c_str());
    ofstream fPal((thuMuc + "pallet.txt").c_str());
    ofstream fLS((thuMuc + "lichsu.txt").c_str());
    if (!fKho || !fMH || !fLo || !fPal || !fLS) return false;

    // kho chinh = dinh 0 cua do thi, so do lay tu kt.soDo
    for (int i = 0; i < kt.doThi.soKho; i++) {
        const Kho& k = kt.doThi.dsKho[i];
        int sd = k.soDay, sk = k.soKe, st = k.soTang;
        if (i == 0) { sd = kt.soDo.soDay; sk = kt.soDo.soKe; st = kt.soDo.soTang; }
        fKho << "KHO|" << k.maKho << '|' << k.tenKho << '|' << k.diaChi << '|'
             << sd << '|' << sk << '|' << st << '\n';
    }
    for (int i = 0; i < kt.doThi.soKho; i++)
        for (CanhKe* c = kt.doThi.ke[i]; c != nullptr; c = c->next)
            if (i < c->dich)                          // do thi vo huong: moi tuyen ghi 1 lan
                fKho << "TUYEN|" << kt.doThi.dsKho[i].maKho << '|' << kt.doThi.dsKho[c->dich].maKho
                     << '|' << (long long)c->trongSo << '\n';

    MatHang* ds = new MatHang[MAX_MAT_HANG];
    int n = ktLayMangMatHang(kt, ds);
    for (int i = 0; i < n; i++)
        fMH << ds[i].maHang << '|' << ds[i].tenHang << '|' << ds[i].donViTinh << '|' << ds[i].donGia
            << '|' << (ds[i].coHanSuDung ? 1 : 0) << '|' << ds[i].mucTonToiThieu << '|'
            << ds[i].soLuongTon << '\n';
    delete[] ds;

    for (NodeHangDoi* h = kt.dsHangDoi; h != nullptr; h = h->next)
        for (NodeLo* p = h->q.front; p != nullptr; p = p->next) {
            const LoHang& lo = p->data;
            fLo << lo.maLo << '|' << lo.maHang << '|' << lo.soLuong << '|'
                << lo.ngayNhap.date << '|' << lo.ngayNhap.month << '|' << lo.ngayNhap.year << '|'
                << lo.hanSuDung.date << '|' << lo.hanSuDung.month << '|' << lo.hanSuDung.year << '\n';
        }

    for (int d = 0; d < MAX_DAY; d++)
        for (int k = 0; k < MAX_KE; k++) ghiMotChong(fPal, kt.chong[d][k]);

    for (NodePhieu* p = kt.lichSu.head; p != nullptr; p = p->next) {
        const PhieuNhapXuat& x = p->data;
        fLS << x.maPhieu << '|' << x.maLo << '|' << x.maKho << '|' << x.maKhoDich << '|' << x.loaiPhieu
            << '|' << x.ngayLap.date << '|' << x.ngayLap.month << '|' << x.ngayLap.year << '|'
            << x.soLuong << '|' << (x.daHoanTac ? 1 : 0) << '\n';
    }
    return true;
}
