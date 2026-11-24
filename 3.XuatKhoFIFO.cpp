/* 3.XuatKhoFIFO.cpp - Chuc nang 2: Xuat kho FIFO bang queue cac lo
#include "3.XuatKhoFIFO.h"

void khoiTaoHangDoi(HangDoiLo& q) {
    // TODO: front = rear = nullptr, soLo = 0
}

bool hangDoiRong(const HangDoiLo& q) {
    // TODO
    return false;
}

void nhapLoVaoHangDoi(HangDoiLo& q, const LoHang& lo) {
    // TODO: enqueue o cuoi hang doi
}

LoHang* xemLoXuatTruoc(HangDoiLo& q) {
    // TODO: peek lo o dau hang, nullptr neu rong
    return nullptr;
}

bool boLoKhoiHangDoi(HangDoiLo& q, LoHang& lo) {
    // TODO: dequeue, tra lo ra qua tham so lo
    return false;
}

int xuatKhoFIFO(HangDoiLo& q, int soLuongCanXuat) {
    // TODO: xuat tu lo dau hang, het lo thi lay ra khoi hang doi, tra ve so luong thuc te xuat duoc
    return 0;
}

int tongTonHangDoi(const HangDoiLo& q) {
    // TODO: cong soLuong cac lo trong hang doi
    return 0;
}

void inHangDoi(const HangDoiLo& q) {
    // TODO
}

void giaiPhongHangDoi(HangDoiLo& q) {
    // TODO
}*/

#include "3.XuatKhoFIFO.h"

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

    // Sao chep thong tin lo hang ra bien lo
    lo = tam->data;

    // Di chuyen front sang node tiep theo
    q.front = q.front->next;

    // Neu hang doi khong con node nao
    // thi rear cung phai tro ve nullptr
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

    while (soLuongDaXuat < soLuongCanXuat
           && !hangDoiRong(q)) {

        LoHang* lo = xemLoXuatTruoc(q);

        // Du lieu lo hang phai co so luong duong
        if (lo->soLuong <= 0) {
            break;
        }

        int soLuongConCanXuat =
            soLuongCanXuat - soLuongDaXuat;

        // Truong hop xuat het lo hang dau tien
        if (lo->soLuong <= soLuongConCanXuat) {

            soLuongDaXuat += lo->soLuong;

            // Lo da het hang, dua ra khoi hang doi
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
        tong += p->data.soLuong;
        p = p->next;
    }

    return tong;
}

// 8. In danh sach cac lo hang trong hang doi
void inHangDoi(const HangDoiLo& q) {
    cout << "\n========== HANG DOI FIFO ==========\n";

    if (hangDoiRong(q)) {
        cout << "Hang doi dang rong!\n";
        return;
    }

    NodeLo* p = q.front;
    int stt = 1;

    while (p != nullptr) {
        cout << "\nLo hang thu " << stt << ":\n";

        cout << "Ma lo: "
             << p->data.maLo << "\n";

        cout << "Ma hang: "
             << p->data.maHang << "\n";

        cout << "So luong: "
             << p->data.soLuong << "\n";

        cout << "Ngay nhap: "
             << p->data.ngayNhap.date << "/"
             << p->data.ngayNhap.month << "/"
             << p->data.ngayNhap.year << "\n";

        cout << "Han su dung: "
             << p->data.hanSuDung.date << "/"
             << p->data.hanSuDung.month << "/"
             << p->data.hanSuDung.year << "\n";

        p = p->next;
        stt++;
    }

    cout << "\nTong so lo: " << q.soLo << "\n";
    cout << "Tong ton kho: "
         << tongTonHangDoi(q) << "\n";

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
