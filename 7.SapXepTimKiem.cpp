// 7.SapXepTimKiem.cpp - Chuc nang 6: Sap xep va tim kiem ton kho
// - Sap xep nhanh (Quick Sort, sach muc 5.4)
// - Tim kiem nhi phan (muc 6.1.2)
// - Tim tuan tu (muc 6.1.1)
#include "7.SapXepTimKiem.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Muc dich: hoan doi hai mat hang (tu viet, khong dung std::swap).
static void hoanDoi(MatHang& a, MatHang& b) {
    MatHang tam = a;
    a = b;
    b = tam;
}

// Muc dich: quick sort doan [left, right] tang dan theo ma.
static void quickSortMa(MatHang a[], int left, int right) {
    int i = left, j = right;
    string pivot = a[left + (right - left) / 2].maHang;
    while (i <= j) {
        while (a[i].maHang < pivot) i++;
        while (a[j].maHang > pivot) j--;
        if (i <= j) {
            hoanDoi(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortMa(a, left, j);
    if (i < right) quickSortMa(a, i, right);
}

// Muc dich: sap tang dan theo ma.
void sapXepTheoMa(MatHang a[], int n) {
    if (n > 1) {
        quickSortMa(a, 0, n - 1);
    }
}

// Muc dich: quick sort tang dan theo ten.
static void quickSortTen(MatHang a[], int left, int right) {
    int i = left, j = right;
    string pivot = a[left + (right - left) / 2].tenHang;
    while (i <= j) {
        while (a[i].tenHang < pivot) i++;
        while (a[j].tenHang > pivot) j--;
        if (i <= j) {
            hoanDoi(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortTen(a, left, j);
    if (i < right) quickSortTen(a, i, right);
}

// Muc dich: sap A-Z theo ten.
void sapXepTheoTen(MatHang a[], int n) {
    if (n > 1) {
        quickSortTen(a, 0, n - 1);
    }
}

// Muc dich: quick sort giam dan theo ton.
static void quickSortTon(MatHang a[], int left, int right) {
    int i = left, j = right;
    int pivot = a[left + (right - left) / 2].soLuongTon;
    while (i <= j) {
        while (a[i].soLuongTon > pivot) i++;
        while (a[j].soLuongTon < pivot) j--;
        if (i <= j) {
            hoanDoi(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortTon(a, left, j);
    if (i < right) quickSortTon(a, i, right);
}

// Muc dich: sap giam dan theo ton.
void sapXepTheoTon(MatHang a[], int n) {
    if (n > 1) {
        quickSortTon(a, 0, n - 1);
    }
}

// Muc dich: quick sort giam dan theo don gia.
static void quickSortDonGia(MatHang a[], int left, int right) {
    int i = left, j = right;
    long long pivot = a[left + (right - left) / 2].donGia;
    while (i <= j) {
        while (a[i].donGia > pivot) i++;
        while (a[j].donGia < pivot) j--;
        if (i <= j) {
            hoanDoi(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortDonGia(a, left, j);
    if (i < right) quickSortDonGia(a, i, right);
}

// Muc dich: sap giam dan theo don gia.
void sapXepTheoDonGia(MatHang a[], int n) {
    if (n > 1) {
        quickSortDonGia(a, 0, n - 1);
    }
}

// Muc dich: tim nhi phan theo ma tren mang DA sap tang dan. Ra: chi so hoac -1.
int timNhiPhanTheoMa(const MatHang a[], int n, const string& maHang) {
    int left = 0;
    int right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (a[mid].maHang == maHang) {
            return mid;
        }
        if (a[mid].maHang < maHang) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

// Muc dich: tim tuan tu theo ten (khop chinh xac). Ra: chi so dau tien hoac -1.
int timTheoTen(const MatHang a[], int n, const string& tenHang) {
    for (int i = 0; i < n; i++) {
        if (a[i].tenHang == tenHang) {
            return i;
        }
    }
    return -1;
}

// Muc dich: in bang mat hang.
void inMangMatHang(const MatHang a[], int n) {
    if (n <= 0) {
        cout << ">> Danh sach mat hang trong!\n";
        return;
    }
    cout << "\n======================================== DANH SACH MAT HANG ========================================\n";
    cout << left 
         << setw(10) << "Ma Hang"
         << setw(25) << "Ten Hang"
         << setw(10) << "DVT"
         << setw(15) << "Don Gia"
         << setw(15) << "Ton Toi Thieu"
         << setw(15) << "So Luong Ton"
         << setw(10) << "Co HSD" << "\n";
    cout << "----------------------------------------------------------------------------------------------------\n";
    for (int i = 0; i < n; i++) {
        cout << left
             << setw(10) << a[i].maHang
             << setw(25) << a[i].tenHang
             << setw(10) << a[i].donViTinh
             << setw(15) << a[i].donGia
             << setw(15) << a[i].mucTonToiThieu
             << setw(15) << a[i].soLuongTon
             << setw(10) << (a[i].coHanSuDung ? "Co" : "Khong") << "\n";
    }
    cout << "====================================================================================================\n";
}
