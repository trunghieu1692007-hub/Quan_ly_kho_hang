// 11.KhoTong.cpp - Noi 8 module thanh mot kho thong nhat
#include "11.KhoTong.h"
#include <iostream>
using namespace std;

// ================= Ham noi bo =================

// Sinh ma phieu dang PN0001 / PX0002. Do phuc tap O(1).
static string sinhMaPhieu(KhoTong& kt, const string& tienTo) {
    kt.soThuTuPhieu++;
    string so = to_string(kt.soThuTuPhieu);
    while (so.length() < 4) so = "0" + so;
    return tienTo + so;
}

// Tim lo theo ma trong MOI hang doi. Tra ve hang doi chua lo (nullptr neu khong co).
// Do phuc tap O(tong so lo).
static NodeHangDoi* timHangDoiChuaLo(const KhoTong& kt, const string& maLo) {
    for (NodeHangDoi* h = kt.dsHangDoi; h != nullptr; h = h->next)
        for (NodeLo* p = h->q.front; p != nullptr; p = p->next)
            if (p->data.maLo == maLo) return h;
    return nullptr;
}

// Go 1 lo khoi hang doi theo ma lo (chi dung khi HOAN TAC phieu nhap).
// Hang doi chi cho lay o dau, nhung hoan tac phai go lo vua nhap (o cuoi),
// nen phai duyet danh sach lien ket. Do phuc tap O(so lo cua mat hang).
static bool goLoKhoiHangDoi(HangDoiLo& q, const string& maLo, LoHang& lo) {
    NodeLo* truoc = nullptr;
    NodeLo* p = q.front;
    while (p != nullptr && p->data.maLo != maLo) { truoc = p; p = p->next; }
    if (p == nullptr) return false;
    lo = p->data;
    if (truoc == nullptr) q.front = p->next; else truoc->next = p->next;
    if (q.rear == p) q.rear = truoc;
    delete p;
    q.soLo--;
    return true;
}

// ================= Khoi tao / giai phong =================

// Muc dich: khoi tao kho rong. Vao: so do kho chinh. Do phuc tap O(MAX_DAY*MAX_KE*MAX_TANG).
void ktKhoiTao(KhoTong& kt, const Kho& khoChinh) {
    khoiTaoCay(kt.cayMH);
    kt.dsHangDoi = nullptr;
    khoiTaoSoDo(kt.soDo, khoChinh);
    for (int d = 0; d < MAX_DAY; d++)
        for (int k = 0; k < MAX_KE; k++)
            khoiTaoChong(kt.chong[d][k], kt.soDo.soTang);   // chong cao toi da = so tang
    khoiTaoLichSu(kt.lichSu);
    khoiTaoStackHoanTac(kt.hoanTac);
    khoiTaoDoThi(kt.doThi);
    themKhoVaoDoThi(kt.doThi, khoChinh);
    kt.homNay = {1, 1, 2026};
    kt.soThuTuPhieu = 0;
}

// Muc dich: giai phong moi node da cap phat. Do phuc tap O(tong so phan tu).
void ktGiaiPhong(KhoTong& kt) {
    giaiPhongCay(kt.cayMH);
    while (kt.dsHangDoi != nullptr) {
        NodeHangDoi* xoa = kt.dsHangDoi;
        kt.dsHangDoi = xoa->next;
        giaiPhongHangDoi(xoa->q);
        delete xoa;
    }
    for (int d = 0; d < MAX_DAY; d++)
        for (int k = 0; k < MAX_KE; k++) giaiPhongChong(kt.chong[d][k]);
    giaiPhongStackHoanTac(kt.hoanTac);
    giaiPhongLichSu(kt.lichSu);
    giaiPhongDoThi(kt.doThi);
}

// ================= Mat hang =================

// Muc dich: lay hang doi lo cua 1 mat hang. Ra: nullptr neu chua co.
// Do phuc tap O(so mat hang) - duyet danh sach lien ket.
HangDoiLo* ktLayHangDoi(KhoTong& kt, const string& maHang) {
    for (NodeHangDoi* h = kt.dsHangDoi; h != nullptr; h = h->next)
        if (h->maHang == maHang) return &h->q;
    return nullptr;
}

// Muc dich: them mat hang moi (ton ban dau = 0, ton chi tang qua nhap lo).
// Do phuc tap O(log n) chen AVL + O(1) them hang doi vao dau danh sach.
KetQuaKho ktThemMatHang(KhoTong& kt, MatHang mh) {
    if (mh.maHang.empty() || mh.tenHang.empty() || mh.donGia < 0 || mh.mucTonToiThieu < 0)
        return KT_DU_LIEU_SAI;
    mh.soLuongTon = 0;
    if (!themMatHang(kt.cayMH, mh)) return KT_TRUNG_MA;
    NodeHangDoi* h = new NodeHangDoi;
    h->maHang = mh.maHang;
    khoiTaoHangDoi(h->q);
    h->next = kt.dsHangDoi;
    kt.dsHangDoi = h;
    return KT_OK;
}

// Muc dich: sua thong tin (giu nguyen so luong ton). Do phuc tap O(log n).
KetQuaKho ktSuaMatHang(KhoTong& kt, const MatHang& mh) {
    MatHang* cu = timMatHang(kt.cayMH, mh.maHang);
    if (cu == nullptr) return KT_KHONG_CO_MAT_HANG;
    if (mh.tenHang.empty() || mh.donGia < 0 || mh.mucTonToiThieu < 0) return KT_DU_LIEU_SAI;
    MatHang moi = mh;
    moi.soLuongTon = cu->soLuongTon;
    suaMatHang(kt.cayMH, moi);
    return KT_OK;
}

// Muc dich: xoa mat hang va cac lo cua no. Xoa stack hoan tac vi phieu cu khong con hop le.
// Do phuc tap O(log n + so mat hang + so lo).
KetQuaKho ktXoaMatHang(KhoTong& kt, const string& maHang) {
    if (!xoaMatHang(kt.cayMH, maHang)) return KT_KHONG_CO_MAT_HANG;
    NodeHangDoi* truoc = nullptr;
    NodeHangDoi* h = kt.dsHangDoi;
    while (h != nullptr && h->maHang != maHang) { truoc = h; h = h->next; }
    if (h != nullptr) {
        if (truoc == nullptr) kt.dsHangDoi = h->next; else truoc->next = h->next;
        giaiPhongHangDoi(h->q);
        delete h;
    }
    giaiPhongStackHoanTac(kt.hoanTac);
    return KT_OK;
}

// ================= Nhap / xuat / hoan tac =================

// Muc dich: nhap 1 lo: them vao cuoi hang doi, cong ton, ghi phieu PN, day vao stack hoan tac.
// Do phuc tap O(log n + so mat hang + tong so lo) (kiem tra trung ma lo toan kho).
KetQuaKho ktNhapLo(KhoTong& kt, const LoHang& lo) {
    MatHang* mh = timMatHang(kt.cayMH, lo.maHang);
    if (mh == nullptr) return KT_KHONG_CO_MAT_HANG;
    if (lo.maLo.empty() || lo.soLuong <= 0) return KT_DU_LIEU_SAI;
    if (timHangDoiChuaLo(kt, lo.maLo) != nullptr) return KT_TRUNG_MA_LO;
    HangDoiLo* q = ktLayHangDoi(kt, lo.maHang);
    nhapLoVaoHangDoi(*q, lo);
    mh->soLuongTon += lo.soLuong;

    PhieuNhapXuat p;
    p.maPhieu = sinhMaPhieu(kt, "PN");
    p.maLo = lo.maLo;
    p.maKho = kt.soDo.maKho;
    p.maKhoDich = "";
    p.loaiPhieu = "NHAP";
    p.ngayLap = kt.homNay;
    p.soLuong = lo.soLuong;
    p.daHoanTac = false;
    dayPhieuHoanTac(kt.hoanTac, themPhieu(kt.lichSu, p));
    return KT_OK;
}

// Muc dich: xuat theo FIFO (lo nhap truoc xuat truoc), tru ton, ghi phieu PX.
// Phieu xuat KHONG hoan tac duoc (lo da bi tach / xoa), nen xoa stack hoan tac.
// Do phuc tap O(log n + so mat hang + so lo bi lay ra).
KetQuaKho ktXuatHang(KhoTong& kt, const string& maHang, int soLuong) {
    MatHang* mh = timMatHang(kt.cayMH, maHang);
    if (mh == nullptr) return KT_KHONG_CO_MAT_HANG;
    if (soLuong <= 0) return KT_DU_LIEU_SAI;
    HangDoiLo* q = ktLayHangDoi(kt, maHang);
    if (mh->soLuongTon < soLuong || tongTonHangDoi(*q) < soLuong) return KT_KHONG_DU_TON;

    string loDau = q->front->data.maLo;          // ghi lo dau tien bi xuat vao phieu
    int daXuat = xuatKhoFIFO(*q, soLuong);
    mh->soLuongTon -= daXuat;

    PhieuNhapXuat p;
    p.maPhieu = sinhMaPhieu(kt, "PX");
    p.maLo = loDau;
    p.maKho = kt.soDo.maKho;
    p.maKhoDich = "";
    p.loaiPhieu = "XUAT";
    p.ngayLap = kt.homNay;
    p.soLuong = daXuat;
    p.daHoanTac = false;
    themPhieu(kt.lichSu, p);
    giaiPhongStackHoanTac(kt.hoanTac);
    return KT_OK;
}

// Muc dich: hoan tac phieu nhap gan nhat: go lo khoi hang doi, tru lai ton.
// Ra: phieuDaHoanTac (de in). Do phuc tap O(tong so lo + log n).
KetQuaKho ktHoanTac(KhoTong& kt, PhieuNhapXuat& phieuDaHoanTac) {
    NodePhieu* np = hoanTacPhieuGanNhat(kt.hoanTac);
    if (np == nullptr) return KT_KHONG_CO_GI_DE_HOAN_TAC;
    NodeHangDoi* h = timHangDoiChuaLo(kt, np->data.maLo);
    LoHang lo;
    if (h == nullptr || !goLoKhoiHangDoi(h->q, np->data.maLo, lo)) {
        np->data.daHoanTac = false;           // khong tim thay lo: khong doi gi
        return KT_KHONG_CO_GI_DE_HOAN_TAC;
    }
    MatHang* mh = timMatHang(kt.cayMH, lo.maHang);
    if (mh != nullptr) mh->soLuongTon -= lo.soLuong;
    phieuDaHoanTac = np->data;
    return KT_OK;
}

// Muc dich: them phieu doc tu file vao lich su (khong dua vao stack). O(1).
void ktThemPhieuLichSu(KhoTong& kt, const PhieuNhapXuat& p) {
    themPhieu(kt.lichSu, p);
    kt.soThuTuPhieu++;
}

// ================= Pallet / vi tri =================
// Quy uoc: nguoi dung nhap day/ke tu 1. Module 3 (chong) dem tang tu 1,
// module 4 (so do) dem tu 0 -> kho tong doi: o so do = (day-1, ke-1, tang-1).

// Muc dich: xep pallet len dinh chong tai (day, ke), dong thoi danh dau o tren so do.
// Do phuc tap O(D*K*T) (kiem tra trung ma pallet tren so do).
KetQuaKho ktXepPallet(KhoTong& kt, Pallet p) {
    int d = p.day - 1, k = p.ke - 1;
    if (!oHopLe(kt.soDo, d, k, 0)) return KT_SAI_VI_TRI;
    if (p.maPallet.empty() || p.soLuong <= 0) return KT_DU_LIEU_SAI;
    int a, b, c;
    if (timViTriPallet(kt.soDo, p.maPallet, a, b, c)) return KT_TRUNG_MA;
    ChongPallet& st = kt.chong[d][k];
    p.maKho = kt.soDo.maKho;
    if (!xepLenChong(st, p)) return KT_CHONG_DAY;
    datPallet(kt.soDo, d, k, st.top->data.tang - 1, p.maPallet);
    return KT_OK;
}

// Muc dich: lay pallet tren dinh chong (LIFO), giai phong o tren so do. O(1).
KetQuaKho ktLayPallet(KhoTong& kt, int day, int ke, Pallet& p) {
    int d = day - 1, k = ke - 1;
    if (!oHopLe(kt.soDo, d, k, 0)) return KT_SAI_VI_TRI;
    if (!layRaKhoiChong(kt.chong[d][k], p)) return KT_CHONG_RONG;
    giaiPhongO(kt.soDo, d, k, p.tang - 1);
    return KT_OK;
}

// ================= Canh bao / bao cao =================

// Muc dich: quet han dung cua MOI mat hang co HSD (moi mat hang in 1 bang). Do phuc tap O(tong so lo).
void ktCanhBaoHetHan(const KhoTong& kt, int soNgayCanhBao) {
    bool coLo = false;
    for (NodeHangDoi* h = kt.dsHangDoi; h != nullptr; h = h->next) {
        if (hangDoiRong(h->q) || h->q.front->data.hanSuDung.year == 0) continue;  // khong co HSD
        coLo = true;
        quetCanhBaoHetHan(h->q, kt.homNay, soNgayCanhBao);
    }
    if (!coLo) cout << "Kho chua co lo hang nao co han su dung.\n";
}

// Muc dich: chep moi mat hang ra mang (da tang dan theo ma). Do phuc tap O(n).
int ktLayMangMatHang(const KhoTong& kt, MatHang ds[]) {
    return layTatCaMatHang(kt.cayMH, ds, MAX_MAT_HANG);
}

const char* ktThongBao(KetQuaKho kq) {
    switch (kq) {
        case KT_OK: return "Thanh cong.";
        case KT_KHONG_CO_MAT_HANG: return "Loi: khong co mat hang nay.";
        case KT_TRUNG_MA: return "Loi: ma da ton tai.";
        case KT_DU_LIEU_SAI: return "Loi: du lieu khong hop le.";
        case KT_KHONG_DU_TON: return "Loi: ton kho khong du.";
        case KT_TRUNG_MA_LO: return "Loi: ma lo da ton tai.";
        case KT_SAI_VI_TRI: return "Loi: vi tri ngoai so do kho.";
        case KT_CHONG_DAY: return "Loi: chong pallet da day.";
        case KT_CHONG_RONG: return "Loi: o nay khong co pallet.";
        case KT_KHONG_CO_GI_DE_HOAN_TAC: return "Khong co phieu nhap nao de hoan tac.";
    }
    return "";
}
