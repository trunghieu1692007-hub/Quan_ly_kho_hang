// test_LichSu.cpp - Kiem thu chuc nang 7: Lich su nhap xuat, hoan tac phieu
// Bien dich: g++ 8.LichSu.cpp test_LichSu.cpp -o test_LichSu
#include "8.LichSu.h"
#include <iostream>
#include <string>

using namespace std;

static int soTestPass = 0;
static int soTestFail = 0;

void kiemTra(bool dieuKien, const string& tenTest) {
    if (dieuKien) {
        cout << "[PASS] " << tenTest << "\n";
        soTestPass++;
    } else {
        cout << "[FAIL] " << tenTest << "\n";
        soTestFail++;
    }
}

PhieuNhapXuat taoPhieu(const string& maPhieu, const string& maLo, const string& maKho,
                       const string& maKhoDich, const string& loaiPhieu,
                       int d, int m, int y, int soLuong, bool daHoanTac = false) {
    PhieuNhapXuat p;
    p.maPhieu = maPhieu;
    p.maLo = maLo;
    p.maKho = maKho;
    p.maKhoDich = maKhoDich;
    p.loaiPhieu = loaiPhieu;
    p.ngayLap = {d, m, y};
    p.soLuong = soLuong;
    p.daHoanTac = daHoanTac;
    return p;
}

// 1. TRUONG HOP BINH THUONG
void testTruongHopBinhThuong() {
    cout << "\n================ 1. TRUONG HOP BINH THUONG ================\n";
    DanhSachLichSu ds;
    StackHoanTac st;
    khoiTaoLichSu(ds);
    khoiTaoStackHoanTac(st);

    kiemTra(ds.head == nullptr && ds.tail == nullptr && ds.soPhieu == 0,
            "Khoi tao DanhSachLichSu rong thanh cong");
    kiemTra(stackHoanTacRong(st) && st.top == nullptr,
            "Khoi tao StackHoanTac rong thanh cong");

    NodePhieu* n1 = themPhieu(ds, taoPhieu("PN01", "LO01", "K01", "", "NHAP", 1, 12, 2026, 100));
    NodePhieu* n2 = themPhieu(ds, taoPhieu("PX01", "LO01", "K01", "", "XUAT", 2, 12, 2026, 30));
    NodePhieu* n3 = themPhieu(ds, taoPhieu("DC01", "LO02", "K01", "K02", "DIEU_CHUYEN", 3, 12, 2026, 20));

    kiemTra(n1 != nullptr && n2 != nullptr && n3 != nullptr && ds.soPhieu == 3,
            "Them 3 phieu vao lich su thanh cong (soPhieu = 3)");
    kiemTra(ds.head == n1 && ds.tail == n3,
            "Thu tu head (PN01) va tail (DC01) chinh xac");

    kiemTra(timPhieu(ds, "PX01") == n2, "timPhieu tim dung phieu o giua (PX01)");

    dayPhieuHoanTac(st, n1);
    dayPhieuHoanTac(st, n2);
    dayPhieuHoanTac(st, n3);
    kiemTra(!stackHoanTacRong(st) && xemPhieuHoanTac(st) == n3,
            "dayPhieuHoanTac va xemPhieuHoanTac tra ve phieu gan nhat (DC01)");

    cout << "-- In lich su truoc khi hoan tac --\n";
    inLichSu(ds);

    NodePhieu* ht1 = hoanTacPhieuGanNhat(st);
    kiemTra(ht1 == n3 && n3->data.daHoanTac && xemPhieuHoanTac(st) == n2,
            "Hoan tac lan 1 dung DC01 va dat daHoanTac = true");

    NodePhieu* ht2 = hoanTacPhieuGanNhat(st);
    kiemTra(ht2 == n2 && n2->data.daHoanTac && xemPhieuHoanTac(st) == n1,
            "Hoan tac lan 2 dung PX01 va dat daHoanTac = true");

    NodePhieu* popCuoi = layPhieuHoanTac(st);
    kiemTra(popCuoi == n1 && !n1->data.daHoanTac && stackHoanTacRong(st),
            "layPhieuHoanTac lay PN01 ra khoi stack va khong tu doi daHoanTac");

    cout << "-- In lich su sau khi hoan tac --\n";
    inLichSu(ds);

    giaiPhongStackHoanTac(st);
    giaiPhongLichSu(ds);
}

// 2. TRUONG HOP BIEN
void testTruongHopBien() {
    cout << "\n================ 2. TRUONG HOP BIEN ================\n";

    // Bien 1: Danh sach chi co dung 1 phieu
    DanhSachLichSu ds1;
    StackHoanTac st1;
    khoiTaoLichSu(ds1);
    khoiTaoStackHoanTac(st1);

    NodePhieu* only = themPhieu(ds1, taoPhieu("P_ONLY", "L01", "K01", "", "NHAP", 1, 1, 2026, 5));
    kiemTra(ds1.head == only && ds1.tail == only && ds1.soPhieu == 1,
            "Danh sach 1 phieu: head == tail va soPhieu == 1");
    kiemTra(timPhieu(ds1, "P_ONLY") == only,
            "Danh sach 1 phieu: timPhieu tim thay dung phieu duy nhat");

    dayPhieuHoanTac(st1, only);
    kiemTra(hoanTacPhieuGanNhat(st1) == only && only->data.daHoanTac && stackHoanTacRong(st1),
            "Stack 1 phieu: hoan tac xong stack tro ve rong");
    giaiPhongStackHoanTac(st1);
    giaiPhongLichSu(ds1);

    // Bien 2: Tim phieu o head/tail va day trung 1 phieu nhieu lan vao stack hoan tac
    DanhSachLichSu ds;
    StackHoanTac st;
    khoiTaoLichSu(ds);
    khoiTaoStackHoanTac(st);

    NodePhieu* dau = themPhieu(ds, taoPhieu("HEAD", "L1", "K1", "", "NHAP", 1, 2, 2026, 10));
    NodePhieu* cuoi = themPhieu(ds, taoPhieu("TAIL", "L2", "K1", "", "XUAT", 2, 2, 2026, 5));
    kiemTra(timPhieu(ds, "HEAD") == dau && timPhieu(ds, "TAIL") == cuoi,
            "timPhieu tim dung phieu o vi tri head va tail");

    // Day trung phieu cuoi 2 lan vao stack
    dayPhieuHoanTac(st, dau);
    dayPhieuHoanTac(st, cuoi);
    dayPhieuHoanTac(st, cuoi);

    kiemTra(hoanTacPhieuGanNhat(st) == cuoi && cuoi->data.daHoanTac,
            "Hoan tac lan 1 xu ly phieu TAIL");
    kiemTra(hoanTacPhieuGanNhat(st) == dau && dau->data.daHoanTac,
            "Hoan tac lan 2 bo qua ban sao TAIL da hoan tac va xu ly HEAD");

    // Bien 3: Giai phong khi dang co du lieu, giai phong lap lai khi rong, va tai su dung
    dayPhieuHoanTac(st, themPhieu(ds, taoPhieu("TEMP", "L3", "K1", "", "NHAP", 3, 2, 2026, 1)));
    giaiPhongStackHoanTac(st);
    giaiPhongStackHoanTac(st); // goi lai khi da rong
    kiemTra(stackHoanTacRong(st) && st.top == nullptr,
            "giaiPhongStackHoanTac nhieu lan khong gay loi");

    giaiPhongLichSu(ds);
    giaiPhongLichSu(ds); // goi lai khi da rong
    kiemTra(ds.head == nullptr && ds.tail == nullptr && ds.soPhieu == 0,
            "giaiPhongLichSu nhieu lan khong gay loi");

    NodePhieu* moi = themPhieu(ds, taoPhieu("REUSE", "L9", "K9", "", "NHAP", 4, 2, 2026, 99));
    kiemTra(moi != nullptr && ds.soPhieu == 1 && ds.head == moi && ds.tail == moi,
            "Tai su dung DanhSachLichSu sau khi giai phong hoat dong binh thuong");
    giaiPhongLichSu(ds);
}

// 3. TRUONG HOP LOI
void testTruongHopLoi() {
    cout << "\n================ 3. TRUONG HOP LOI ================\n";
    DanhSachLichSu ds;
    StackHoanTac st;
    khoiTaoLichSu(ds);
    khoiTaoStackHoanTac(st);

    // Loi 1: Tim phieu va in lich su tren danh sach rong
    kiemTra(timPhieu(ds, "PN01") == nullptr,
            "timPhieu tren danh sach rong tra ve nullptr");
    cout << "-- Thu in lich su dang rong --\n";
    inLichSu(ds);

    // Loi 2: Tim ma phieu khong ton tai va chuoi rong
    NodePhieu* p1 = themPhieu(ds, taoPhieu("PN01", "L01", "K01", "", "NHAP", 5, 3, 2026, 20));
    kiemTra(timPhieu(ds, "KHONG_TON_TAI") == nullptr,
            "timPhieu voi ma khong ton tai tra ve nullptr");
    kiemTra(timPhieu(ds, "") == nullptr,
            "timPhieu voi chuoi rong tra ve nullptr");

    // Loi 3: Thao tac tren stack hoan tac rong
    kiemTra(xemPhieuHoanTac(st) == nullptr,
            "xemPhieuHoanTac tren stack rong tra ve nullptr");
    kiemTra(layPhieuHoanTac(st) == nullptr,
            "layPhieuHoanTac tren stack rong tra ve nullptr");
    kiemTra(hoanTacPhieuGanNhat(st) == nullptr,
            "hoanTacPhieuGanNhat tren stack rong tra ve nullptr");

    // Loi 4: Day nullptr vao stack hoan tac
    dayPhieuHoanTac(st, nullptr);
    kiemTra(stackHoanTacRong(st),
            "dayPhieuHoanTac voi nullptr khong them vao stack");

    // Loi 5: Day phieu da hoan tac (daHoanTac == true) vao stack hoan tac
    p1->data.daHoanTac = true;
    dayPhieuHoanTac(st, p1);
    kiemTra(stackHoanTacRong(st),
            "dayPhieuHoanTac voi phieu daHoanTac = true bi tu choi");

    giaiPhongStackHoanTac(st);
    giaiPhongLichSu(ds);
}

int main() {
    cout << "====== BAT DAU KIEM THU CHUC NANG LICH SU & HOAN TAC ======\n";
    testTruongHopBinhThuong();
    testTruongHopBien();
    testTruongHopLoi();

    cout << "\n==================== TONG KET ====================\n";
    cout << "PASS: " << soTestPass << " | FAIL: " << soTestFail << "\n";
    return (soTestFail == 0) ? 0 : 1;
}
