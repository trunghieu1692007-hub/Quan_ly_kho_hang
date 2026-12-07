// LichSu.h - Chuc nang 7: Lich su nhap xuat, hoan tac phieu (danh sach lien ket + stack)
#pragma once
#include "1.CauTruc.h"

// Danh sach lien ket: lich su phieu theo thu tu thoi gian
struct NodePhieu {
    PhieuNhapXuat data;
    NodePhieu* next;
};

struct DanhSachLichSu {
    NodePhieu* head;
    NodePhieu* tail;
    int soPhieu;
};

// Stack: cac phieu co the hoan tac, phieu gan nhat o dinh
struct NodeHoanTac {
    NodePhieu* phieu;
    NodeHoanTac* next;
};

struct StackHoanTac {
    NodeHoanTac* top;
};

void khoiTaoLichSu(DanhSachLichSu& ds);
NodePhieu* themPhieu(DanhSachLichSu& ds, const PhieuNhapXuat& p);   // them vao cuoi, O(1)
NodePhieu* timPhieu(DanhSachLichSu& ds, const string& maPhieu);
void inLichSu(const DanhSachLichSu& ds);
void giaiPhongLichSu(DanhSachLichSu& ds);

void khoiTaoStackHoanTac(StackHoanTac& st);
bool stackHoanTacRong(const StackHoanTac& st);
void dayPhieuHoanTac(StackHoanTac& st, NodePhieu* phieu);           // push
NodePhieu* xemPhieuHoanTac(const StackHoanTac& st);                 // peek
NodePhieu* layPhieuHoanTac(StackHoanTac& st);                       // pop
void giaiPhongStackHoanTac(StackHoanTac& st);

// Lay phieu gan nhat ra khoi stack va danh dau daHoanTac = true.
// Nguoi goi tu dao nguoc tac dong len ton kho (nhap -> tru, xuat -> cong, dieu chuyen -> chuyen lai).
NodePhieu* hoanTacPhieuGanNhat(StackHoanTac& st);

// ----- Nang cap -----
// In cac phieu thoa dieu kien loc; chuoi rong = khong loc theo tieu chi do. Tra ve so phieu tim thay.
int inLichSuLoc(const DanhSachLichSu& ds, const string& maHang, const string& loaiPhieu);
