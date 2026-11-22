#pragma once
#include <iostream>
#include <string>
using namespace std;

struct MatHang{
    string maHang;
    string tenHang;
    string donViTinh;
    long long donGia;
    bool coHanSuDung;
    int mucTonToiThieu;
    int soLuongTon;
};

struct ngay{
    int date;
    int month;
    int year;
};

struct LoHang{
    string maLo;
    string maHang;
    int soLuong;
    ngay ngayNhap;
    ngay hanSuDung;
};

struct Pallet{
    string maPallet;
    string maLo;
    string maKho;
    int soLuong;
    int trongLuong;
    int day;
    int ke;
    int tang;
};

struct Kho{
    string maKho;
    string tenKho;
    string diaChi;
    int soDay;
    int soKe;
    int soTang;
};

struct TuyenVanChuyen{
    string khoNguon;
    string khoDich;
    int khoangCach;
};

struct PhieuNhapXuat{
    string maPhieu;
    string maLo;
    string maKho;
    string maKhoDich;
    string loaiPhieu;
    ngay ngayLap;
    int soLuong;
    bool daHoanTac;
};