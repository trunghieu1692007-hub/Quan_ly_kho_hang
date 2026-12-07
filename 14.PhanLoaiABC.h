// PhanLoaiABC.h - Chuc nang 10: Phan loai ABC theo gia tri ton kho (quy tac 80/15/5)
#pragma once
#include "1.CauTruc.h"

struct MucABC {
    MatHang mh;
    long long giaTri;     // soLuongTon * donGia
    double tiLeCongDon;   // % gia tri cong don tinh den mat hang nay
    char nhom;            // 'A', 'B' hoac 'C'
};

// Sap xep tron giam dan theo giaTri
void mergeSortTheoGiaTri(MucABC a[], int n);

// Tinh gia tri, sap xep, cong don va gan nhom.
// Nhom A: cong don <= 80%, B: <= 95%, C: phan con lai.
// Tra ve tong gia tri ton kho.
long long phanLoaiABC(const MatHang ds[], int n, MucABC kq[]);

void inBangABC(const MucABC kq[], int n, long long tongGiaTri);
