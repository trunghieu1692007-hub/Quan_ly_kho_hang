// test_KhoTong.cpp - Kiem thu kho tong (11) + luu file (12)
// Bien dich: g++ -std=c++17 test_KhoTong.cpp [2-9].*.cpp 11.KhoTong.cpp 12.LuuFile.cpp -o test_KhoTong
#include <iostream>
#include "12.LuuFile.h"
using namespace std;

int soDat = 0, soTruot = 0;
void kiemTra(bool dk, const string& moTa) {
    if (dk) { soDat++; cout << "[DAT]   " << moTa << "\n"; }
    else { soTruot++; cout << "[TRUOT] " << moTa << "\n"; }
}

MatHang taoMH(string ma, string ten, long long gia, bool hsd, int toiThieu) {
    MatHang m; m.maHang = ma; m.tenHang = ten; m.donViTinh = "cai"; m.donGia = gia;
    m.coHanSuDung = hsd; m.mucTonToiThieu = toiThieu; m.soLuongTon = 999;
    return m;
}
LoHang taoLo(string maLo, string maHang, int sl, ngay han) {
    LoHang l; l.maLo = maLo; l.maHang = maHang; l.soLuong = sl; l.ngayNhap = {1, 12, 2026}; l.hanSuDung = han;
    return l;
}
Pallet taoPallet(string ma, int day, int ke) {
    Pallet p; p.maPallet = ma; p.maLo = "L1"; p.soLuong = 10; p.trongLuong = 100; p.day = day; p.ke = ke; p.tang = 0;
    return p;
}
int tonCua(KhoTong& kt, string ma) { return timMatHang(kt.cayMH, ma)->soLuongTon; }

int main() {
    KhoTong* kt = new KhoTong;
    Kho k = {"K01", "Kho chinh", "Ha Noi", 2, 2, 3};
    ktKhoiTao(*kt, k);
    kt->homNay = {1, 12, 2026};

    cout << "--- Mat hang ---\n";
    kiemTra(ktThemMatHang(*kt, taoMH("SP01", "Sua", 30000, true, 20)) == KT_OK, "Them SP01");
    kiemTra(tonCua(*kt, "SP01") == 0, "Ton ban dau luon = 0 (bo qua so 999 nhap vao)");
    kiemTra(ktThemMatHang(*kt, taoMH("SP01", "X", 1, false, 0)) == KT_TRUNG_MA, "[Loi] Trung ma");
    kiemTra(ktThemMatHang(*kt, taoMH("", "X", 1, false, 0)) == KT_DU_LIEU_SAI, "[Loi] Ma rong");
    kiemTra(ktThemMatHang(*kt, taoMH("SP02", "Bat", 5000, false, 5)) == KT_OK, "Them SP02");
    kiemTra(ktSuaMatHang(*kt, taoMH("SP02", "Bat su", 6000, false, 5)) == KT_OK, "Sua SP02");
    kiemTra(timMatHang(kt->cayMH, "SP02")->tenHang == "Bat su", "Sua doi ten");
    kiemTra(ktSuaMatHang(*kt, taoMH("ZZ", "a", 1, false, 0)) == KT_KHONG_CO_MAT_HANG, "[Loi] Sua ma khong co");

    cout << "--- Nhap / xuat FIFO / hoan tac ---\n";
    kiemTra(ktNhapLo(*kt, taoLo("L1", "SP01", 10, {5, 12, 2026})) == KT_OK, "Nhap L1 = 10");
    kiemTra(ktNhapLo(*kt, taoLo("L2", "SP01", 15, {20, 12, 2026})) == KT_OK, "Nhap L2 = 15");
    kiemTra(tonCua(*kt, "SP01") == 25, "Ton SP01 = 25");
    kiemTra(ktNhapLo(*kt, taoLo("L1", "SP02", 5, {0, 0, 0})) == KT_TRUNG_MA_LO, "[Loi] Trung ma lo o mat hang khac");
    kiemTra(ktNhapLo(*kt, taoLo("L9", "ZZ", 5, {0, 0, 0})) == KT_KHONG_CO_MAT_HANG, "[Loi] Nhap cho ma khong co");
    kiemTra(ktNhapLo(*kt, taoLo("L9", "SP01", 0, {0, 0, 0})) == KT_DU_LIEU_SAI, "[Bien] Nhap so luong 0");
    PhieuNhapXuat p;
    kiemTra(ktHoanTac(*kt, p) == KT_OK && p.maLo == "L2", "Hoan tac -> go lo L2 vua nhap");
    kiemTra(tonCua(*kt, "SP01") == 10 && ktLayHangDoi(*kt, "SP01")->soLo == 1, "Ton ve 10, con 1 lo");
    kiemTra(ktLayHangDoi(*kt, "SP01")->rear->data.maLo == "L1", "rear cap nhat dung sau khi go lo cuoi");
    kiemTra(kt->lichSu.head->next->data.daHoanTac, "Phieu PN cua L2 danh dau da hoan tac");
    ktNhapLo(*kt, taoLo("L2", "SP01", 15, {20, 12, 2026}));
    kiemTra(ktXuatHang(*kt, "SP01", 30) == KT_KHONG_DU_TON, "[Loi] Xuat qua ton");
    kiemTra(ktXuatHang(*kt, "SP01", 12) == KT_OK, "Xuat 12 (FIFO)");
    HangDoiLo* q = ktLayHangDoi(*kt, "SP01");
    kiemTra(q->soLo == 1 && q->front->data.maLo == "L2" && q->front->data.soLuong == 13, "Het L1, L2 con 13");
    kiemTra(tonCua(*kt, "SP01") == 13, "Ton SP01 = 13 (khop tong cac lo)");
    kiemTra(ktHoanTac(*kt, p) == KT_KHONG_CO_GI_DE_HOAN_TAC, "Sau khi xuat, khong hoan tac phieu nhap cu");
    kiemTra(ktXuatHang(*kt, "SP01", 0) == KT_DU_LIEU_SAI, "[Bien] Xuat 0");
    kiemTra(kt->lichSu.soPhieu == 4 && kt->lichSu.tail->data.maPhieu == "PX0004", "Lich su 4 phieu, ma PX0004");

    cout << "--- Pallet / so do ---\n";
    kiemTra(ktXepPallet(*kt, taoPallet("P1", 1, 1)) == KT_OK, "Xep P1 vao day 1 ke 1");
    kiemTra(ktXepPallet(*kt, taoPallet("P2", 1, 1)) == KT_OK, "Xep P2 len tren P1");
    kiemTra(kt->soDo.o[0][0][0] == "P1" && kt->soDo.o[0][0][1] == "P2", "So do khop chong (tang 1 -> o 0)");
    kiemTra(ktXepPallet(*kt, taoPallet("P1", 2, 2)) == KT_TRUNG_MA, "[Loi] Trung ma pallet");
    kiemTra(ktXepPallet(*kt, taoPallet("P9", 3, 1)) == KT_SAI_VI_TRI, "[Loi] Day 3 > 2");
    ktXepPallet(*kt, taoPallet("P3", 1, 1));
    kiemTra(ktXepPallet(*kt, taoPallet("P4", 1, 1)) == KT_CHONG_DAY, "[Bien] Chong day (3 tang)");
    Pallet lay;
    kiemTra(ktLayPallet(*kt, 1, 1, lay) == KT_OK && lay.maPallet == "P3", "Lay ra P3 (LIFO)");
    kiemTra(kt->soDo.o[0][0][2] == "" && demODaDung(kt->soDo) == 2, "So do giai phong o tang 3");
    kiemTra(ktLayPallet(*kt, 2, 2, lay) == KT_CHONG_RONG, "[Loi] Lay tu chong rong");

    cout << "--- Do thi ---\n";
    Kho k2 = {"K02", "Kho 2", "HP", 0, 0, 0};
    themKhoVaoDoThi(kt->doThi, k2);
    kiemTra(themTuyen(kt->doThi, "K01", "K02", 120), "Them tuyen K01-K02");

    cout << "--- Ghi file roi doc lai ---\n";
    kiemTra(ghiKhoRaFile(*kt, "test_"), "Ghi file ra file test_*.txt");
    KhoTong* kt2 = new KhoTong;
    kiemTra(docKhoTuFile(*kt2, "test_"), "Doc lai tu file");
    kiemTra(kt2->cayMH.soPhanTu == 2, "Doc lai 2 mat hang");
    kiemTra(tonCua(*kt2, "SP01") == 13 && tonCua(*kt2, "SP02") == 0, "Ton doc lai dung");
    HangDoiLo* q2 = ktLayHangDoi(*kt2, "SP01");
    kiemTra(q2->soLo == 1 && q2->front->data.hanSuDung.date == 20, "Lo va han dung doc lai dung");
    kiemTra(kt2->soDo.o[0][0][0] == "P1" && kt2->soDo.o[0][0][1] == "P2", "Pallet doc lai dung thu tu");
    kiemTra(kt2->chong[0][0].top->data.maPallet == "P2", "Dinh chong van la P2");
    kiemTra(kt2->lichSu.soPhieu == 4 && kt2->lichSu.head->next->data.daHoanTac, "Lich su doc lai du + trang thai");
    kiemTra(kt2->doThi.soKho == 2 && kt2->soDo.soDay == 2 && kt2->soDo.soTang == 3, "Kho, so do doc lai dung");
    string dd[MAX_KHO]; int sd; double km;
    kiemTra(timDuongNganNhat(kt2->doThi, "K01", "K02", dd, sd, km) && km == 120, "Tuyen doc lai dung");
    ktNhapLo(*kt2, taoLo("L3", "SP02", 5, {0, 0, 0}));
    kiemTra(kt2->lichSu.tail->data.maPhieu == "PN0005", "Ma phieu tiep tuc sau khi doc file");
    KhoTong* kt3 = new KhoTong;
    kiemTra(!docKhoTuFile(*kt3, "khong_ton_tai/"), "[Loi] Thu muc khong ton tai -> false");
    delete kt3;

    string t[5];
    kiemTra(tachTruong("a||c", t, 5) == 3 && t[1] == "", "[Bien] tachTruong voi truong rong");

    ktGiaiPhong(*kt); delete kt;
    ktGiaiPhong(*kt2); delete kt2;
    cout << "\n===== KET QUA: " << soDat << " DAT, " << soTruot << " TRUOT =====\n";
    return soTruot == 0 ? 0 : 1;
}
