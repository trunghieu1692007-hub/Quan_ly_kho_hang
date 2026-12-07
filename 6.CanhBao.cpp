// 6.CanhBao.cpp - Chuc nang 5: Canh bao sap het han, ton kho thap
// Khong luu bang canh bao rieng: khi can thi duyet hang doi lo (muc 3.5) va duyet giua cay AVL (muc 4, 6.3),
// nen ket qua luon dung voi du lieu hien tai.
#include "6.CanhBao.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Muc dich: doi ngay thanh so ngay ke tu moc co dinh (cong thuc lich Gregory), de tru hai ngay.
static long long doiNgayThanhSo(const ngay& d) {
    int y = d.year;
    int m = d.month;
    if (m <= 2) {
        y--;
        m += 12;
    }
    return 365LL * y + y / 4 - y / 100 + y / 400 + (153 * (m + 1)) / 5 + d.date;
}

// Muc dich: so ngay tu homNay den han (am neu qua han).
int soNgayDenHan(const ngay& homNay, const ngay& han) {
    return (int)(doiNgayThanhSo(han) - doiNgayThanhSo(homNay));
}

// Muc dich: lo con han nhung con <= soNgayCanhBao ngay.
bool sapHetHan(const LoHang& lo, const ngay& homNay, int soNgayCanhBao) {
    if (lo.hanSuDung.year == 0 || soNgayCanhBao < 0) {
        return false;
    }
    int conLai = soNgayDenHan(homNay, lo.hanSuDung);
    return (conLai >= 0 && conLai <= soNgayCanhBao);
}

// Muc dich: lo da qua han.
bool daHetHan(const LoHang& lo, const ngay& homNay) {
    if (lo.hanSuDung.year == 0) {
        return false;
    }
    return soNgayDenHan(homNay, lo.hanSuDung) < 0;
}

// Muc dich: ton < muc toi thieu.
bool tonThap(const MatHang& mh) {
    return mh.soLuongTon < mh.mucTonToiThieu;
}

// Muc dich: in cac lo SAP het han hoac DA het han cua mot hang doi (bo qua lo an toan).
// Vao: q, homNay, soNgayCanhBao. Ra: so lo duoc canh bao.
int quetCanhBaoHetHan(const HangDoiLo& q, const ngay& homNay, int soNgayCanhBao) {
    int dem = 0;
    for (NodeLo* p = q.front; p != nullptr; p = p->next) {
        const LoHang& lo = p->data;
        bool het = daHetHan(lo, homNay);
        bool sap = sapHetHan(lo, homNay, soNgayCanhBao);
        if (!het && !sap) continue;             // lo an toan hoac khong co HSD: bo qua
        dem++;
        string strHan = to_string(lo.hanSuDung.date) + "/" + to_string(lo.hanSuDung.month) + "/" + to_string(lo.hanSuDung.year);
        cout << left
             << setw(12) << lo.maLo
             << setw(12) << lo.maHang
             << setw(10) << lo.soLuong
             << setw(15) << strHan;
        if (het) cout << "[!] DA HET HAN\n";
        else cout << "Sap het (con " << soNgayDenHan(homNay, lo.hanSuDung) << " ngay)\n";
    }
    return dem;
}

// Muc dich: in tieu de bang canh bao het han (goi 1 lan truoc khi quet cac hang doi).
void inTieuDeCanhBaoHetHan() {
    cout << "\n================ CANH BAO LO HANG SAP / DA HET HAN ================\n";
    cout << left
         << setw(12) << "Ma Lo"
         << setw(12) << "Ma Hang"
         << setw(10) << "So Luong"
         << setw(15) << "Han Dung"
         << "Trang Thai\n";
    cout << "-------------------------------------------------------------------------\n";
}

// Muc dich: duyet giua cay AVL, in mat hang ton thap.
static void duyetCayCanhBaoTon(const NodeMatHang* goc, bool& coCanhBao) {
    if (goc == nullptr) return;

    duyetCayCanhBaoTon(goc->trai, coCanhBao);

    if (tonThap(goc->data)) {
        coCanhBao = true;
        int thieuHut = goc->data.mucTonToiThieu - goc->data.soLuongTon;
        // Goi y: nhap them de ton dat gap doi muc toi thieu (con du hang cho dot sau)
        int nenNhap = 2 * goc->data.mucTonToiThieu - goc->data.soLuongTon;
        cout << left
             << setw(12) << goc->data.maHang
             << setw(25) << goc->data.tenHang
             << setw(15) << goc->data.soLuongTon
             << setw(15) << goc->data.mucTonToiThieu
             << setw(12) << thieuHut
             << nenNhap << (goc->data.soLuongTon == 0 ? "  (HET HANG)" : "") << "\n";
    }

    duyetCayCanhBaoTon(goc->phai, coCanhBao);
}

// Muc dich: in bang mat hang ton thap.
void quetCanhBaoTonThap(const CayMatHang& cay) {
    cout << "\n================ CANH BAO MAT HANG TON KHO THAP ================\n";
    cout << left 
         << setw(12) << "Ma Hang"
         << setw(25) << "Ten Hang"
         << setw(15) << "Ton Hien Tai"
         << setw(15) << "Muc Toi Thieu"
         << setw(12) << "Thieu Hut"
         << "Nen nhap them" << "\n";
    cout << "-----------------------------------------------------------------\n";

    bool coCanhBao = false;
    duyetCayCanhBaoTon(cay.goc, coCanhBao);

    if (!coCanhBao) {
        cout << ">> Tat ca mat hang deu dam bao muc ton an toan.\n";
    } else {
        cout << "(Nen nhap them = so luong de ton dat gap doi muc toi thieu)\n";
    }
    cout << "=================================================================\n";
}