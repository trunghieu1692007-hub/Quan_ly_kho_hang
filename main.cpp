#include <iostream>
#include "ThaoTacKho.h"
#include "HienThi_TimKiem_ThongKe.h"
#include "SapXep.h"
#include "DangNhap.h"
using namespace std;

int main(){
    int luaChon;
    do{
        cout << "\n================ HE THONG QUAN LY KHO HANG ================\n";
        cout << " [1]. Them moi san pham\n";
        cout << " [2]. Xoa bo san pham khoi danh muc\n";
        cout << " [3]. Nhap them so luong san pham\n";
        cout << " [4]. Xuat hang hoa (Tu dong kiem tra ton kho)\n";
        cout << " [5]. Hien thi toan bo danh sach kho\n";
        cout << " [6]. Tim kiem san pham theo ID\n";
        cout << " [7]. Tim kiem san pham theo Ten\n";
        cout << " [8]. Thong ke hang ton kho duoi muc an toan (Sap het)\n";
        cout << " [9]. Sap xep san pham theo so luong (Tang dan)\n";
        cout << " [10]. Sap xep san pham theo don gia (Giam dan)\n";
        cout << " [0]. Thoat chuong trinh & Giai phong RAM\n";
        cout << "===========================================================\n";
        cout << "Nhap lua chon: ";

    if(!(cin >> luaChon)){
        cout << "Loi : Vui long chi nhap so!\n";
        continue;
    }

    switch(luaChon){
        case 1 :
            break;
        case 2 : 
            break;
        case 3 : 
            break;
        case 4 : 
            break;
        case 6 :
            break;
        case 7 :
            break;
        case 8 :
            break;
        case 9 :
            break;
        case 10 :
            break;
        case 0 :
            break;
        default :
            cout << "Lua chon khong hop le, vui long nhap lai!\n";
            break;
    }
}
    while(luaChon != 0);
    return 0;
}