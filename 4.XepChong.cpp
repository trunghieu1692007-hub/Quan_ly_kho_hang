#include "4.XepChong.h"
#include <iostream>
using namespace std;

void khoiTaoChong(ChongPallet& st, int soTangToiDa) {
    st.top = nullptr;
    st.soPallet = 0;
    st.soTangToiDa = (soTangToiDa > 0) ? soTangToiDa : 0;
}

bool chongRong(const ChongPallet& st) {
    return st.top == nullptr;
}

bool chongDay(const ChongPallet& st) {
    return st.soPallet >= st.soTangToiDa;                                   
}

bool xepLenChong(ChongPallet& st, const Pallet& p) {
    if (chongDay(st)) {
        return false;
    }

    NodePallet* nodeMoi = new NodePallet;
    nodeMoi->data = p;
    nodeMoi->data.tang = st.soPallet + 1;
    nodeMoi->next = st.top;

    st.top = nodeMoi;
    st.soPallet++;
    return true;
}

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

Pallet* xemDinhChong(ChongPallet& st) {
    if (chongRong(st)) {
        return nullptr;
    }
    return &(st.top->data);
}

void inChong(const ChongPallet& st) {
    if (chongRong(st)) {
        cout << "Chong pallet dang rong!\n";
        return;
    }

    cout << "=== CHONG PALLET (" << st.soPallet << "/" << st.soTangToiDa << " tang) ===\n";
    NodePallet* cur = st.top;
    while (cur != nullptr) {
        const Pallet& p = cur->data;
        cout << "Tang " << p.tang
             << " | Ma pallet: " << p.maPallet
             << " | Ma lo: " << p.maLo
             << " | Kho: " << p.maKho
             << " | SL: " << p.soLuong
             << " | Trong luong: " << p.trongLuong
             << " | Vi tri: Day " << p.day << " - Ke " << p.ke << "\n";
        cur = cur->next;
    }
}

void giaiPhongChong(ChongPallet& st) {
    while (st.top != nullptr) {
        NodePallet* temp = st.top;
        st.top = st.top->next;
        delete temp;
    }
    st.soPallet = 0;
}