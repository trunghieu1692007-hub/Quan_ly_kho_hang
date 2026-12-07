// Kiem thu 3 chuc nang moi: kiem ke, phan loai ABC, hang doi yeu cau (mang vong)
#include "../13.KiemKe.h"
#include "../14.PhanLoaiABC.h"
#include "../15.HangDoiYeuCau.h"
#include <cstdio>

int soDat = 0, soTest = 0;
void kiemTra(bool dk, const string& ten) {
    soTest++;
    if (dk) soDat++;
    else cout << "  SAI: " << ten << "\n";
}

MatHang taoMH(const string& ma, long long gia, int ton) {
    MatHang m; m.maHang = ma; m.tenHang = "Hang " + ma; m.donViTinh = "cai";
    m.donGia = gia; m.coHanSuDung = false; m.mucTonToiThieu = 0; m.soLuongTon = ton;
    return m;
}

void testKiemKe() {
    PhienKiemKe p;
    khoiTaoPhienKiemKe(p, 3);
    kiemTra(p.soDong == 0 && soDongLech(p) == 0, "phien rong");
    kiemTra(ghiSoDem(p, taoMH("A", 100, 10), 8), "ghi A");
    kiemTra(ghiSoDem(p, taoMH("B", 50, 5), 5), "ghi B");
    kiemTra(chenhLech(p.ds[0]) == -2 && chenhLech(p.ds[1]) == 0, "chenh lech A -2, B 0");
    kiemTra(soDongLech(p) == 1, "1 dong lech");
    kiemTra(ghiSoDem(p, taoMH("A", 100, 10), 13) && p.soDong == 2, "dem lai A: ghi de, khong them dong");
    kiemTra(chenhLech(p.ds[0]) == 3, "A sau ghi de +3");
    kiemTra(timDongKiemKe(p, "B") == 1 && timDongKiemKe(p, "Z") == -1, "tim dong");
    kiemTra(ghiSoDem(p, taoMH("C", 1, 0), 0), "ghi C (so 0)");
    kiemTra(!ghiSoDem(p, taoMH("D", 1, 0), 1), "bien ban day");
    giaiPhongPhienKiemKe(p);
    kiemTra(p.ds == nullptr, "giai phong");

}

void testABC() {
    // gia tri: 8000, 1000, 500, 300, 200, 0  -> tong 10000
    MatHang a[6] = { taoMH("C", 10, 50), taoMH("A", 100, 80), taoMH("Z", 1, 0),
                     taoMH("B", 10, 100), taoMH("D", 3, 100), taoMH("E", 2, 100) };
    MucABC kq[6];
    long long tong = phanLoaiABC(a, 6, kq);
    kiemTra(tong == 10000, "tong gia tri 10000");
    kiemTra(kq[0].mh.maHang == "A" && kq[0].nhom == 'A', "A 80% -> nhom A");
    kiemTra(kq[1].mh.maHang == "B" && kq[1].nhom == 'B', "cong don 90% -> B");
    kiemTra(kq[2].mh.maHang == "C" && kq[2].nhom == 'B', "cong don 95% -> B");
    kiemTra(kq[3].mh.maHang == "D" && kq[3].nhom == 'C', "98% -> C");
    kiemTra(kq[5].mh.maHang == "Z" && kq[5].nhom == 'C', "gia tri 0 -> C");
    // mot mat hang chiem 99% van la A
    MatHang b[2] = { taoMH("X", 1, 1), taoMH("Y", 99, 1) };
    MucABC kb[2];
    phanLoaiABC(b, 2, kb);
    kiemTra(kb[0].mh.maHang == "Y" && kb[0].nhom == 'A', "mat hang dau luon A");
    // tat ca ton = 0
    MatHang c[2] = { taoMH("P", 5, 0), taoMH("Q", 5, 0) };
    MucABC kc[2];
    kiemTra(phanLoaiABC(c, 2, kc) == 0 && kc[0].nhom == 'C' && kc[1].nhom == 'C', "het hang -> C");
}

void testHangDoi() {
    HangDoiYeuCau* q = new HangDoiYeuCau;
    khoiTaoHangDoiYeuCau(*q);
    YeuCauXuat yc, ra;
    yc.maHang = "H"; yc.soLuong = 1; yc.ngayYeuCau = {1, 1, 2026};
    kiemTra(hangDoiYeuCauRong(*q) && !layYeuCauDau(*q, ra) && !xemYeuCauDau(*q), "rong ban dau");
    for (int i = 0; i < MAX_YEU_CAU; ++i) { yc.maYeuCau = "Y" + to_string(i); themYeuCau(*q, yc); }
    kiemTra(hangDoiYeuCauDay(*q), "day sau MAX lan them");
    yc.maYeuCau = "THUA";
    kiemTra(!themYeuCau(*q, yc), "khong them khi day");
    // quay vong: lay 30, them 30, thu tu van dung
    bool ok = true;
    for (int i = 0; i < 30; ++i) { layYeuCauDau(*q, ra); if (ra.maYeuCau != "Y" + to_string(i)) ok = false; }
    for (int i = 0; i < 30; ++i) { yc.maYeuCau = "Z" + to_string(i); if (!themYeuCau(*q, yc)) ok = false; }
    kiemTra(ok && q->soPhanTu == MAX_YEU_CAU, "quay vong them duoc 30");
    kiemTra(coMaYeuCau(*q, "Z29") && !coMaYeuCau(*q, "Y5"), "tim ma trong hang doi vong");
    // luu va doc lai
    kiemTra(luuHangDoiYeuCau(*q, "yc_test.txt"), "luu file");
    HangDoiYeuCau* q2 = new HangDoiYeuCau;
    docHangDoiYeuCau(*q2, "yc_test.txt");
    kiemTra(q2->soPhanTu == MAX_YEU_CAU, "doc lai du so luong");
    ok = true;
    for (int i = 30; i < MAX_YEU_CAU; ++i) { layYeuCauDau(*q2, ra); if (ra.maYeuCau != "Y" + to_string(i)) ok = false; }
    for (int i = 0; i < 30; ++i) { layYeuCauDau(*q2, ra); if (ra.maYeuCau != "Z" + to_string(i)) ok = false; }
    kiemTra(ok && hangDoiYeuCauRong(*q2), "thu tu FIFO giu nguyen sau khi doc file");
    kiemTra(ra.soLuong == 1 && ra.ngayYeuCau.year == 2026, "du lieu dong cuoi dung");
    HangDoiYeuCau* q3 = new HangDoiYeuCau;
    kiemTra(!docHangDoiYeuCau(*q3, "khong_co_file_nay.txt") && hangDoiYeuCauRong(*q3), "khong co file -> rong");
    remove("yc_test.txt");
    delete q; delete q2; delete q3;
}

int main() {
    testKiemKe();
    testABC();
    testHangDoi();
    cout << "Ket qua: " << soDat << "/" << soTest << " dat\n";
    return soDat == soTest ? 0 : 1;
}
