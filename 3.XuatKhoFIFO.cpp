#include "3.XuatKhoFIFO.h"
#include <iostream>
using namespace std;

// 3.XuatKhoFIFO.cpp - Chuc nang 2: Xuat kho FIFO bang hang doi (queue) cai bang DSLK (sach muc 3.5.3)
// Vi sao chon queue: hang nhap truoc phai xuat truoc (First In First Out), dung y nghia cua hang doi.

// Muc dich: tao hang doi rong. Vao: q. Ra: khong.
void khoiTaoHangDoi(HangDoiLo& q) {
    q.front = nullptr;
    q.rear = nullptr;
    q.soLo = 0;
}

// Muc dich: kiem tra hang doi rong. Vao: q. Ra: true neu rong.
bool hangDoiRong(const HangDoiLo& q) {
    return q.front == nullptr;
}

// Muc dich: them lo vao CUOI hang doi (enqueue).
// Vao: q, lo. Ra: khong (in loi neu lo khong hop le hoac trung ma).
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

// Muc dich: xem lo o dau hang (peek). Vao: q. Ra: con tro lo, nullptr neu rong.
LoHang* xemLoXuatTruoc(HangDoiLo& q) {
    if (hangDoiRong(q)) {
        return nullptr;
    }

    return &(q.front->data);
}

// Muc dich: lay lo dau hang ra (dequeue). Vao: q. Ra: true + lo qua tham so; false neu rong.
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

// Muc dich: xuat soLuongCanXuat theo FIFO: lay tu lo dau hang, het lo thi dequeue sang lo sau.
// Vao: q, soLuongCanXuat. Ra: so luong thuc te xuat duoc.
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

// Muc dich: tong so luong con trong hang doi. Vao: q. Ra: tong.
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

// Muc dich: in cac lo tu dau den cuoi hang. Vao: q. Ra: khong.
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
        cout << "  Han su dung: ";
        if (p->data.hanSuDung.year == 0) cout << "Khong co\n";
        else cout << p->data.hanSuDung.date << "/"
                  << p->data.hanSuDung.month << "/"
                  << p->data.hanSuDung.year << "\n";

        p = p->next;
        stt++;
    }

    cout << "\nTong so lo:   " << q.soLo << "\n";
    cout << "Tong ton kho: " << tongTonHangDoi(q) << "\n";
    cout << "===================================\n";
}

// Muc dich: giai phong moi node. Vao: q. Ra: khong.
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

// Muc dich: tra lai so luong cua mot lo ve DAU hang (dung khi hoan tac phieu XUAT).
// Vi hoan tac theo thu tu nguoc (stack), lo duoc tra lai luon la lo xuat ra sau cung,
// nen dat no o dau hang se khoi phuc dung thu tu FIFO ban dau.
// Vao: q, lo (soLuong = so can tra). Ra: khong.
void traLoVeDauHangDoi(HangDoiLo& q, const LoHang& lo) {
    if (lo.soLuong <= 0) return;
    if (!hangDoiRong(q) && q.front->data.maLo == lo.maLo) {
        q.front->data.soLuong += lo.soLuong;    // lo dang xuat do dang -> cong lai
        return;
    }
    NodeLo* nutMoi = new NodeLo;                // lo da bi lay het -> chen lai vao dau
    nutMoi->data = lo;
    nutMoi->next = q.front;
    q.front = nutMoi;
    if (q.rear == nullptr) q.rear = nutMoi;
    q.soLo++;
}

// Muc dich: tim lo theo ma. Vao: q, maLo. Ra: con tro lo hoac nullptr.
LoHang* timLoTheoMa(HangDoiLo& q, const string& maLo) {
    for (NodeLo* p = q.front; p != nullptr; p = p->next)
        if (p->data.maLo == maLo) return &p->data;
    return nullptr;
}

// Muc dich: go lo co maLo khoi hang doi (dung khi hoan tac phieu NHAP).
// Vao: q, maLo. Ra: true + lo qua tham so; false neu khong co.
bool goLoTheoMa(HangDoiLo& q, const string& maLo, LoHang& lo) {
    NodeLo* truoc = nullptr;
    NodeLo* p = q.front;
    while (p != nullptr && p->data.maLo != maLo) {
        truoc = p;
        p = p->next;
    }
    if (p == nullptr) return false;
    lo = p->data;
    if (truoc == nullptr) q.front = p->next;    // go node dau
    else truoc->next = p->next;
    if (p == q.rear) q.rear = truoc;            // go node cuoi
    delete p;
    q.soLo--;
    return true;
}

// ============================================================
// ----- Nang cap: xuat thu -----
// ============================================================

// Muc dich: duyet hang doi tu dau, tinh truoc lo nao bi lay bao nhieu, chi in ra, khong dequeue.
// Vao: q, soLuong. Ra: so luong co the xuat; soLoDung qua tham so.
int xuatThuFIFO(const HangDoiLo& q, int soLuong, int& soLoDung) {
    soLoDung = 0;
    int conCan = soLuong;
    cout << "Du kien lay (theo thu tu nhap truoc - xuat truoc):\n";
    for (NodeLo* p = q.front; p != nullptr && conCan > 0; p = p->next) {
        int lay = (p->data.soLuong < conCan) ? p->data.soLuong : conCan;
        conCan -= lay;
        soLoDung++;
        cout << "  " << soLoDung << ". Lo " << p->data.maLo << ": lay " << lay << "/" << p->data.soLuong;
        if (lay == p->data.soLuong) cout << " (het lo)";
        if (p->data.hanSuDung.year != 0)
            cout << "  HSD " << p->data.hanSuDung.date << "/" << p->data.hanSuDung.month << "/" << p->data.hanSuDung.year;
        cout << "\n";
    }
    if (conCan > 0) cout << "  Thieu " << conCan << " so voi yeu cau!\n";
    return soLuong - conCan;
}
