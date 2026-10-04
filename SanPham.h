#pragma once
#include <iostream>
#include <string>
using namespace std;

struct sanPham{
    string id;
    string ten;
    int soLuong;
    string loaiSanPham;
    double donGia;
};

struct node{
    sanPham data;
    node *next;
};