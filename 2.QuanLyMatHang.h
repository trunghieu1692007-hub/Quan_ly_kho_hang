#pragma once
#include "1.CauTruc.h"

struct NodeMatHang {
    MatHang data;
    NodeMatHang* trai;      // nhanh trai: ma hang nho hon
    NodeMatHang* phai;      // nhanh phai: ma hang lon hon
    int chieuCao;           // chieu cao cua node (node la = 1)
};

struct CayMatHang {
    NodeMatHang* goc;
    int soPhanTu;
};


// ----- Ham ho tro can bang (noi bo) -----
int chieuCaoNode(const NodeMatHang* n);                  // 0 neu n la nullptr
void capNhatChieuCao(NodeMatHang* n);                    // = 1 + max(chieu cao hai con)
int heSoCanBang(const NodeMatHang* n);                   // cao(trai) - cao(phai), hop le trong [-1, 1]
NodeMatHang* xoayPhai(NodeMatHang* y);                   // truong hop lech trai-trai
NodeMatHang* xoayTrai(NodeMatHang* x);                   // truong hop lech phai-phai
NodeMatHang* canBangNode(NodeMatHang* n);                // kiem tra heSoCanBang, xoay neu can (LL, RR, LR, RL)

// ----- Ham ho tro de quy (noi bo) -----
NodeMatHang* themNode(NodeMatHang* goc, const MatHang& mh, bool& themDuoc);   // themDuoc = false neu trung ma
NodeMatHang* xoaNode(NodeMatHang* goc, const string& maHang, bool& xoaDuoc);
NodeMatHang* timNodeNhoNhat(NodeMatHang* goc);           // node ngoai cung ben trai (dung khi xoa node co 2 con)
NodeMatHang* timNode(NodeMatHang* goc, const string& maHang);
void duyetGiua(const NodeMatHang* goc, MatHang ds[], int& dem, int toiDa);   // trai, goc, phai
void giaiPhongNode(NodeMatHang* goc);                    // duyet sau, delete tung node

// ----- Ham chinh -----
void khoiTaoCay(CayMatHang& cay);
bool themMatHang(CayMatHang& cay, const MatHang& mh);        // false neu trung ma
MatHang* timMatHang(CayMatHang& cay, const string& maHang);  // nullptr neu khong co
bool suaMatHang(CayMatHang& cay, const MatHang& mh);         // ghi de theo maHang (khong doi ma)
bool xoaMatHang(CayMatHang& cay, const string& maHang);
int layTatCaMatHang(const CayMatHang& cay, MatHang ds[], int toiDa);  // ra mang DA sap xep tang dan theo maHang
void inMatHang(const CayMatHang& cay);                       // in theo thu tu ma hang
int chieuCaoCay(const CayMatHang& cay);
void giaiPhongCay(CayMatHang& cay);

// ----- Nang cap -----
// In cay AVL dang hinh cay (xoay ngang 90 do: con phai o tren, con trai o duoi)
void inHinhCay(const CayMatHang& cay);
