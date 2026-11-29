#include "3.XuatKhoFIFO.h"
#include <iostream>

// 1. Khoi tao hang doi
void khoiTaoHangDoi(HangDoiLo& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.soLo = 0;
}

// 2. Kiem tra hang doi rong
bool hangDoiRong(const HangDoiLo& q) {
    return q.front == nullptr;
}

// 3. Them lo hang vao cuoi hang doi (enqueue)
void nhapLoVaoHangDoi(HangDoiLo& q, const LoHang& lo) {
    // Chan du lieu khong hop le truoc khi cap phat bo nho
    if (lo.maLo.empty() || lo.maHang.empty() || lo.soLuong <= 0) {
        cout << "Loi: Thong tin lo hang khong hop le (ma rong hoac so luong <= 0)!\n";
        return;
    }

    // Dam bao cac lo trong cung mot hang doi thuoc cung mot mat hang
    if (!hangDoiRong(q) && q.front->data.maHang != lo.maHang) {
        cout << "Loi: Lo " << lo.maLo << " (ma hang " << lo.maHang
             << ") khong cung mat hang voi hang doi (" << q.front->data.maHang << ")!\n";
        return;
    }

    // Kiem tra chong trung ma lo trong hang doi
    NodeLo* p = q.front;
    while (p != nullptr) {
        if (p->data.maLo == lo.maLo) {
            cout << "Loi: Ma lo " << lo.maLo << " da ton tai trong hang doi!\n";
            return;
        }
        p = p->next;
    }

    NodeLo* nutMoi = new NodeLo;
    nutMoi->data = lo;
    nutMoi->next = nullptr;

    if (hangDoiRong(q)) {
        q.front = nutMoi;
        q.rear = nutMoi;
    } else {
        q.rear->next = nutMoi;
        q.rear = nutMoi;
    }

    q.soLo++;
}

// 4. Xem lo hang o dau hang doi (peek)
LoHang* xemLoXuatTruoc(HangDoiLo& q) {
    if (hangDoiRong(q)) {
        return nullptr;
    }

    return &(q.front->data);
}

// 5. Lay lo hang dau tien ra khoi hang doi (dequeue)
bool boLoKhoiHangDoi(HangDoiLo& q, LoHang& lo) {
    if (hangDoiRong(q)) {
        return false;
    }

    NodeLo* tam = q.front;
    lo = tam->data;

    q.front = q.front->next;
    if (q.front == nullptr) {
        q.rear = nullptr;
    }

    delete tam;

    if (q.soLo > 0) {
        q.soLo--;
    }

    return true;
}

// 6. Xuat kho theo nguyen tac FIFO
int xuatKhoFIFO(HangDoiLo& q, int soLuongCanXuat) {
    if (soLuongCanXuat <= 0) {
        return 0;
    }

    int soLuongDaXuat = 0;

    while (soLuongDaXuat < soLuongCanXuat && !hangDoiRong(q)) {
        LoHang* lo = xemLoXuatTruoc(q);

        // Neu gap lo co so luong <= 0 thi don bo de khong lam ket hang doi
        if (lo->soLuong <= 0) {
            LoHang loRong;
            boLoKhoiHangDoi(q, loRong);
            continue;
        }

        int soLuongConCanXuat = soLuongCanXuat - soLuongDaXuat;

        // Truong hop xuat het lo hang dau tien
        if (lo->soLuong <= soLuongConCanXuat) {
            soLuongDaXuat += lo->soLuong;

            LoHang loDaLay;
            boLoKhoiHangDoi(q, loDaLay);
        }
        // Truong hop chi xuat mot phan lo hang
        else {
            lo->soLuong -= soLuongConCanXuat;
            soLuongDaXuat += soLuongConCanXuat;
        }
    }

    return soLuongDaXuat;
}

// 7. Tinh tong so luong hang con ton trong hang doi
int tongTonHangDoi(const HangDoiLo& q) {
    int tong = 0;
    NodeLo* p = q.front;

    while (p != nullptr) {
        if (p->data.soLuong > 0) {
            tong += p->data.soLuong;
        }
        p = p->next;
    }

    return tong;
}

// 8. In danh sach cac lo hang trong hang doi
void inHangDoi(const HangDoiLo& q) {
    cout << "\n========== HANG DOI FIFO ==========\n";

    if (hangDoiRong(q)) {
        cout << "Hang doi dang rong!\n";
        cout << "===================================\n";
        return;
    }

    NodeLo* p = q.front;
    int stt = 1;

    while (p != nullptr) {
        cout << "\nLo hang thu " << stt << ":\n";
        cout << "  Ma lo:       " << p->data.maLo << "\n";
        cout << "  Ma hang:     " << p->data.maHang << "\n";
        cout << "  So luong:    " << p->data.soLuong << "\n";
        cout << "  Ngay nhap:   "
             << p->data.ngayNhap.date << "/"
             << p->data.ngayNhap.month << "/"
             << p->data.ngayNhap.year << "\n";
        cout << "  Han su dung: "
             << p->data.hanSuDung.date << "/"
             << p->data.hanSuDung.month << "/"
             << p->data.hanSuDung.year << "\n";

        p = p->next;
        stt++;
    }

    cout << "\nTong so lo:   " << q.soLo << "\n";
    cout << "Tong ton kho: " << tongTonHangDoi(q) << "\n";
    cout << "===================================\n";
}

// 9. Giai phong toan bo hang doi
void giaiPhongHangDoi(HangDoiLo& q) {
    NodeLo* p = q.front;

    while (p != nullptr) {
        NodeLo* tam = p;
        p = p->next;
        delete tam;
    }

    q.front = nullptr;
    q.rear = nullptr;
    q.soLo = 0;
}