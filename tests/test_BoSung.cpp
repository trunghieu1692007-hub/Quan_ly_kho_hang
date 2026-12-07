// tests/test_BoSung.cpp - Kiem thu cac phan bo sung (khong can SQLite)
// Dich (tu thu muc goc repo):
//   g++ -std=c++17 -I. tests/test_BoSung.cpp 2.QuanLyMatHang.cpp 3.XuatKhoFIFO.cpp 4.XepChong.cpp 5.ViTriLuuTru.cpp 6.CanhBao.cpp 7.SapXepTimKiem.cpp 8.LichSu.cpp 9.DieuChuyen.cpp 11.DanhSachHangDoi.cpp 12.HieuNang.cpp -o test_BoSung
#include "10.TatCa.h"
#include "11.DanhSachHangDoi.h"
#include "12.HieuNang.h"

int dat = 0, truot = 0;
void kt(bool dk, const char* ten) { if (dk) dat++; else { truot++; cout << "TRUOT: " << ten << "\n"; } }

LoHang taoLo(string maLo, string maHang, int sl) {
    LoHang l; l.maLo = maLo; l.maHang = maHang; l.soLuong = sl;
    l.ngayNhap = {1, 12, 2026}; l.hanSuDung = {1, 12, 2027};
    return l;
}

int main() {
    // 1. Hang doi: tra lo ve dau, go lo theo ma
    HangDoiLo q; khoiTaoHangDoi(q);
    nhapLoVaoHangDoi(q, taoLo("L1", "A", 10));
    nhapLoVaoHangDoi(q, taoLo("L2", "A", 20));
    kt(xuatKhoFIFO(q, 15) == 15, "xuat 15");
    kt(q.soLo == 1 && q.front->data.maLo == "L2" && q.front->data.soLuong == 15, "con L2=15");
    traLoVeDauHangDoi(q, taoLo("L2", "A", 5));     // hoan tac phan lay tu L2
    traLoVeDauHangDoi(q, taoLo("L1", "A", 10));    // hoan tac phan lay tu L1
    kt(q.soLo == 2 && q.front->data.maLo == "L1" && q.front->data.soLuong == 10 &&
       q.rear->data.maLo == "L2" && q.rear->data.soLuong == 20, "khoi phuc dung thu tu FIFO");
    LoHang bo;
    kt(goLoTheoMa(q, "L2", bo) && bo.soLuong == 20 && q.rear == q.front, "go lo cuoi");
    kt(!goLoTheoMa(q, "XX", bo), "go lo khong co");
    kt(goLoTheoMa(q, "L1", bo) && hangDoiRong(q) && q.rear == nullptr, "go lo cuoi cung");
    traLoVeDauHangDoi(q, taoLo("L9", "A", 3));
    kt(q.front == q.rear && q.soLo == 1, "tra lo vao hang doi rong");
    giaiPhongHangDoi(q);

    // 2. Danh sach hang doi: mang dong sap xep + tim nhi phan
    DanhSachHangDoi ds; khoiTaoDanhSachHangDoi(ds);
    for (int i = 999; i >= 0; i--) timHoacTaoHangDoi(ds, "MH" + to_string(1000 + i));
    kt(ds.soLuong == 1000, "1000 hang doi");
    bool tang = true;
    for (int i = 1; i < ds.soLuong; i++) if (ds.a[i - 1].maHang >= ds.a[i].maHang) tang = false;
    kt(tang, "mang luon sap tang dan");
    kt(timHangDoiTheoMa(ds, "MH1500") == 500, "tim nhi phan");
    kt(timHangDoiTheoMa(ds, "MH0000") == -1 && timHangDoiTheoMa(ds, "ZZ") == -1, "khong co");
    kt(timHoacTaoHangDoi(ds, "MH1500") == 500 && ds.soLuong == 1000, "khong tao trung");
    nhapLoVaoHangDoi(ds.a[7].hangDoi, taoLo("LX", ds.a[7].maHang, 1));
    kt(timHangDoiChuaLo(ds, "LX") == 7 && timHangDoiChuaLo(ds, "LY") == -1, "tim lo trong moi hang doi");
    giaiPhongDanhSachHangDoi(ds);
    kt(ds.soLuong == 0 && ds.a == nullptr, "giai phong");

    // 3. Ngan xep pallet: tang tinh tu 0, khop so do
    ChongPallet st; khoiTaoChong(st, 3);
    SoDoKho sd; Kho k; k.maKho = "K"; k.soDay = 1; k.soKe = 1; k.soTang = 3; khoiTaoSoDo(sd, k);
    for (int i = 0; i < 3; i++) {
        Pallet p; p.maPallet = "P" + to_string(i); p.maLo = "L"; p.maKho = "K";
        p.soLuong = 1; p.trongLuong = 1; p.day = 0; p.ke = 0; p.tang = 99;
        kt(xepLenChong(st, p), "xep");
        kt(st.top->data.tang == i, "tang dung");
        kt(datPallet(sd, 0, 0, st.top->data.tang, p.maPallet), "dat vao so do");
    }
    Pallet p4; p4.maPallet = "P4";
    kt(!xepLenChong(st, p4), "chong day");
    Pallet ra;
    kt(layRaKhoiChong(st, ra) && ra.maPallet == "P2" && giaiPhongO(sd, 0, 0, ra.tang), "lay dinh, giai phong dung o");
    kt(oTrong(sd, 0, 0, 2) && !oTrong(sd, 0, 0, 1), "so do khop sau khi lay");
    giaiPhongChong(st);

    // 4. Sap xep / tim kiem de do hieu nang
    const int N = 3000;
    MatHang* a = new MatHang[N];
    MatHang* b = new MatHang[N];
    sinhMatHangNgauNhien(a, N, 7u);
    for (int i = 0; i < N; i++) b[i] = a[i];
    sapXepTheoMa(a, N);
    sapXepChenTheoMa(b, N);
    bool giong = true;
    for (int i = 0; i < N; i++) if (a[i].maHang != b[i].maHang) giong = false;
    kt(giong, "quick sort = sap xep chen");
    bool khongTrung = true;
    for (int i = 1; i < N; i++) if (a[i - 1].maHang == a[i].maHang) khongTrung = false;
    kt(khongTrung, "ma sinh ra khong trung");
    for (int i = 0; i < N; i += 97)
        kt(timNhiPhanTheoMa(a, N, a[i].maHang) == i && timTuanTuTheoMa(a, N, a[i].maHang) == i, "tim khop");
    kt(timNhiPhanTheoMa(a, N, "ZZZ") == -1 && timTuanTuTheoMa(a, N, "ZZZ") == -1, "khong co");
    delete[] a; delete[] b;

    // 5. Lich su + stack hoan tac
    DanhSachLichSu ls; khoiTaoLichSu(ls);
    StackHoanTac sh; khoiTaoStackHoanTac(sh);
    for (int i = 0; i < 3; i++) {
        PhieuNhapXuat p; p.maPhieu = "P" + to_string(i); p.daHoanTac = false; p.soLuong = i;
        dayPhieuHoanTac(sh, themPhieu(ls, p));
    }
    kt(xemPhieuHoanTac(sh)->data.maPhieu == "P2", "peek dinh");
    NodePhieu* h = hoanTacPhieuGanNhat(sh);
    kt(h && h->data.daHoanTac && h->data.maPhieu == "P2", "hoan tac P2");
    kt(timPhieu(ls, "P1") != nullptr && timPhieu(ls, "P9") == nullptr, "tim phieu");
    giaiPhongStackHoanTac(sh); giaiPhongLichSu(ls);

    // 6. Nang cap: xuat thu, tai trong, top gia tri, kho gan nhat
    HangDoiLo q2; khoiTaoHangDoi(q2);
    nhapLoVaoHangDoi(q2, taoLo("A1", "A", 10));
    nhapLoVaoHangDoi(q2, taoLo("A2", "A", 20));
    int soLo;
    kt(xuatThuFIFO(q2, 15, soLo) == 15 && soLo == 2, "xuat thu 15 dung 2 lo");
    kt(q2.soLo == 2 && tongTonHangDoi(q2) == 30, "xuat thu khong doi hang doi");
    kt(xuatThuFIFO(q2, 99, soLo) == 30, "xuat thu vuot ton");
    giaiPhongHangDoi(q2);

    ChongPallet c2; khoiTaoChong(c2, 5);
    for (int i = 0; i < 3; i++) { Pallet p; p.maPallet = "Q" + to_string(i); p.trongLuong = 100 * (i + 1); xepLenChong(c2, p); }
    kt(tongTrongLuong(c2) == 600, "tong trong luong");
    giaiPhongChong(c2);

    MatHang m3[4];
    sinhMatHangNgauNhien(m3, 4, 3u);
    m3[0].soLuongTon = 1; m3[0].donGia = 10;
    m3[1].soLuongTon = 5; m3[1].donGia = 1000;
    m3[2].soLuongTon = 2; m3[2].donGia = 100;
    m3[3].soLuongTon = 0; m3[3].donGia = 99999;
    string ma1 = m3[1].maHang, ma2 = m3[2].maHang;
    inTopGiaTriTon(m3, 4, 2);
    kt(m3[0].maHang == ma1 && m3[1].maHang == ma2, "top gia tri dung thu tu");

    DoThiKho g; khoiTaoDoThi(g);
    const char* tenKho[] = {"A", "B", "C", "D"};
    for (int i = 0; i < 4; i++) { Kho kk; kk.maKho = tenKho[i]; themKhoVaoDoThi(g, kk); }
    themTuyen(g, "A", "B", 10); themTuyen(g, "B", "C", 5); themTuyen(g, "A", "C", 30);
    bool cho[4] = {true, false, true, true};          // B het cho, D khong co duong
    double km;
    kt(timKhoGanNhat(g, "A", cho, km) == 2 && km == 15, "kho gan nhat con cho la C (15 km qua B)");
    bool khongCho[4] = {false, false, false, true};
    kt(timKhoGanNhat(g, "A", khongCho, km) == -1, "khong kho nao den duoc");
    giaiPhongDoThi(g);

    cout << "Dat: " << dat << "  Truot: " << truot << "\n";
    return truot != 0;
}
