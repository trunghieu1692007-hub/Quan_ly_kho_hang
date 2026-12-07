#!/bin/sh
# build.sh - Dich va chay tren Linux / macOS
set -e
cd "$(dirname "$0")"
if [ ! -f sqlite3.o ]; then
    echo "Dang dich sqlite3.c, chi can lam mot lan..."
    gcc -O1 -c sqlite3.c -o sqlite3.o
fi
g++ -std=c++17 -O2 main.cpp Database.cpp 2.QuanLyMatHang.cpp 3.XuatKhoFIFO.cpp 4.XepChong.cpp \
    5.ViTriLuuTru.cpp 6.CanhBao.cpp 7.SapXepTimKiem.cpp 8.LichSu.cpp 9.DieuChuyen.cpp \
    11.DanhSachHangDoi.cpp 12.HieuNang.cpp 13.KiemKe.cpp 14.PhanLoaiABC.cpp 15.HangDoiYeuCau.cpp sqlite3.o -lpthread -ldl -o main
echo "Dich xong. Dang chay chuong trinh..."
./main
