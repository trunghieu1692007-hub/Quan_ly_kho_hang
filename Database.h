// Database.h - Doc/ghi du lieu bang SQLite
// SQLite CHI dung de luu du lieu xuong file .db giua cac lan chay.
// Moi thao tac khi chuong trinh chay deu dung CTDL tu cai (cay AVL, hang doi, ngan xep, DSLK, do thi).
#pragma once
#include "10.TatCa.h"
#include "11.DanhSachHangDoi.h"
#include "sqlite3.h"
#include <string>

bool moCoSoDuLieu(sqlite3*& db, const char* tenFile, std::string& loi);
bool taoBang(sqlite3* db, std::string& loi);   // tao bang + nang cap bang cu (them cot moi)
bool taiDuLieu(sqlite3* db,
               CayMatHang& cay,
               DanhSachHangDoi& dsHangDoi,
               Kho dsKho[], SoDoKho dsSoDo[], ChongPallet dsChong[][MAX_DAY][MAX_KE], int& soKhoThucTe,
               DoThiKho& doThi,
               DanhSachLichSu& lichSu, StackHoanTac& stackHoanTac,
               std::string& loi);
bool luuDuLieu(sqlite3* db,
               const CayMatHang& cay,
               const DanhSachHangDoi& dsHangDoi,
               Kho dsKho[], ChongPallet dsChong[][MAX_DAY][MAX_KE], int soKhoThucTe,
               const DoThiKho& doThi,
               const DanhSachLichSu& lichSu,
               std::string& loi);
