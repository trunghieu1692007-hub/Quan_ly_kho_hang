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

// 10. Xuat kho theo nguyen tac FEFO
// Lo co han su dung som nhat se duoc uu tien xuat truoc

static bool hanSuDungSomHon(const LoHang& a, const LoHang& b) {
    bool aCoHan = (a.hanSuDung.date > 0 &&
                   a.hanSuDung.month > 0 &&
                   a.hanSuDung.year > 0);

    bool bCoHan = (b.hanSuDung.date > 0 &&
                   b.hanSuDung.month > 0 &&
                   b.hanSuDung.year > 0);

    // Lo co han su dung duoc uu tien hon lo khong co han
    if (aCoHan != bCoHan)
        return aCoHan;

    // Neu ca hai deu khong co han su dung
    // thi giu thu tu xuat hien trong hang doi
    if (!aCoHan)
        return false;

    if (a.hanSuDung.year != b.hanSuDung.year)
        return a.hanSuDung.year < b.hanSuDung.year;

    if (a.hanSuDung.month != b.hanSuDung.month)
        return a.hanSuDung.month < b.hanSuDung.month;

    return a.hanSuDung.date < b.hanSuDung.date;
}

int xuatKhoFEFO(HangDoiLo& q, int soLuongCanXuat) {
    if (soLuongCanXuat <= 0)
        return 0;

    int soLuongDaXuat = 0;

    while (soLuongDaXuat < soLuongCanXuat && !hangDoiRong(q)) {
        NodeLo* truoc = nullptr;
        NodeLo* hienTai = q.front;

        NodeLo* loDuocChon = nullptr;
        NodeLo* truocLoDuocChon = nullptr;

        // Tim lo co han su dung som nhat
        while (hienTai != nullptr) {
            if (hienTai->data.soLuong > 0) {
                if (loDuocChon == nullptr ||
                    hanSuDungSomHon(hienTai->data, loDuocChon->data)) {

                    loDuocChon = hienTai;
                    truocLoDuocChon = truoc;
                }
            }

            truoc = hienTai;
            hienTai = hienTai->next;
        }

        // Khong con lo nao co so luong hop le
        if (loDuocChon == nullptr)
            break;

        int soLuongConCanXuat = soLuongCanXuat - soLuongDaXuat;

        // Xuat het lo duoc chon
        if (loDuocChon->data.soLuong <= soLuongConCanXuat) {
            soLuongDaXuat += loDuocChon->data.soLuong;

            // Xoa nut duoc chon khoi hang doi
            if (truocLoDuocChon == nullptr) {
                q.front = loDuocChon->next;
            }
            else {
                truocLoDuocChon->next = loDuocChon->next;
            }

            // Cap nhat rear neu xoa nut cuoi
            if (q.rear == loDuocChon) {
                q.rear = truocLoDuocChon;
            }

            delete loDuocChon;
            q.soLo--;
        }
        // Chi xuat mot phan lo
        else {
            loDuocChon->data.soLuong -= soLuongConCanXuat;
            soLuongDaXuat += soLuongConCanXuat;
        }
    }

    return soLuongDaXuat;
}