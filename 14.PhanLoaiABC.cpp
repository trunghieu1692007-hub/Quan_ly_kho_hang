// PhanLoaiABC.cpp - Phan loai ABC theo gia tri ton kho
#include "14.PhanLoaiABC.h"
#include <iomanip>

static void tronHaiDoan(MucABC a[], MucABC tam[], int trai, int giua, int phai) {
    int i = trai, j = giua + 1, k = trai;
    while (i <= giua && j <= phai) {
        if (a[i].giaTri >= a[j].giaTri) tam[k++] = a[i++];   // giam dan, on dinh
        else tam[k++] = a[j++];
    }
    while (i <= giua) tam[k++] = a[i++];
    while (j <= phai) tam[k++] = a[j++];
    for (k = trai; k <= phai; ++k) a[k] = tam[k];
}

static void mergeSortDeQuy(MucABC a[], MucABC tam[], int trai, int phai) {
    if (trai >= phai) return;
    int giua = trai + (phai - trai) / 2;
    mergeSortDeQuy(a, tam, trai, giua);
    mergeSortDeQuy(a, tam, giua + 1, phai);
    tronHaiDoan(a, tam, trai, giua, phai);
}

void mergeSortTheoGiaTri(MucABC a[], int n) {
    if (n < 2) return;
    MucABC* tam = new MucABC[n];
    mergeSortDeQuy(a, tam, 0, n - 1);
    delete[] tam;
}

long long phanLoaiABC(const MatHang ds[], int n, MucABC kq[]) {
    long long tong = 0;
    for (int i = 0; i < n; ++i) {
        kq[i].mh = ds[i];
        kq[i].giaTri = (long long)ds[i].soLuongTon * ds[i].donGia;
        tong += kq[i].giaTri;
    }
    mergeSortTheoGiaTri(kq, n);

    long long congDon = 0;
    for (int i = 0; i < n; ++i) {
        congDon += kq[i].giaTri;
        kq[i].tiLeCongDon = (tong > 0) ? congDon * 100.0 / tong : 100.0;
        // mat hang dau tien luon la A (ke ca khi mot minh no vuot 80%)
        if (i == 0 || kq[i].tiLeCongDon <= 80.0) kq[i].nhom = 'A';
        else if (kq[i].tiLeCongDon <= 95.0) kq[i].nhom = 'B';
        else kq[i].nhom = 'C';
        if (kq[i].giaTri == 0) kq[i].nhom = 'C';    // het hang thi khong can kiem ky
    }
    return tong;
}

void inBangABC(const MucABC kq[], int n, long long tongGiaTri) {
    if (n <= 0) { cout << ">> Chua co mat hang nao!\n"; return; }
    int dem[3] = {0, 0, 0};
    long long giaTriNhom[3] = {0, 0, 0};
    cout << "\n" << string(34, '=') << " PHAN LOAI ABC " << string(33, '=') << "\n";
    cout << left << setw(6) << "Nhom" << setw(10) << "Ma" << setw(30) << "Ten hang"
         << right << setw(8) << "Ton" << setw(16) << "Gia tri ton" << setw(12) << "Cong don %" << "\n";
    for (int i = 0; i < n; ++i) {
        cout << left << setw(6) << kq[i].nhom << setw(10) << kq[i].mh.maHang
             << setw(30) << kq[i].mh.tenHang.substr(0, 29)
             << right << setw(8) << kq[i].mh.soLuongTon << setw(16) << kq[i].giaTri
             << setw(11) << fixed << setprecision(1) << kq[i].tiLeCongDon << "%\n";
        dem[kq[i].nhom - 'A']++;
        giaTriNhom[kq[i].nhom - 'A'] += kq[i].giaTri;
    }
    cout << string(82, '-') << "\n";
    cout << "Tong gia tri ton kho: " << tongGiaTri << "\n";
    for (int g = 0; g < 3; ++g) {
        double tl = tongGiaTri > 0 ? giaTriNhom[g] * 100.0 / tongGiaTri : 0;
        cout << "Nhom " << char('A' + g) << ": " << dem[g] << " mat hang ("
             << fixed << setprecision(1) << (dem[g] * 100.0 / n) << "% so mat hang), "
             << tl << "% gia tri\n";
    }
    cout << "Goi y: A kiem ke hang tuan, B hang thang, C hang quy.\n";
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}
