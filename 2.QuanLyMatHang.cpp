// 2.QuanLyMatHang.cpp - Chuc nang 1: Quan ly mat hang bang cay AVL theo ma hang
#include "2.QuanLyMatHang.h"

// ----- Ham ho tro can bang -----
int chieuCaoNode(const NodeMatHang* n) {
    // TODO: tra ve n->chieuCao, 0 neu n la nullptr
    return 0;
}

void capNhatChieuCao(NodeMatHang* n) {
    // TODO: chieuCao = 1 + max(chieu cao hai con)
}

int heSoCanBang(const NodeMatHang* n) {
    // TODO: chieu cao trai - chieu cao phai
    return 0;
}

NodeMatHang* xoayPhai(NodeMatHang* y) {
    // TODO: xoay phai, tra ve goc moi cua cay con
    return nullptr;
}

NodeMatHang* xoayTrai(NodeMatHang* x) {
    // TODO: xoay trai, tra ve goc moi cua cay con
    return nullptr;
}

NodeMatHang* canBangNode(NodeMatHang* n) {
    // TODO: cap nhat chieu cao, kiem tra he so can bang, xoay neu can (LL, RR, LR, RL)
    return nullptr;
}

// ----- Ham de quy -----
NodeMatHang* themNode(NodeMatHang* goc, const MatHang& mh, bool& themDuoc) {
    // TODO: chen nhu BST, themDuoc = false neu trung ma, sau do can bang tren duong quay lui
    return nullptr;
}

NodeMatHang* xoaNode(NodeMatHang* goc, const string& maHang, bool& xoaDuoc) {
    // TODO: xoa node (0, 1 hoac 2 con), sau do can bang
    return nullptr;
}

NodeMatHang* timNodeNhoNhat(NodeMatHang* goc) {
    // TODO: di sang trai den het
    return nullptr;
}

NodeMatHang* timNode(NodeMatHang* goc, const string& maHang) {
    // TODO: tim node theo ma hang, nullptr neu khong co
    return nullptr;
}

void duyetGiua(const NodeMatHang* goc, MatHang ds[], int& dem, int toiDa) {
    // TODO: duyet trai - goc - phai, chep du lieu vao ds
}

void giaiPhongNode(NodeMatHang* goc) {
    // TODO: duyet sau, delete tung node
}

// ----- Ham chinh -----
void khoiTaoCay(CayMatHang& cay) {
    // TODO: goc = nullptr, soPhanTu = 0
}

bool themMatHang(CayMatHang& cay, const MatHang& mh) {
    // TODO: false neu trung ma
    return false;
}

MatHang* timMatHang(CayMatHang& cay, const string& maHang) {
    // TODO: tra ve con tro toi mat hang, nullptr neu khong co
    return nullptr;
}

bool suaMatHang(CayMatHang& cay, const MatHang& mh) {
    // TODO: ghi de thong tin theo maHang
    return false;
}

bool xoaMatHang(CayMatHang& cay, const string& maHang) {
    // TODO
    return false;
}

int layTatCaMatHang(const CayMatHang& cay, MatHang ds[], int toiDa) {
    // TODO: chep ra mang theo thu tu tang dan cua maHang, tra ve so phan tu
    return 0;
}

void inMatHang(const CayMatHang& cay) {
    // TODO: in danh sach theo thu tu ma hang
}

int chieuCaoCay(const CayMatHang& cay) {
    // TODO
    return 0;
}

void giaiPhongCay(CayMatHang& cay) {
    // TODO: giai phong toan bo node
}