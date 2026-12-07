// 2.QuanLyMatHang.cpp - Chuc nang 1: Quan ly mat hang bang cay AVL theo ma hang
// Cay AVL (sach muc 6.3): cay nhi phan tim kiem tu can bang,
// moi node co |chieu cao trai - chieu cao phai| <= 1 nen cay luon thap.
#include "2.QuanLyMatHang.h"
#include <iomanip>
#include <iostream>

// ============================================================
// ----- Ham ho tro can bang -----
// ============================================================

// Muc dich: lay chieu cao cua node.
// Vao: n (co the nullptr). Ra: chieu cao, 0 neu n rong.
int chieuCaoNode(const NodeMatHang* n) {
    if (n == nullptr) return 0;
    return n->chieuCao;
}

// Muc dich: tinh lai chieu cao node tu hai con.
// Vao: n. Ra: khong (sua n->chieuCao).
void capNhatChieuCao(NodeMatHang* n) {
    if (n == nullptr) return;
    int caoTrai = chieuCaoNode(n->trai);
    int caoPhai = chieuCaoNode(n->phai);
    n->chieuCao = 1 + (caoTrai > caoPhai ? caoTrai : caoPhai);
}

// Muc dich: he so can bang = cao(trai) - cao(phai).
// Vao: n. Ra: so nguyen; > 1 lech trai, < -1 lech phai.
int heSoCanBang(const NodeMatHang* n) {
    if (n == nullptr) return 0;
    return chieuCaoNode(n->trai) - chieuCaoNode(n->phai);
}

// Muc dich: xoay phai quanh y (sua truong hop lech trai-trai).
//   Truoc: y(x(A, B), C)   ==>   Sau: x(A, y(B, C))
//   (B la cay con phai cua x, chuyen sang lam con trai cua y)
// Vao: y (co con trai). Ra: goc moi x.
NodeMatHang* xoayPhai(NodeMatHang* y) {
    NodeMatHang* x = y->trai;
    NodeMatHang* B = x->phai;
    x->phai = y;
    y->trai = B;
    capNhatChieuCao(y);   // y o duoi nen cap nhat truoc
    capNhatChieuCao(x);
    return x;
}

// Muc dich: xoay trai quanh x (sua truong hop lech phai-phai). Doi xung voi xoayPhai.
// Vao: x (co con phai). Ra: goc moi y.
NodeMatHang* xoayTrai(NodeMatHang* x) {
    NodeMatHang* y = x->phai;
    NodeMatHang* B = y->trai;
    y->trai = x;
    x->phai = B;
    capNhatChieuCao(x);
    capNhatChieuCao(y);
    return y;
}

// Muc dich: can bang lai node n sau khi them/xoa o cay con.
// 4 truong hop:
//   LL: lech trai, con trai lech trai/bang  -> xoay phai
//   LR: lech trai, con trai lech phai       -> xoay trai con trai, roi xoay phai
//   RR: lech phai, con phai lech phai/bang  -> xoay trai
//   RL: lech phai, con phai lech trai       -> xoay phai con phai, roi xoay trai
// Vao: n. Ra: goc moi cua cay con.
NodeMatHang* canBangNode(NodeMatHang* n) {
    if (n == nullptr) return nullptr;
    capNhatChieuCao(n);
    int hs = heSoCanBang(n);

    if (hs > 1) {                                   // lech trai
        if (heSoCanBang(n->trai) < 0)               // LR
            n->trai = xoayTrai(n->trai);
        return xoayPhai(n);                         // LL
    }
    if (hs < -1) {                                  // lech phai
        if (heSoCanBang(n->phai) > 0)               // RL
            n->phai = xoayPhai(n->phai);
        return xoayTrai(n);                         // RR
    }
    return n;                                       // da can bang
}

// ============================================================
// ----- Ham de quy -----
// ============================================================

// Muc dich: chen mat hang vao cay con goc, giu tinh chat AVL.
// Vao: goc, mh; themDuoc (ra) = false neu trung ma.
// Ra: goc moi cua cay con.
NodeMatHang* themNode(NodeMatHang* goc, const MatHang& mh, bool& themDuoc) {
    if (goc == nullptr) {                           // vi tri trong -> tao node moi
        NodeMatHang* moi = new NodeMatHang;
        moi->data = mh;
        moi->trai = nullptr;
        moi->phai = nullptr;
        moi->chieuCao = 1;
        themDuoc = true;
        return moi;
    }
    if (mh.maHang < goc->data.maHang)
        goc->trai = themNode(goc->trai, mh, themDuoc);
    else if (mh.maHang > goc->data.maHang)
        goc->phai = themNode(goc->phai, mh, themDuoc);
    else {                                          // trung ma: khong them
        themDuoc = false;
        return goc;
    }
    return canBangNode(goc);                        // can bang tren duong quay lui
}

// Muc dich: tim node co ma nho nhat (trai nhat) trong cay con.
// Vao: goc. Ra: con tro node, nullptr neu rong.
NodeMatHang* timNodeNhoNhat(NodeMatHang* goc) {
    if (goc == nullptr) return nullptr;
    while (goc->trai != nullptr) goc = goc->trai;
    return goc;
}

// Muc dich: xoa node co maHang khoi cay con, giu tinh chat AVL.
// 3 truong hop: node la, node 1 con, node 2 con (thay bang node nho nhat ben phai).
// Vao: goc, maHang; xoaDuoc (ra). Ra: goc moi.
NodeMatHang* xoaNode(NodeMatHang* goc, const string& maHang, bool& xoaDuoc) {
    if (goc == nullptr) {                           // khong tim thay
        xoaDuoc = false;
        return nullptr;
    }
    if (maHang < goc->data.maHang)
        goc->trai = xoaNode(goc->trai, maHang, xoaDuoc);
    else if (maHang > goc->data.maHang)
        goc->phai = xoaNode(goc->phai, maHang, xoaDuoc);
    else {
        xoaDuoc = true;
        if (goc->trai == nullptr || goc->phai == nullptr) {
            // 0 hoac 1 con: noi con (neu co) len thay cho goc
            NodeMatHang* con = (goc->trai != nullptr) ? goc->trai : goc->phai;
            delete goc;
            return con;                             // con da can bang san
        }
        // 2 con: chep du lieu node ke tiep (nho nhat ben phai) len, roi xoa node do
        NodeMatHang* keTiep = timNodeNhoNhat(goc->phai);
        goc->data = keTiep->data;
        bool tam;
        goc->phai = xoaNode(goc->phai, keTiep->data.maHang, tam);
    }
    return canBangNode(goc);
}

// Muc dich: tim node theo ma (tim kiem tren BST).
// Vao: goc, maHang. Ra: node hoac nullptr.
NodeMatHang* timNode(NodeMatHang* goc, const string& maHang) {
    while (goc != nullptr) {
        if (maHang == goc->data.maHang) return goc;
        if (maHang < goc->data.maHang) goc = goc->trai;
        else goc = goc->phai;
    }
    return nullptr;
}

// Muc dich: duyet giua (trai - goc - phai) -> ma hang tang dan, chep vao mang ds.
// Vao: goc, ds, dem (vao/ra), toiDa. Ra: khong.
void duyetGiua(const NodeMatHang* goc, MatHang ds[], int& dem, int toiDa) {
    if (goc == nullptr || dem >= toiDa) return;
    duyetGiua(goc->trai, ds, dem, toiDa);
    if (dem < toiDa) {
        ds[dem] = goc->data;
        dem++;
    }
    duyetGiua(goc->phai, ds, dem, toiDa);
}

// Muc dich: giai phong toan bo cay con (duyet sau: xoa con truoc, goc sau).
// Vao: goc. Ra: khong.
void giaiPhongNode(NodeMatHang* goc) {
    if (goc == nullptr) return;
    giaiPhongNode(goc->trai);
    giaiPhongNode(goc->phai);
    delete goc;
}

// ============================================================
// ----- Ham chinh -----
// ============================================================

// Muc dich: tao cay rong.
void khoiTaoCay(CayMatHang& cay) {
    cay.goc = nullptr;
    cay.soPhanTu = 0;
}

// Muc dich: them mat hang moi. Ra: false neu trung ma.
bool themMatHang(CayMatHang& cay, const MatHang& mh) {
    bool themDuoc = false;
    cay.goc = themNode(cay.goc, mh, themDuoc);
    if (themDuoc) cay.soPhanTu++;
    return themDuoc;
}

// Muc dich: tim mat hang theo ma. Ra: con tro (sua truc tiep duoc), nullptr neu khong co.
MatHang* timMatHang(CayMatHang& cay, const string& maHang) {
    NodeMatHang* n = timNode(cay.goc, maHang);
    if (n == nullptr) return nullptr;
    return &n->data;
}

// Muc dich: sua thong tin mat hang (khong doi ma, nen khong lam lech cay).
// Ra: false neu khong co ma.
bool suaMatHang(CayMatHang& cay, const MatHang& mh) {
    MatHang* cu = timMatHang(cay, mh.maHang);
    if (cu == nullptr) return false;
    *cu = mh;
    return true;
}

// Muc dich: xoa mat hang theo ma. Ra: false neu khong co.
bool xoaMatHang(CayMatHang& cay, const string& maHang) {
    bool xoaDuoc = false;
    cay.goc = xoaNode(cay.goc, maHang, xoaDuoc);
    if (xoaDuoc) cay.soPhanTu--;
    return xoaDuoc;
}

// Muc dich: chep tat ca mat hang ra mang, da sap tang dan theo ma.
// Ra: so phan tu chep duoc.
int layTatCaMatHang(const CayMatHang& cay, MatHang ds[], int toiDa) {
    int dem = 0;
    duyetGiua(cay.goc, ds, dem, toiDa);
    return dem;
}

// Ham noi bo: in mot dong mat hang.
static void inMotMatHang(const MatHang& mh) {
    cout << left << setw(8) << mh.maHang
         << setw(22) << mh.tenHang
         << setw(8) << mh.donViTinh
         << right << setw(12) << mh.donGia
         << setw(8) << mh.soLuongTon
         << setw(8) << mh.mucTonToiThieu
         << setw(6) << (mh.coHanSuDung ? "Co" : "Khong") << "\n";
}

// Ham noi bo: duyet giua va in.
static void inDuyetGiua(const NodeMatHang* goc) {
    if (goc == nullptr) return;
    inDuyetGiua(goc->trai);
    inMotMatHang(goc->data);
    inDuyetGiua(goc->phai);
}

// Muc dich: in danh sach mat hang theo thu tu ma.
void inMatHang(const CayMatHang& cay) {
    if (cay.goc == nullptr) {
        cout << "Kho chua co mat hang nao.\n";
        return;
    }
    cout << left << setw(8) << "Ma" << setw(22) << "Ten hang" << setw(8) << "DVT"
         << right << setw(12) << "Don gia" << setw(8) << "Ton"
         << setw(8) << "TonMin" << setw(6) << "HSD" << "\n";
    cout << string(72, '-') << "\n";
    inDuyetGiua(cay.goc);
    cout << "Tong: " << cay.soPhanTu << " mat hang.\n";
}

// Muc dich: chieu cao cay (de kiem tra can bang).
int chieuCaoCay(const CayMatHang& cay) {
    return chieuCaoNode(cay.goc);
}

// Muc dich: giai phong toan bo cay.
void giaiPhongCay(CayMatHang& cay) {
    giaiPhongNode(cay.goc);
    cay.goc = nullptr;
    cay.soPhanTu = 0;
}

// ============================================================
// ----- Nang cap: in cay dang hinh cay -----
// ============================================================

// Ham noi bo: duyet phai - goc - trai, moi muc lui vao 8 khoang trang.
// Chi in den tang thu (soTangToiDa - 1) de cay lon khong qua dai.
static void inNhanh(const NodeMatHang* goc, int muc, int soTangToiDa) {
    if (goc == nullptr || muc >= soTangToiDa) return;
    inNhanh(goc->phai, muc + 1, soTangToiDa);
    cout << string(muc * 8, ' ') << goc->data.maHang << "(h" << goc->chieuCao << ")\n";
    inNhanh(goc->trai, muc + 1, soTangToiDa);
}

// Muc dich: in cay AVL dang hinh cay, kem chieu cao tung node (h).
// Dung de minh hoa cay luon can bang sau khi them/xoa. Cay lon (> 40 node) chi in 4 tang tren.
void inHinhCay(const CayMatHang& cay) {
    if (cay.goc == nullptr) { cout << "Cay rong.\n"; return; }
    cout << "(Xoay dau sang trai de xem: goc o cot dau, con phai o tren, con trai o duoi)\n\n";
    int soTang = (cay.soPhanTu <= 40) ? 100 : 4;
    inNhanh(cay.goc, 0, soTang);
    if (cay.soPhanTu > 40) cout << "\n... (chi in 4 tang tren)\n";
    cout << "\nSo node: " << cay.soPhanTu << ", chieu cao cay: " << chieuCaoCay(cay) << "\n";
}
