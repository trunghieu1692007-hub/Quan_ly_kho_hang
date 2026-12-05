#include "8.LichSu.h"
#include <iostream>
#include <string>
using namespace std;

static const char* tenLoai(loaiPhieu l){
    if (l == NHAP) return "Nhap";
    if (l == XUAT) return "Xuat";
    return "Dieu chuyen";
}

void khoiTaoLichSu(DanhSachLichSu& ds) {
    ds.head = nullptr;
    ds.tail = nullptr;
    ds.soPhieu = 0;
}

NodePhieu* themPhieu(DanhSachLichSu& ds, const PhieuNhapXuat& p) {
    NodePhieu* nodeMoi = new NodePhieu;
    nodeMoi->data = p;
    nodeMoi->next = nullptr;

    if (ds.head == nullptr) {
        ds.head = nodeMoi;
        ds.tail = nodeMoi;
    } else {
        ds.tail->next = nodeMoi;
        ds.tail = nodeMoi;
    }

    ds.soPhieu++;
    return nodeMoi;
}

NodePhieu* timPhieu(DanhSachLichSu& ds, const string& maPhieu) {
    NodePhieu* cur = ds.head;
    while (cur != nullptr) {
        if (cur->data.maPhieu == maPhieu) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

void inLichSu(const DanhSachLichSu& ds) {
    if (ds.head == nullptr) {
        cout << "Lich su phieu dang rong!\n";
        return;
    }

    cout << "=== LICH SU PHIEU NHAP XUAT (" << ds.soPhieu << " phieu) ===\n";
    NodePhieu* cur = ds.head;
    int stt = 1;
    while (cur != nullptr) {
        const PhieuNhapXuat& p = cur->data;
        cout << stt++ << ". Ma phieu: " << p.maPhieu
             << " | Loai: " << tenLoai(p.loaiPhieu)
             << " | Ma lo: " << p.maLo
             << " | Kho: " << p.maKho;
        if (!p.maKhoDich.empty()) {
            cout << " -> " << p.maKhoDich;
        }
        cout << " | SL: " << p.soLuong
             << " | Ngay: " << p.ngayLap.date << "/" << p.ngayLap.month << "/" << p.ngayLap.year
             << " | Trang thai: " << (p.daHoanTac ? "Da hoan tac" : "Hieu luc") << "\n";
        cur = cur->next;
    }
}

void giaiPhongLichSu(DanhSachLichSu& ds) {
    while (ds.head != nullptr) {
        NodePhieu* temp = ds.head;
        ds.head = ds.head->next;
        delete temp;
    }
    ds.tail = nullptr;
    ds.soPhieu = 0;
}

void khoiTaoStackHoanTac(StackHoanTac& st) {
    st.top = nullptr;
}

bool stackHoanTacRong(const StackHoanTac& st) {
    return st.top == nullptr;
}

void dayPhieuHoanTac(StackHoanTac& st, NodePhieu* phieu) {
    if (phieu == nullptr || phieu->data.daHoanTac) {
        return;
    }

    NodeHoanTac* nodeMoi = new NodeHoanTac;
    nodeMoi->phieu = phieu;
    nodeMoi->next = st.top;
    st.top = nodeMoi;
}

NodePhieu* xemPhieuHoanTac(const StackHoanTac& st) {
    if (stackHoanTacRong(st)) {
        return nullptr;
    }
    return st.top->phieu;
}

NodePhieu* layPhieuHoanTac(StackHoanTac& st) {
    if (stackHoanTacRong(st)) {
        return nullptr;
    }

    NodeHoanTac* temp = st.top;
    NodePhieu* phieu = temp->phieu;
    st.top = temp->next;
    delete temp;
    return phieu;
}

void giaiPhongStackHoanTac(StackHoanTac& st) {
    while (st.top != nullptr) {
        NodeHoanTac* temp = st.top;
        st.top = st.top->next;
        delete temp;
    }
}

NodePhieu* hoanTacPhieuGanNhat(StackHoanTac& st) {
    while (!stackHoanTacRong(st)) {
        NodePhieu* phieu = layPhieuHoanTac(st);
        if (phieu != nullptr && !phieu->data.daHoanTac) {
            phieu->data.daHoanTac = true;
            return phieu;
        }
    }
    return nullptr;
}
