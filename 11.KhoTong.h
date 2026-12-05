// 11.KhoTong.h - "Kho tong": noi 8 module thanh mot chuong trinh
// Kho tong khong them DSA moi. No chi GIU cac cau truc cua 8 module
// va dam bao chung luon khop nhau (ton kho, lich su, vi tri).
#pragma once
#include "1.CauTruc.h"
#include "2.QuanLyMatHang.h"
#include "3.XuatKhoFIFO.h"
#include "4.XepChong.h"
#include "5.ViTriLuuTru.h"
#include "6.CanhBao.h"
#include "7.SapXepTimKiem.h"
#include "8.LichSu.h"
#include "9.DieuChuyen.h"

const int MAX_MAT_HANG = 1000;   // toi da so mat hang khi chep ra mang de sap xep

// Danh sach lien ket: moi mat hang co 1 hang doi lo FIFO (chuong 3.3 + 3.5)
struct NodeHangDoi {
    string maHang;
    HangDoiLo q;
    NodeHangDoi* next;
};

// Ket qua tra ve cua cac thao tac (thay cho in loi lung tung)
enum KetQuaKho {
    KT_OK = 0,
    KT_KHONG_CO_MAT_HANG,
    KT_TRUNG_MA,
    KT_DU_LIEU_SAI,
    KT_KHONG_DU_TON,
    KT_TRUNG_MA_LO,
    KT_SAI_VI_TRI,
    KT_CHONG_DAY,
    KT_CHONG_RONG,
    KT_KHONG_CO_GI_DE_HOAN_TAC
};

struct KhoTong {
    CayMatHang cayMH;                         // M1: cay AVL mat hang
    NodeHangDoi* dsHangDoi;                   // M2: hang doi lo cua tung mat hang
    ChongPallet chong[MAX_DAY][MAX_KE];       // M3: moi o [day][ke] la 1 chong pallet
    SoDoKho soDo;                             // M4: so do [day][ke][tang]
    DanhSachLichSu lichSu;                    // M7: lich su phieu
    StackHoanTac hoanTac;                     // M7: stack hoan tac
    DoThiKho doThi;                           // M8: cac kho + tuyen van chuyen
    ngay homNay;                              // ngay lam viec (nhap luc mo chuong trinh)
    int soThuTuPhieu;                         // de sinh ma phieu PN0001, PX0002...
};

// ----- Khoi tao / giai phong -----
void ktKhoiTao(KhoTong& kt, const Kho& khoChinh);
void ktGiaiPhong(KhoTong& kt);

// ----- Mat hang -----
KetQuaKho ktThemMatHang(KhoTong& kt, MatHang mh);
KetQuaKho ktSuaMatHang(KhoTong& kt, const MatHang& mh);
KetQuaKho ktXoaMatHang(KhoTong& kt, const string& maHang);
HangDoiLo* ktLayHangDoi(KhoTong& kt, const string& maHang);

// ----- Nhap / xuat / hoan tac -----
KetQuaKho ktNhapLo(KhoTong& kt, const LoHang& lo);
KetQuaKho ktXuatHang(KhoTong& kt, const string& maHang, int soLuong);
KetQuaKho ktHoanTac(KhoTong& kt, PhieuNhapXuat& phieuDaHoanTac);
void ktThemPhieuLichSu(KhoTong& kt, const PhieuNhapXuat& p);   // dung khi doc file

// ----- Pallet / vi tri (day, ke, tang deu dem tu 1 cho nguoi dung) -----
KetQuaKho ktXepPallet(KhoTong& kt, Pallet p);
KetQuaKho ktLayPallet(KhoTong& kt, int day, int ke, Pallet& p);

// ----- Canh bao / bao cao -----
void ktCanhBaoHetHan(const KhoTong& kt, int soNgayCanhBao);
int ktLayMangMatHang(const KhoTong& kt, MatHang ds[]);

const char* ktThongBao(KetQuaKho kq);
