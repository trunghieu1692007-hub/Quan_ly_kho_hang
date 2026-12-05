#include "7.SapXepTimKiem.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

static void quickSortMa(MatHang a[], int left, int right) {
    int i = left, j = right;
    string pivot = a[left + (right - left) / 2].maHang;
    while (i <= j) {
        while (a[i].maHang < pivot) i++;
        while (a[j].maHang > pivot) j--;
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortMa(a, left, j);
    if (i < right) quickSortMa(a, i, right);
}

void sapXepTheoMa(MatHang a[], int n) {
    if (n > 1) {
        quickSortMa(a, 0, n - 1);
    }
}

static void quickSortTen(MatHang a[], int left, int right) {
    int i = left, j = right;
    string pivot = a[left + (right - left) / 2].tenHang;
    while (i <= j) {
        while (a[i].tenHang < pivot) i++;
        while (a[j].tenHang > pivot) j--;
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortTen(a, left, j);
    if (i < right) quickSortTen(a, i, right);
}

void sapXepTheoTen(MatHang a[], int n) {
    if (n > 1) {
        quickSortTen(a, 0, n - 1);
    }
}

static void quickSortTon(MatHang a[], int left, int right) {
    int i = left, j = right;
    int pivot = a[left + (right - left) / 2].soLuongTon;
    while (i <= j) {
        while (a[i].soLuongTon > pivot) i++;
        while (a[j].soLuongTon < pivot) j--;
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortTon(a, left, j);
    if (i < right) quickSortTon(a, i, right);
}

void sapXepTheoTon(MatHang a[], int n) {
    if (n > 1) {
        quickSortTon(a, 0, n - 1);
    }
}

static void quickSortDonGia(MatHang a[], int left, int right) {
    int i = left, j = right;
    long long pivot = a[left + (right - left) / 2].donGia;
    while (i <= j) {
        while (a[i].donGia > pivot) i++;
        while (a[j].donGia < pivot) j--;
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSortDonGia(a, left, j);
    if (i < right) quickSortDonGia(a, i, right);
}

void sapXepTheoDonGia(MatHang a[], int n) {
    if (n > 1) {
        quickSortDonGia(a, 0, n - 1);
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
