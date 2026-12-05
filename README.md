# Hệ thống quản lý kho hàng

Bài tập lớn môn Cấu trúc dữ liệu và Giải thuật (C++). Không dùng container STL (`vector`, `map`, `stack`, `queue`, `sort()`...): mọi cấu trúc dữ liệu đều tự cài đặt.

## Chức năng và cấu trúc dữ liệu

| File | Chức năng | Cấu trúc dữ liệu | Chương sách |
|---|---|---|---|
| `2.QuanLyMatHang` | Thêm, sửa, xóa, tìm mặt hàng theo mã | Cây AVL | 6.3 |
| `3.XuatKhoFIFO` | Nhập lô, xuất kho lô cũ trước | Hàng đợi (DSLK) | 3.5 |
| `4.XepChong` | Xếp / lấy pallet | Ngăn xếp (DSLK) | 3.4 |
| `5.ViTriLuuTru` | Sơ đồ dãy - kệ - tầng | Mảng 3 chiều | 3.2 |
| `6.CanhBao` | Cảnh báo hết hạn, tồn thấp | Duyệt tuần tự, duyệt cây | 6.1, 4.2 |
| `7.SapXepTimKiem` | Sắp xếp, tìm theo tên | Quick sort, tìm nhị phân / tuần tự | 5.4, 6.1 |
| `8.LichSu` | Lịch sử phiếu, hoàn tác | DSLK đơn + ngăn xếp | 3.3, 3.4 |
| `9.DieuChuyen` | Nhiều kho, đường đi ngắn nhất | Đồ thị (danh sách kề) + Dijkstra | 7.2, 7.6 |
| `11.KhoTong` | Nối 8 module (tồn kho luôn khớp) | DSLK các hàng đợi lô | 3.3 |
| `12.LuuFile` | Đọc / ghi file `.txt` | Tự tách trường theo `|` | — |
| `main.cpp` | Menu 0-23 | | |

## Biên dịch và chạy

```bash
g++ -std=c++17 main.cpp 2.QuanLyMatHang.cpp 3.XuatKhoFIFO.cpp 4.XepChong.cpp 5.ViTriLuuTru.cpp 6.CanhBao.cpp 7.SapXepTimKiem.cpp 8.LichSu.cpp 9.DieuChuyen.cpp 11.KhoTong.cpp 12.LuuFile.cpp -o QuanLyKho
./QuanLyKho        # Windows: QuanLyKho.exe
```

- Chạy ở thư mục gốc repo để chương trình tìm thấy `data/`.
- Khi mở, chương trình đọc `data/` (8 mặt hàng mẫu) và hỏi ngày làm việc.
- Chọn `23` hoặc trả lời `1` khi thoát để lưu lại vào `data/`.

## Kiểm thử

```bash
g++ -std=c++17 test_KhoTong.cpp 2.QuanLyMatHang.cpp 3.XuatKhoFIFO.cpp 4.XepChong.cpp 5.ViTriLuuTru.cpp 6.CanhBao.cpp 7.SapXepTimKiem.cpp 8.LichSu.cpp 9.DieuChuyen.cpp 11.KhoTong.cpp 12.LuuFile.cpp -o test_KhoTong
./test_KhoTong
```

Các file `test_*.cpp` khác kiểm thử từng module riêng (mỗi file có `main()` riêng, biên dịch từng file một).

## Định dạng file dữ liệu (`data/`)

Mỗi dòng một bản ghi, các trường cách nhau bởi `|`.

| File | Nội dung mỗi dòng |
|---|---|
| `kho.txt` | `KHO|ma|ten|diaChi|soDay|soKe|soTang` (dòng đầu = kho chính) hoặc `TUYEN|nguon|dich|km` |
| `mathang.txt` | `ma|ten|dvt|donGia|coHSD(0/1)|tonToiThieu|soLuongTon` |
| `lo.txt` | `maLo|maHang|soLuong|ngay|thang|nam nhập|ngay|thang|nam hạn` (theo thứ tự FIFO, hạn `0|0|0` = không có hạn) |
| `pallet.txt` | `maPallet|maLo|soLuong|trongLuong|day|ke` (từ đáy chồng lên đỉnh) |
| `lichsu.txt` | `maPhieu|maLo|maKho|maKhoDich|loai|ngay|thang|nam|soLuong|daHoanTac(0/1)` |

## Làm việc nhóm

```bash
git clone https://github.com/trunghieu1692007-hub/Quan_ly_kho_hang.git
cd Quan_ly_kho_hang
git checkout <ten-nhanh-cua-minh>
```

Code xong thì đẩy lên nhánh của mình, tạo pull request. Không đẩy thẳng lên `main`.
