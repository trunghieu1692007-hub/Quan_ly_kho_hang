#include "6.CanhBao.h"
#include <iostream>
#include <string>

using namespace std;

static void kiemTra(bool dieuKien, const string& tenTest, int& tongTest, int& soDat) {
    tongTest++;
    if (dieuKien) {
        soDat++;
        cout << "[DAT]      " << tenTest << "\n";
    } else {
        cout << "[THAT BAI] " << tenTest << "\n";
    }
}

static void chayTestTuDong() {
    int tongTest = 0;
    int soDat = 0;
    ngay homNay = { 1, 12, 2026 };

    cout << "\n===== CHAY TEST TU DONG CANH BAO (BINH THUONG / BIEN / LOI) =====\n";

    kiemTra(soNgayDenHan(homNay, { 10, 12, 2026 }) == 9,
            "[Binh thuong] Tinh so ngay den han con 9 ngay", tongTest, soDat);
    kiemTra(soNgayDenHan(homNay, { 1, 12, 2026 }) == 0,
            "[Bien] Han dung ngay hom nay -> 0 ngay", tongTest, soDat);
    kiemTra(soNgayDenHan({ 28, 2, 2024 }, { 1, 3, 2024 }) == 2,
            "[Bien] Qua thang 2 nam nhuan 2024 -> 2 ngay", tongTest, soDat);
    kiemTra(soNgayDenHan({ 31, 12, 2026 }, { 1, 1, 2027 }) == 1,
            "[Bien] Chuyen giao sang nam moi -> 1 ngay", tongTest, soDat);
    kiemTra(soNgayDenHan(homNay, { 25, 11, 2026 }) == -6,
            "[Loi] Han trong qua khu tra ve so am (-6)", tongTest, soDat);

    LoHang loSapHet     = { "LO01", "MH01", 20, { 1, 11, 2026 }, { 5, 12, 2026 } };
    LoHang loConDai     = { "LO02", "MH01", 50, { 1, 11, 2026 }, { 25, 12, 2026 } };
    LoHang loDungHomNay = { "LO03", "MH02", 10, { 1, 11, 2026 }, { 1, 12, 2026 } };
    LoHang loDungNguong = { "LO04", "MH02", 10, { 1, 11, 2026 }, { 8, 12, 2026 } };
    LoHang loVuotNguong = { "LO05", "MH02", 10, { 1, 11, 2026 }, { 9, 12, 2026 } };
    LoHang loKhongHSD   = { "LO06", "MH03", 100, { 1, 11, 2026 }, { 0, 0, 0 } };
    LoHang loQuaHan     = { "LO07", "MH04", 5, { 1, 10, 2026 }, { 30, 11, 2026 } };

    kiemTra(sapHetHan(loSapHet, homNay, 7) == true && sapHetHan(loConDai, homNay, 7) == false,
            "[Binh thuong] Kiem tra sapHetHan trong va ngoai nguong", tongTest, soDat);
    kiemTra(sapHetHan(loDungHomNay, homNay, 7) == true && sapHetHan(loDungNguong, homNay, 7) == true,
            "[Bien] Con 0 ngay hoac dung bang nguong 7 ngay -> true", tongTest, soDat);
    kiemTra(sapHetHan(loVuotNguong, homNay, 7) == false && sapHetHan(loKhongHSD, homNay, 7) == false,
            "[Bien] Vuot nguong 1 ngay hoac khong co HSD -> false", tongTest, soDat);
    kiemTra(sapHetHan(loQuaHan, homNay, 7) == false && sapHetHan(loSapHet, homNay, -3) == false,
            "[Loi] Da qua han hoac nguong canh bao am -> false", tongTest, soDat);

    kiemTra(daHetHan(loQuaHan, homNay) == true && daHetHan(loSapHet, homNay) == false,
            "[Binh thuong] Kiem tra daHetHan", tongTest, soDat);
    kiemTra(daHetHan(loDungHomNay, homNay) == false && daHetHan(loKhongHSD, homNay) == false,
            "[Bien] Dung han hom nay hoac khong co HSD -> false", tongTest, soDat);

    MatHang mhThap = { "MH01", "Sua", "Hop", 20000, true, 10, 4 };
    MatHang mhDu   = { "MH02", "Banh", "Goi", 15000, true, 10, 25 };
    MatHang mhBang = { "MH03", "Keo", "Goi", 10000, false, 10, 10 };
    MatHang mhAm   = { "MH04", "Nuoc", "Chai", 8000, false, 10, -2 };

    kiemTra(tonThap(mhThap) == true && tonThap(mhDu) == false,
            "[Binh thuong] Kiem tra tonThap", tongTest, soDat);
    kiemTra(tonThap(mhBang) == false,
            "[Bien] So luong ton bang dung muc toi thieu -> false", tongTest, soDat);
    kiemTra(tonThap(mhAm) == true,
            "[Loi] Du lieu ton kho bi am -> true", tongTest, soDat);

    HangDoiLo qRong = { nullptr, nullptr, 0 };
    quetCanhBaoHetHan(qRong, homNay, 7);
    CayMatHang cayRong = { nullptr, 0 };
    quetCanhBaoTonThap(cayRong);
    kiemTra(true,
            "[Loi] Quet hang doi rong va cay rong khong bi crash", tongTest, soDat);

    cout << "===== KET QUA: " << soDat << "/" << tongTest << " TEST DAT =====\n";
}

int main() {
    LoHang dsLo[4] = {
        { "LO01", "MH01", 20,  { 1, 11, 2026 }, { 5, 12, 2026 } },
        { "LO02", "MH01", 50,  { 1, 11, 2026 }, { 25, 12, 2026 } },
        { "LO03", "MH02", 15,  { 1, 10, 2026 }, { 28, 11, 2026 } },
        { "LO04", "MH03", 100, { 1, 11, 2026 }, { 0, 0, 0 } }
    };
    NodeLo n4 = { dsLo[3], nullptr };
    NodeLo n3 = { dsLo[2], &n4 };
    NodeLo n2 = { dsLo[1], &n3 };
    NodeLo n1 = { dsLo[0], &n2 };
    HangDoiLo q = { &n1, &n4, 4 };

    MatHang dsMH[4] = {
        { "MH01", "Sua tuoi", "Hop", 25000, true,  10, 4 },
        { "MH02", "Banh quy", "Goi", 15000, true,  10, 25 },
        { "MH03", "Keo deo",  "Goi", 10000, false, 10, 10 },
        { "MH04", "Mi tom",   "Goi", 5000,  true,  20, 7 }
    };
    NodeMatHang m4 = { dsMH[3], nullptr, nullptr, 1 };
    NodeMatHang m3 = { dsMH[2], nullptr, &m4, 2 };
    NodeMatHang m1 = { dsMH[0], nullptr, nullptr, 1 };
    NodeMatHang m2 = { dsMH[1], &m1, &m3, 3 };
    CayMatHang cay = { &m2, 4 };

    int chon;
    do {
        cout << "\n================ MENU TEST CANH BAO ================\n";
        cout << "1. Tinh so ngay den han cua tung lo (soNgayDenHan)\n";
        cout << "2. Kiem tra lo sap het han (sapHetHan)\n";
        cout << "3. Kiem tra lo da het han (daHetHan)\n";
        cout << "4. Kiem tra ton thap tung mat hang (tonThap)\n";
        cout << "5. Quet canh bao het han (quetCanhBaoHetHan)\n";
        cout << "6. Quet canh bao ton kho thap (quetCanhBaoTonThap)\n";
        cout << "7. Chay bo test case tu dong (Binh thuong / Bien / Loi)\n";
        cout << "0. Thoat\n";
        cout << "====================================================\n";
        cout << "Nhap lua chon cua ban: ";
        cin >> chon;

        switch (chon) {
                       case 1: {
                ngay homNay;
                cout << "Nhap ngay hom nay (ngay thang nam, VD: 1 12 2026): ";
                cin >> homNay.date >> homNay.month >> homNay.year;
                cout << "\n>> So ngay den han cua cac lo co HSD:\n";
                for (int i = 0; i < 4; i++) {
                    if (dsLo[i].hanSuDung.year == 0) continue;
                    cout << " - " << dsLo[i].maLo << " (" << dsLo[i].maHang << "): "
                         << soNgayDenHan(homNay, dsLo[i].hanSuDung) << " ngay\n";
                }
                break;
            }
            case 2: {
                ngay homNay;
                int nguong;
                cout << "Nhap ngay hom nay (ngay thang nam, VD: 1 12 2026): ";
                cin >> homNay.date >> homNay.month >> homNay.year;
                cout << "Nhap so ngay canh bao (VD: 7): ";
                cin >> nguong;
                cout << "\n>> Ket qua sapHetHan:\n";
                for (int i = 0; i < 4; i++) {
                    if (dsLo[i].hanSuDung.year == 0) continue;
                    cout << " - " << dsLo[i].maLo << ": ";
                    if (nguong < 0) {
                        cout << "FALSE\n";
                    } else if (sapHetHan(dsLo[i], homNay, nguong)) {
                        cout << "Gan het han\n";
                    } else if (daHetHan(dsLo[i], homNay)) {
                        cout << "Da qua han\n";
                    } else {
                        cout << "Chua het han\n";
                    }
                }
                break;
            }
                        case 3: {
                ngay homNay;
                cout << "Nhap ngay hom nay (ngay thang nam, VD: 1 12 2026): ";
                cin >> homNay.date >> homNay.month >> homNay.year;
                cout << "\n>> Cac lo hang da het han:\n";
                bool coLoHetHan = false;
                for (int i = 0; i < 4; i++) {
                    if (daHetHan(dsLo[i], homNay)) {
                        coLoHetHan = true;
                        cout << " - " << dsLo[i].maLo << " (" << dsLo[i].maHang << "): Da qua han\n";
                    }
                }
                if (!coLoHetHan) {
                    cout << ">> Khong co lo hang nao da het han.\n";
                }
                break;
            }
            case 4:
                cout << "\n>> Ket qua tonThap:\n";
                for (int i = 0; i < 4; i++) {
                    cout << " - " << dsMH[i].maHang << " (" << dsMH[i].tenHang << "): "
                         << "Ton = " << dsMH[i].soLuongTon << " / Toi thieu = " << dsMH[i].mucTonToiThieu
                         << " -> " << (tonThap(dsMH[i]) ? "TRUE (Ton thap)" : "FALSE (An toan)") << "\n";
                }
                break;
            case 5: {
                ngay homNay;
                int nguong;
                cout << "Nhap ngay hom nay (ngay thang nam, VD: 1 12 2026): ";
                cin >> homNay.date >> homNay.month >> homNay.year;
                cout << "Nhap so ngay canh bao (VD: 7): ";
                cin >> nguong;
                quetCanhBaoHetHan(q, homNay, nguong);
                break;
            }
            case 6:
                quetCanhBaoTonThap(cay);
                break;
            case 7:
                chayTestTuDong();
                break;
            case 0:
                cout << ">> Da thoat chuong trinh test.\n";
                break;
            default:
                cout << ">> Lua chon khong hop le, vui long nhap lai!\n";
        }
    } while (chon != 0);

    return 0;
}