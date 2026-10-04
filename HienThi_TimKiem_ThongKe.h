#pragma once
#include "SanPham.h"
using namespace std;

void hienThiDanhSach(node *head);
node* timKiemTheoID(node *head, const string &id);
node* timKiemTheoTen(node *head, const string &ten);
void thongKeHangSapHet(node *head, int nguongAnToan = 10); // Nếu số lượng nhỏ hơn ngưỡng an toàn, in ra thông tin sản phẩm
