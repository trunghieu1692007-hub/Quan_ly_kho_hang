#include "6.CanhBao.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

static long long doiNgayThanhSo(const ngay& d) {
    int y = d.year;
    int m = d.month;
    if (m <= 2) {
        y--;
        m += 12;
    }
    return 365LL * y + y / 4 - y / 100 + y / 400 + (153 * (m + 1)) / 5 + d.date;
}

int soNgayDenHan(const ngay& homNay, const ngay& han) {
    return (int)(doiNgayThanhSo(han) - doiNgayThanhSo(homNay));
}

bool sapHetHan(const LoHang& lo, const ngay& homNay, int soNgayCanhBao) {
    if (lo.hanSuDung.year == 0) {
        return false;
    }
    int conLai = soNgayDenHan(homNay, lo.hanSuDung);
    return (conLai >= 0 && conLai <= soNgayCanhBao);
}

bool daHetHan(const LoHang& lo, const ngay& homNay) {
    if (lo.hanSuDung.year == 0) {
        return false;
    }
    return soNgayDenHan(homNay, lo.hanSuDung) < 0;
}

bool tonThap(const MatHang& mh) {
    return mh.soLuongTon < mh.mucTonToiThieu;
}

void quetCanhBaoHetHan(const HangDoiLo& q, const ngay& homNay, int soNgayCanhBao) {
    cout << "\n================ CANH BAO LO HANG SAP / DA HET HAN ================\n";
    cout << left 
         << setw(12) << "Ma Lo"
         << setw(12) << "Ma Hang"
         << setw(10) << "So Luong"
         << setw(15) << "Han Dung"
         << setw(20) << "Trang Thai" << "\n";
    cout << "--------------------------------------------------------------------\n";

    bool coCanhBao = false;
    NodeLo* p = q.front;

    while (p != nullptr) {
        const LoHang& lo = p->data;
        if (daHetHan(lo, homNay)) {
            coCanhBao = true;
            string strHan = to_string(lo.hanSuDung.date) + "/" + to_string(lo.hanSuDung.month) + "/" + to_string(lo.hanSuDung.year);
            cout << left 
                 << setw(12) << lo.maLo
                 << setw(12) << lo.maHang
                 << setw(10) << lo.soLuong
                 << setw(15) << strHan
                 << setw(20) << "[!] DA HET HAN" << "\n";
        } 
        else if (sapHetHan(lo, homNay, soNgayCanhBao)) {
            coCanhBao = true;
            int conLai = soNgayDenHan(homNay, lo.hanSuDung);
            string strHan = to_string(lo.hanSuDung.date) + "/" + to_string(lo.hanSuDung.month) + "/" + to_string(lo.hanSuDung.year);
            cout << left 
                 << setw(12) << lo.maLo
                 << setw(12) << lo.maHang
                 << setw(10) << lo.soLuong
                 << setw(15) << strHan
                 << setw(20) << "Con " + to_string(conLai) + " ngay" << "\n";
        }
        p = p->next;
    }

    if (!coCanhBao) {
        cout << ">> Khong co lo hang nao sap het han hoac da het han.\n";
    }
    cout << "====================================================================\n";
}

static void duyetCayCanhBaoTon(const NodeMatHang* goc, bool& coCanhBao) {
    if (goc == nullptr) return;

    duyetCayCanhBaoTon(goc->trai, coCanhBao);

    if (tonThap(goc->data)) {
        coCanhBao = true;
        int thieuHut = goc->data.mucTonToiThieu - goc->data.soLuongTon;
        cout << left 
             << setw(12) << goc->data.maHang
             << setw(25) << goc->data.tenHang
             << setw(15) << goc->data.soLuongTon
             << setw(15) << goc->data.mucTonToiThieu
             << setw(15) << thieuHut << "\n";
    }

    duyetCayCanhBaoTon(goc->phai, coCanhBao);
}

void quetCanhBaoTonThap(const CayMatHang& cay) {
    cout << "\n================ CANH BAO MAT HANG TON KHO THAP ================\n";
    cout << left 
         << setw(12) << "Ma Hang"
         << setw(25) << "Ten Hang"
         << setw(15) << "Ton Hien Tai"
         << setw(15) << "Muc Toi Thieu"
         << setw(15) << "Thieu Hut" << "\n";
    cout << "-----------------------------------------------------------------\n";

    bool coCanhBao = false;
    duyetCayCanhBaoTon(cay.goc, coCanhBao);

    if (!coCanhBao) {
        cout << ">> Tat ca mat hang deu dam bao muc ton an toan.\n";
    }
    cout << "=================================================================\n";
}
