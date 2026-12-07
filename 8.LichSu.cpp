// 8.LichSu.cpp - Chuc nang 7: Lich su nhap xuat (DSLK, muc 3.3) + hoan tac phieu (ngan xep, muc 3.4)
// - DSLK don co head + tail
// - Stack chua con tro toi phieu: phieu moi nhat o dinh, hoan tac theo thu tu nguoc (LIFO),
//   giong nut Undo. Stack chi giu con tro nen khong chep du lieu phieu.
#include "8.LichSu.h"
#include <iostream>
#include <string>
using namespace std;

// Muc dich: tao danh sach rong.
void khoiTaoLichSu(DanhSachLichSu& ds) {
    ds.head = nullptr;
    ds.tail = nullptr;
    ds.soPhieu = 0;
}

// Muc dich: them phieu vao cuoi danh sach. Ra: node vua them.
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

// Muc dich: tim phieu theo ma (tim tuan tu). Ra: node hoac nullptr.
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

// Muc dich: in toan bo lich su theo thu tu thoi gian.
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
             << " | Loai: " << p.loaiPhieu
             << " | Ma hang: " << p.maHang
             << " | Ma lo: " << p.maLo
             << " | Kho: " << p.maKho;
        if (!p.maKhoDich.empty()) {
            cout << " -> " << p.maKhoDich;
        }
        if (!p.maPallet.empty()) {
            cout << " | Pallet: " << p.maPallet;
        }
        cout << " | SL: " << p.soLuong
             << " | Ngay: " << p.ngayLap.date << "/" << p.ngayLap.month << "/" << p.ngayLap.year
             << " | Trang thai: " << (p.daHoanTac ? "Da hoan tac" : "Hieu luc") << "\n";
        cur = cur->next;
    }
}

// Muc dich: giai phong danh sach.
void giaiPhongLichSu(DanhSachLichSu& ds) {
    while (ds.head != nullptr) {
        NodePhieu* temp = ds.head;
        ds.head = ds.head->next;
        delete temp;
    }
    ds.tail = nullptr;
    ds.soPhieu = 0;
}

// Muc dich: tao stack rong.
void khoiTaoStackHoanTac(StackHoanTac& st) {
    st.top = nullptr;
}

// Muc dich: kiem tra stack rong.
bool stackHoanTacRong(const StackHoanTac& st) {
    return st.top == nullptr;
}

// Muc dich: day phieu len dinh stack (push).
void dayPhieuHoanTac(StackHoanTac& st, NodePhieu* phieu) {
    if (phieu == nullptr || phieu->data.daHoanTac) {
        return;
    }

    NodeHoanTac* nodeMoi = new NodeHoanTac;
    nodeMoi->phieu = phieu;
    nodeMoi->next = st.top;
    st.top = nodeMoi;
}

// Muc dich: xem phieu tren dinh (peek).
NodePhieu* xemPhieuHoanTac(const StackHoanTac& st) {
    if (stackHoanTacRong(st)) {
        return nullptr;
    }
    return st.top->phieu;
}

// Muc dich: lay phieu tren dinh (pop).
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

// Muc dich: giai phong stack.
void giaiPhongStackHoanTac(StackHoanTac& st) {
    while (st.top != nullptr) {
        NodeHoanTac* temp = st.top;
        st.top = st.top->next;
        delete temp;
    }
}

// Muc dich: pop phieu gan nhat chua hoan tac va danh dau daHoanTac.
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

// ============================================================
// ----- Nang cap: loc lich su -----
// ============================================================

// Muc dich: duyet DSLK tu head, chi in phieu khop ma hang va/hoac loai phieu.
int inLichSuLoc(const DanhSachLichSu& ds, const string& maHang, const string& loaiPhieu) {
    int dem = 0, tongSL = 0;
    for (NodePhieu* cur = ds.head; cur != nullptr; cur = cur->next) {
        const PhieuNhapXuat& p = cur->data;
        if (!maHang.empty() && p.maHang != maHang) continue;
        if (!loaiPhieu.empty() && p.loaiPhieu != loaiPhieu) continue;
        dem++;
        if (!p.daHoanTac) tongSL += p.soLuong;
        cout << dem << ". " << p.maPhieu << " | " << p.loaiPhieu << " | Ma hang: " << p.maHang
             << " | Ma lo: " << p.maLo << " | SL: " << p.soLuong
             << " | Ngay: " << p.ngayLap.date << "/" << p.ngayLap.month << "/" << p.ngayLap.year
             << (p.daHoanTac ? " | Da hoan tac" : "") << "\n";
    }
    if (dem == 0) cout << "Khong co phieu nao phu hop.\n";
    else cout << "Tim thay " << dem << " phieu, tong so luong (con hieu luc): " << tongSL << "\n";
    return dem;
}
