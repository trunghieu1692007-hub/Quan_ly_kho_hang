// test_XepChong.cpp - Kiem thu chuc nang 3: Xep chong pallet, container (LIFO)
// Bien dich: g++ 4.XepChong.cpp test_XepChong.cpp -o test_XepChong
#include "4.XepChong.h"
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

Pallet taoPallet(const string& maPallet, const string& maLo, const string& maKho,
                 int soLuong, int trongLuong, int day, int ke) {
    Pallet p;
    p.maPallet = maPallet;
    p.maLo = maLo;
    p.maKho = maKho;
    p.soLuong = soLuong;
    p.trongLuong = trongLuong;
    p.day = day;
    p.ke = ke;
    p.tang = 0; // se duoc xepLenChong tu gan
    return p;
}

// 1. TRUONG HOP BINH THUONG
void testTruongHopBinhThuong() {
    cout << "\n================ 1. TRUONG HOP BINH THUONG ================\n";
    ChongPallet st;
    khoiTaoChong(st, 5);

    kiemTra(chongRong(st) && !chongDay(st) && st.soPallet == 0 && st.soTangToiDa == 5,
            "Khoi tao chong 5 tang thanh cong, chong dang rong");

    Pallet p1 = taoPallet("PL01", "LO01", "K01", 50, 120, 1, 2);
    Pallet p2 = taoPallet("PL02", "LO02", "K01", 40, 100, 1, 2);
    Pallet p3 = taoPallet("PL03", "LO03", "K01", 30, 80, 1, 2);

    kiemTra(xepLenChong(st, p1), "Xep pallet PL01 len chong");
    kiemTra(xepLenChong(st, p2), "Xep pallet PL02 len chong");
    kiemTra(xepLenChong(st, p3), "Xep pallet PL03 len chong");
    kiemTra(st.soPallet == 3 && !chongRong(st) && !chongDay(st),
            "So pallet la 3, khong rong va chua day");

    Pallet* dinh = xemDinhChong(st);
    kiemTra(dinh != nullptr && dinh->maPallet == "PL03" && dinh->tang == 3 && st.soPallet == 3,
            "xemDinhChong tra ve PL03 o tang 3 va khong xoa khoi chong");

    cout << "-- Thu in chong hien tai --\n";
    inChong(st);

    // Kiem tra LIFO: lay ra PL03 -> PL02 -> PL01
    Pallet out;
    kiemTra(layRaKhoiChong(st, out) && out.maPallet == "PL03" && out.tang == 3,
            "Lay ra lan 1 (LIFO) dung PL03 tang 3");
    kiemTra(layRaKhoiChong(st, out) && out.maPallet == "PL02" && out.tang == 2,
            "Lay ra lan 2 (LIFO) dung PL02 tang 2");
    kiemTra(layRaKhoiChong(st, out) && out.maPallet == "PL01" && out.tang == 1,
            "Lay ra lan 3 (LIFO) dung PL01 tang 1");
    kiemTra(chongRong(st) && st.soPallet == 0,
            "Sau khi lay het 3 pallet, chong tro ve rong");

    giaiPhongChong(st);
}

// 2. TRUONG HOP BIEN
void testTruongHopBien() {
    cout << "\n================ 2. TRUONG HOP BIEN ================\n";

    // Bien 1: Chong chi co dung 1 tang
    ChongPallet st1;
    khoiTaoChong(st1, 1);
    Pallet p1 = taoPallet("PL_ONE", "LO10", "K02", 10, 25, 2, 1);
    kiemTra(xepLenChong(st1, p1) && chongDay(st1) && !chongRong(st1) && st1.soPallet == 1,
            "Chong 1 tang: xep 1 pallet thi vua khong rong vua day");
    Pallet out;
    kiemTra(layRaKhoiChong(st1, out) && out.maPallet == "PL_ONE" && out.tang == 1 && chongRong(st1) && !chongDay(st1),
            "Chong 1 tang: lay ra 1 pallet thi tro ve rong va khong day");
    giaiPhongChong(st1);

    // Bien 2: Xep dung bang soTangToiDa, lay 1 ra roi xep lai 1 moi
    ChongPallet st3;
    khoiTaoChong(st3, 3);
    xepLenChong(st3, taoPallet("A", "L1", "K01", 10, 10, 1, 1));
    xepLenChong(st3, taoPallet("B", "L2", "K01", 20, 20, 1, 1));
    xepLenChong(st3, taoPallet("C", "L3", "K01", 30, 30, 1, 1));
    kiemTra(chongDay(st3) && st3.soPallet == 3,
            "Chong 3 tang: xep dung 3 pallet -> chongDay == true");

    kiemTra(layRaKhoiChong(st3, out) && out.maPallet == "C" && !chongDay(st3) && st3.soPallet == 2,
            "Chong 3 tang: lay 1 pallet ra -> chong khong con day");
    kiemTra(xepLenChong(st3, taoPallet("D", "L4", "K01", 40, 40, 1, 1)) && chongDay(st3),
            "Chong 3 tang: xep them pallet D -> day tro lai");
    Pallet* dinh = xemDinhChong(st3);
    kiemTra(dinh != nullptr && dinh->maPallet == "D" && dinh->tang == 3,
            "Pallet D moi xep len co tang = 3");

    // Bien 3: Giai phong chong khi dang co du lieu va tai su dung
    giaiPhongChong(st3);
    kiemTra(chongRong(st3) && st3.soPallet == 0 && st3.top == nullptr,
            "giaiPhongChong xoa sach chong dang co phan tu");
    giaiPhongChong(st3); // giai phong lan 2 khi da rong
    kiemTra(chongRong(st3) && st3.soPallet == 0,
            "giaiPhongChong khi chong da rong khong gay loi");
    kiemTra(xepLenChong(st3, taoPallet("E", "L5", "K01", 15, 15, 1, 1)) && st3.soPallet == 1,
            "Tai su dung chong sau khi giai phong hoat dong binh thuong");
    giaiPhongChong(st3);
}

// 3. TRUONG HOP LOI
void testTruongHopLoi() {
    cout << "\n================ 3. TRUONG HOP LOI ================\n";

    // Loi 1: Khoi tao soTangToiDa = 0 va < 0
    ChongPallet stZero;
    khoiTaoChong(stZero, 0);
    kiemTra(stZero.soTangToiDa == 0 && chongDay(stZero) &&
                !xepLenChong(stZero, taoPallet("X", "LX", "K01", 5, 5, 1, 1)),
            "Khoi tao soTangToiDa = 0: khong cho xep pallet");

    ChongPallet stAm;
    khoiTaoChong(stAm, -5);
    kiemTra(stAm.soTangToiDa == 0 && chongDay(stAm) &&
                !xepLenChong(stAm, taoPallet("Y", "LY", "K01", 5, 5, 1, 1)),
            "Khoi tao soTangToiDa am (-5): chuan hoa ve 0 va khong cho xep pallet");

    // Loi 2: Lay ra / xem dinh / in khi chong rong (underflow)
    ChongPallet st;
    khoiTaoChong(st, 2);
    Pallet out;
    kiemTra(!layRaKhoiChong(st, out) && st.soPallet == 0,
            "layRaKhoiChong khi chong rong tra ve false");
    kiemTra(xemDinhChong(st) == nullptr,
            "xemDinhChong khi chong rong tra ve nullptr");
    cout << "-- Thu in chong dang rong --\n";
    inChong(st);

    // Loi 3: Xep vuot qua soTangToiDa (overflow)
    xepLenChong(st, taoPallet("P1", "L1", "K01", 10, 10, 1, 1));
    xepLenChong(st, taoPallet("P2", "L2", "K01", 20, 20, 1, 1));
    kiemTra(!xepLenChong(st, taoPallet("P3_OVER", "L3", "K01", 30, 30, 1, 1)),
            "xepLenChong khi chong da day tra ve false (overflow)");
    Pallet* dinh = xemDinhChong(st);
    kiemTra(st.soPallet == 2 && dinh != nullptr && dinh->maPallet == "P2",
            "Sau khi xep loi overflow, chong giu nguyen soPallet = 2 va dinh = P2");

    giaiPhongChong(st);
}

int main() {
    cout << "====== BAT DAU KIEM THU CHUC NANG XEP CHONG PALLET ======\n";
    testTruongHopBinhThuong();
    testTruongHopBien();
    testTruongHopLoi();

    cout << "\n==================== TONG KET ====================\n";
    cout << "PASS: " << soTestPass << " | FAIL: " << soTestFail << "\n";
    return (soTestFail == 0) ? 0 : 1;
}
