#pragma once
#include "SanPham.h"
#include <string>
using namespace std;

void themSanPham(node*& head, const string &id, const sanPham& sp); // Thêm vào cuối
bool xuatSanPham(node *head, const string &id, int soLuongXuat); // Trả về đúng nếu đủ só lượng xuất
bool nhapSanPham(node *head, const string &id, int soLuongNhap); // Trả về đúng nếu tìm thấy id
bool xoaSanPham(node*& head, const string &id);