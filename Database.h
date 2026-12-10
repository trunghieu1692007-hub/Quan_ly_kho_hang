#pragma once
#include "10.TatCa.h"
#include "sqlite3.h"
#include <string>
#include <vector>

struct QuanLyLo {
    std::string maHang;
    HangDoiLo hangDoi;
};

bool moCoSoDuLieu(sqlite3*& db, const char* tenFile, std::string& loi);
bool taoBang(sqlite3* db, std::string& loi);
bool taiDuLieu(sqlite3* db,
               CayMatHang& cay,
               std::vector<QuanLyLo>& dsHangDoi,
               Kho dsKho[], SoDoKho dsSoDo[], HeThongChong dsChong[], int& soKhoThucTe,
               DoThiKho& doThi,
               DanhSachLichSu& lichSu, StackHoanTac& stackHoanTac,
               std::string& loi);
bool luuDuLieu(sqlite3* db,
               const CayMatHang& cay,
               const std::vector<QuanLyLo>& dsHangDoi,
               Kho dsKho[], SoDoKho dsSoDo[], HeThongChong dsChong[], int soKhoThucTe,
               const DoThiKho& doThi,
               const DanhSachLichSu& lichSu,
               std::string& loi);
