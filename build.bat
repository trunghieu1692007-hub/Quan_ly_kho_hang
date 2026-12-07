@echo off
set PATH=C:\msys64\ucrt64\bin;%PATH%
cd /d "%~dp0"

if not exist sqlite3.o (
    echo Dang dich sqlite3.c, chi can lam mot lan...
    gcc -c sqlite3.c -o sqlite3.o || goto loi
)

g++ -std=c++17 -O2 main.cpp Database.cpp 2.QuanLyMatHang.cpp 3.XuatKhoFIFO.cpp 4.XepChong.cpp 5.ViTriLuuTru.cpp 6.CanhBao.cpp 7.SapXepTimKiem.cpp 8.LichSu.cpp 9.DieuChuyen.cpp 11.DanhSachHangDoi.cpp 12.HieuNang.cpp 13.KiemKe.cpp 14.PhanLoaiABC.cpp 15.HangDoiYeuCau.cpp sqlite3.o -o main.exe -static-libgcc -static-libstdc++ || goto loi

echo Dich xong. Dang chay chuong trinh...
main.exe
goto :eof

:loi
echo.
echo === CO LOI KHI DICH ===
pause