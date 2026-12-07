// 4.XepChong.cpp - Chuc nang 3: Xep chong pallet (LIFO) bang ngan xep cai bang DSLK (sach muc 3.4.3)
// Vi sao chon stack: pallet xep chong len nhau thi chi lay duoc pallet tren cung,
// pallet dat vao sau cung duoc lay ra truoc (Last In First Out).
// Moi o [day][ke] cua kho la mot chong; so tang toi da = so tang cua ke.
#include "4.XepChong.h"
#include <iostream>
using namespace std;

// Muc dich: tao chong rong. Vao: st, soTangToiDa. Ra: khong.
void khoiTaoChong(ChongPallet& st, int soTangToiDa) {
    st.top = nullptr;
    st.soPallet = 0;
    st.soTangToiDa = (soTangToiDa > 0) ? soTangToiDa : 0;
}

// Muc dich: kiem tra chong rong.
bool chongRong(const ChongPallet& st) {
    return st.top == nullptr;
}

// Muc dich: kiem tra chong da du so tang.
bool chongDay(const ChongPallet& st) {
    return st.soPallet >= st.soTangToiDa;                                   
}

// Muc dich: dat pallet len dinh chong (push). Tang cua pallet = so pallet dang co
// (tinh tu 0, khop voi chi so tang cua SoDoKho).
// Vao: st, p. Ra: false neu chong day.
bool xepLenChong(ChongPallet& st, const Pallet& p) {
    if (chongDay(st)) {
        return false;
    }

    NodePallet* nodeMoi = new NodePallet;
    nodeMoi->data = p;
    nodeMoi->data.tang = st.soPallet;      // tang tinh tu 0
    nodeMoi->next = st.top;

    st.top = nodeMoi;
    st.soPallet++;
    return true;
}

// Muc dich: lay pallet tren dinh (pop). Vao: st. Ra: true + pallet qua tham so; false neu rong.
bool layRaKhoiChong(ChongPallet& st, Pallet& p) {
    if (chongRong(st)) {
        return false;
    }

    NodePallet* temp = st.top;
    p = temp->data;
    st.top = temp->next;

    delete temp;
    st.soPallet--;
    return true;
}

// Muc dich: xem pallet tren dinh (peek). Ra: con tro, nullptr neu rong.
Pallet* xemDinhChong(ChongPallet& st) {
    if (chongRong(st)) {
        return nullptr;
    }
    return &(st.top->data);
}

// Muc dich: in chong tu dinh xuong day.
void inChong(const ChongPallet& st) {
    if (chongRong(st)) {
        cout << "Chong pallet dang rong!\n";
        return;
    }

    cout << "=== CHONG PALLET (" << st.soPallet << "/" << st.soTangToiDa << " tang) ===\n";
    NodePallet* cur = st.top;
    while (cur != nullptr) {
        const Pallet& p = cur->data;
        cout << "Tang " << p.tang + 1
             << " | Ma pallet: " << p.maPallet
             << " | Ma lo: " << p.maLo
             << " | Kho: " << p.maKho
             << " | SL: " << p.soLuong
             << " | Trong luong: " << p.trongLuong
             << " | Vi tri: Day " << p.day + 1 << " - Ke " << p.ke + 1 << "\n";
        cur = cur->next;
    }
}

// Muc dich: giai phong moi node.
void giaiPhongChong(ChongPallet& st) {
    while (st.top != nullptr) {
        NodePallet* temp = st.top;
        st.top = st.top->next;
        delete temp;
    }
    st.soPallet = 0;
}