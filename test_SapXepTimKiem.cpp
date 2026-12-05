#include "7.SapXepTimKiem.h"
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

static MatHang taoMH(const string& ma, const string& ten, long long gia, int toiThieu, int ton) {
    MatHang mh;
    mh.maHang = ma;
    mh.tenHang = ten;
    mh.donViTinh = "Cai";
    mh.donGia = gia;
    mh.coHanSuDung = false;
    mh.mucTonToiThieu = toiThieu;
    mh.soLuongTon = ton;
    return mh;
}

static void chayTestTuDong() {
    int tongTest = 0;
    int soDat = 0;

    cout << "\n===== CHAY TEST TU DONG (BINH THUONG / BIEN / LOI) =====\n";

    MatHang ds1[4] = {
        taoMH("MH03", "Chuot", 200000, 5, 15),
        taoMH("MH01", "Ban phim", 500000, 5, 10),
        taoMH("MH04", "Tai nghe", 350000, 3, 8),
        taoMH("MH02", "Man hinh", 3000000, 2, 5)
    };
    sapXepTheoMa(ds1, 4);
    kiemTra(ds1[0].maHang == "MH01" && ds1[3].maHang == "MH04",
            "[Binh thuong] Sap xep theo ma tang dan", tongTest, soDat);

    MatHang dsMot[1] = { taoMH("MH01", "Ban phim", 500000, 5, 10) };
    sapXepTheoMa(dsMot, 1);
    kiemTra(dsMot[0].maHang == "MH01",
            "[Bien] Mang 1 phan tu", tongTest, soDat);

    sapXepTheoMa(ds1, 0);
    sapXepTheoMa(ds1, -5);
    kiemTra(true,
            "[Loi] Mang rong (n = 0) hoac n am khong bi crash", tongTest, soDat);

    sapXepTheoTen(ds1, 4);
    kiemTra(ds1[0].tenHang == "Ban phim" && ds1[3].tenHang == "Tai nghe",
            "[Binh thuong] Sap xep theo ten tang dan", tongTest, soDat);

    sapXepTheoTon(ds1, 4);
    kiemTra(ds1[0].soLuongTon == 15 && ds1[3].soLuongTon == 5,
            "[Binh thuong] Sap xep theo ton giam dan", tongTest, soDat);

    sapXepTheoDonGia(ds1, 4);
    kiemTra(ds1[0].donGia == 3000000 && ds1[3].donGia == 200000,
            "[Binh thuong] Sap xep theo don gia giam dan", tongTest, soDat);

    sapXepTheoMa(ds1, 4);
    kiemTra(timNhiPhanTheoMa(ds1, 4, "MH02") == 1,
            "[Binh thuong] Tim nhi phan thay MH02", tongTest, soDat);
    kiemTra(timNhiPhanTheoMa(ds1, 4, "MH01") == 0 && timNhiPhanTheoMa(ds1, 4, "MH04") == 3,
            "[Bien] Tim nhi phan o dau va cuoi mang", tongTest, soDat);
    kiemTra(timNhiPhanTheoMa(ds1, 4, "MH99") == -1 && timNhiPhanTheoMa(ds1, 0, "MH01") == -1,
            "[Loi] Tim ma khong ton tai hoac mang rong tra ve -1", tongTest, soDat);

    kiemTra(timTheoTen(ds1, 4, "Chuot") != -1,
            "[Binh thuong] Tim tuyen tinh theo ten", tongTest, soDat);
    kiemTra(timTheoTen(ds1, 4, "KhongCo") == -1 && timTheoTen(ds1, -1, "Chuot") == -1,
            "[Loi] Tim ten khong ton tai hoac n am tra ve -1", tongTest, soDat);

    cout << "===== KET QUA: " << soDat << "/" << tongTest << " TEST DAT =====\n";
}

int main() {
    int n = 5;
    MatHang ds[100] = {
        taoMH("MH03", "Chuot khong day", 250000, 5, 15),
        taoMH("MH01", "Ban phim co", 850000, 5, 10),
        taoMH("MH05", "Lot chuot", 80000, 10, 40),
        taoMH("MH04", "Tai nghe gaming", 550000, 3, 8),
        taoMH("MH02", "Man hinh 24 inch", 3200000, 2, 5)
    };

    int chon;
    do {
        cout << "\n================ MENU TEST SAP XEP & TIM KIEM ================\n";
        cout << "1. In danh sach mat hang hien tai\n";
        cout << "2. Sap xep tang dan theo MA HANG\n";
        cout << "3. Sap xep tang dan theo TEN HANG\n";
        cout << "4. Sap xep giam dan theo SO LUONG TON\n";
        cout << "5. Sap xep giam dan theo DON GIA\n";
        cout << "6. Tim kiem nhi phan theo MA HANG\n";
        cout << "7. Tim kiem tuyen tinh theo TEN HANG\n";
        cout << "8. Chay bo test case tu dong (Binh thuong / Bien / Loi)\n";
        cout << "0. Thoat\n";
        cout << "==============================================================\n";
        cout << "Nhap lua chon cua ban: ";
        cin >> chon;

        switch (chon) {
            case 1:
                inMangMatHang(ds, n);
                break;
            case 2:
                sapXepTheoMa(ds, n);
                cout << ">> Da sap xep tang dan theo ma hang!\n";
                inMangMatHang(ds, n);
                break;
            case 3:
                sapXepTheoTen(ds, n);
                cout << ">> Da sap xep tang dan theo ten hang!\n";
                inMangMatHang(ds, n);
                break;
            case 4:
                sapXepTheoTon(ds, n);
                cout << ">> Da sap xep giam dan theo so luong ton!\n";
                inMangMatHang(ds, n);
                break;
            case 5:
                sapXepTheoDonGia(ds, n);
                cout << ">> Da sap xep giam dan theo don gia!\n";
                inMangMatHang(ds, n);
                break;
            case 6: {
                sapXepTheoMa(ds, n);
                string ma;
                cout << "Nhap ma hang can tim (VD: MH01): ";
                getline(cin >> ws, ma);
                int vt = timNhiPhanTheoMa(ds, n, ma);
                if (vt != -1) {
                    cout << ">> Tim thay tai vi tri [" << vt << "]: "
                         << ds[vt].maHang << " - " << ds[vt].tenHang
                         << " | Gia: " << ds[vt].donGia
                         << " | Ton: " << ds[vt].soLuongTon << "\n";
                } else {
                    cout << ">> Khong tim thay ma hang '" << ma << "'!\n";
                }
                break;
            }
            case 7: {
                string ten;
                cout << "Nhap ten hang can tim (VD: Chuot khong day): ";
                getline(cin >> ws, ten);
                int vt = timTheoTen(ds, n, ten);
                if (vt != -1) {
                    cout << ">> Tim thay tai vi tri [" << vt << "]: "
                         << ds[vt].maHang << " - " << ds[vt].tenHang
                         << " | Gia: " << ds[vt].donGia
                         << " | Ton: " << ds[vt].soLuongTon << "\n";
                } else {
                    cout << ">> Khong tim thay mat hang '" << ten << "'!\n";
                }
                break;
            }
            case 8:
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