#include "7.SapXepTimKiem.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

void sapXepTheoMa(MatHang a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i].maHang > a[j].maHang) {
                swap(a[i], a[j]);
            }
        }
    }
}

void sapXepTheoTen(MatHang a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i].tenHang > a[j].tenHang) {
                swap(a[i], a[j]);
            }
        }
    }
}

void sapXepTheoTon(MatHang a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i].soLuongTon < a[j].soLuongTon) {
                swap(a[i], a[j]);
            }
        }
    }
}

void sapXepTheoDonGia(MatHang a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i].donGia < a[j].donGia) {
                swap(a[i], a[j]);
            }
        }
    }
}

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

int timTheoTen(const MatHang a[], int n, const string& tenHang) {
    for (int i = 0; i < n; i++) {
        if (a[i].tenHang == tenHang) {
            return i;
        }
    }
    return -1;
}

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
