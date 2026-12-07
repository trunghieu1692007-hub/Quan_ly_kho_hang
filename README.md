# Hệ thống Quản lý Kho hàng

Bài tập lớn môn **Cấu trúc dữ liệu và Giải thuật** – C++.
Mọi cấu trúc dữ liệu và thuật toán chính đều **tự cài đặt**, không dùng thư viện có sẵn (`vector`, `map`, `sort`...).
SQLite chỉ dùng để **lưu dữ liệu xuống file** giữa các lần chạy.

## 1. Chức năng và cấu trúc dữ liệu

| # | Chức năng | Cấu trúc dữ liệu / thuật toán | Giáo trình | File |
|---|---|---|---|---|
| 1 | Quản lý mặt hàng (thêm, sửa, xoá, tìm theo mã) | Cây AVL theo mã hàng | 6.2, 6.3 | `2.QuanLyMatHang` |
| 2 | Nhập lô, xuất kho FIFO | Hàng đợi (danh sách liên kết) | 3.5 | `3.XuatKhoFIFO`, `11.DanhSachHangDoi` |
| 3 | Xếp chồng pallet (LIFO) | Ngăn xếp (danh sách liên kết), mỗi ô [dãy][kệ] một chồng | 3.4 | `4.XepChong` |
| 4 | Vị trí lưu trữ dãy – kệ – tầng | Mảng 3 chiều | 3.2 | `5.ViTriLuuTru` |
| 5 | Cảnh báo sắp hết hạn, tồn kho thấp | Duyệt hàng đợi, duyệt giữa cây AVL | 3.5, 4 | `6.CanhBao` |
| 6 | Sắp xếp và tìm kiếm tồn kho | Quick sort, tìm kiếm nhị phân, tìm tuần tự | 5.4, 6.1 | `7.SapXepTimKiem` |
| 7 | Lịch sử nhập xuất, hoàn tác phiếu | Danh sách liên kết + ngăn xếp | 3.3, 3.4 | `8.LichSu` |
| 8 | Điều chuyển pallet giữa các kho | Đồ thị (danh sách kề) + Dijkstra | 7.2, 7.6 | `9.DieuChuyen`, `main.cpp` |
| 9 | Kiểm kê: nhập số đếm thực tế, in biên bản chênh lệch, phiếu điều chỉnh (hoàn tác được) | Tìm bằng cây AVL, mảng biên bản, phiếu vào danh sách liên kết + ngăn xếp | 3.2, 3.3, 3.4, 6.3 | `13.KiemKe`, `main.cpp` |
| 10 | Phân loại ABC theo giá trị tồn (80% / 15% / 5%) | Sắp xếp trộn (merge sort) giảm dần + cộng dồn | 5.3 | `14.PhanLoaiABC` |
| 11 | Hàng đợi yêu cầu xuất khi thiếu hàng, xử lý theo thứ tự đến | Hàng đợi bằng mảng vòng, lưu file văn bản | 3.5.2 | `15.HangDoiYeuCau` |
| 12 | Đo và so sánh hiệu năng | AVL vs tuần tự, quick sort vs sắp xếp chèn, nhị phân vs tuần tự | 5, 6 | `12.HieuNang` |

Quản lý hàng đợi lô của từng mặt hàng: mảng động tự cài, giữ thứ tự theo mã, tìm bằng tìm kiếm nhị phân (`11.DanhSachHangDoi`).

### Điểm nhấn của từng chức năng

| Chức năng | Điểm nhấn | Menu |
|---|---|---|
| Mặt hàng | Vẽ cây AVL, thấy cây luôn cân bằng | 1 → 6 |
| Xuất FIFO | Xuất thử: xem trước lô nào bị lấy rồi mới xác nhận | 2 → 4, 2 → 2 |
| Xếp chồng | Vẽ chồng pallet đứng + thanh tải trọng (tối đa 2000 kg/chồng) | 3 → 3 |
| Vị trí | Sơ đồ kho dạng lưới + % lấp đầy | 4 → 2 |
| Cảnh báo | Gợi ý số lượng nên nhập thêm | 5 → 2 |
| Sắp xếp | Top 10 mặt hàng giá trị tồn cao nhất (sắp xếp chọn k vòng) | 6 → 7 |
| Lịch sử | Lọc theo mã hàng / loại phiếu | 7 → 3 |
| Điều chuyển | Bảng khoảng cách từ 1 kho + gợi ý kho gần nhất còn chỗ | 8 → 5, 8 → 4 |
| Kiểm kê | Biên bản thiếu/thừa + giá trị lệch; thiếu thì trừ lô cũ nhất | 9 |
| Phân loại ABC | % số mặt hàng và % giá trị của từng nhóm | 10 |
| Yêu cầu xuất | Đơn chờ hàng, nhập lô xong xử lý đúng thứ tự | 11 → 4 |

## 2. Cấu trúc thư mục

```
1.CauTruc.h            Các struct chung (MatHang, LoHang, Pallet, Kho, PhieuNhapXuat...)
2.* ... 9.*            8 module chức năng (.h khai báo, .cpp cài đặt)
10.TatCa.h             Gộp include các module
11.DanhSachHangDoi.*   Mảng động sắp xếp các hàng đợi lô
12.HieuNang.*          Đo và so sánh hiệu năng
13.KiemKe.*            Biên bản kiểm kê
14.PhanLoaiABC.*       Phân loại ABC (merge sort)
15.HangDoiYeuCau.*     Hàng đợi yêu cầu xuất (mảng vòng)
Database.*             Đọc/ghi SQLite
main.cpp               Menu dòng lệnh
sqlite3.c, sqlite3.h   Thư viện SQLite (chỉ để lưu file)
QuanLyKho_*.db         4 bộ dữ liệu mẫu
tests/                 Chương trình kiểm thử
build.bat / build.sh   Dịch và chạy (Windows / Linux, macOS)
```

## 3. Dịch và chạy

**Windows:** cài [MSYS2](https://www.msys2.org/) (UCRT64, gói `mingw-w64-ucrt-x86_64-gcc`), rồi bấm đúp `build.bat`.

**Linux / macOS:**
```bash
sh build.sh
```

Lần đầu sẽ dịch `sqlite3.c` (mất khoảng 1 phút), các lần sau nhanh hơn.

Khi chạy, chương trình hỏi chọn bộ dữ liệu:

| Lựa chọn | File | Mặt hàng | Lô | Kho | Phiếu |
|---|---|---|---|---|---|
| 1 | `QuanLyKho_Mau.db` | 3 | 4 | 2 | 3 |
| 2 | `QuanLyKho_Nho.db` | 10 | 20 | 2 | 26 |
| 3 | `QuanLyKho_TrungBinh.db` | 100 | 200 | 5 | 266 |
| 4 | `QuanLyKho_Lon.db` | 1000 | 2000 | 10 | 2666 |
| 5 | Tự nhập tên file (chưa có thì tạo mới) | | | | |

> Chương trình lưu thẳng vào file `.db` sau mỗi thao tác. Muốn trả file về như ban đầu: `git checkout QuanLyKho_Lon.db`.

## 4. Đo hiệu năng

Menu **12** sinh ngẫu nhiên 1.000 / 10.000 / 100.000 mặt hàng và so sánh thời gian:

- Tìm theo mã: cây AVL và tìm tuần tự
- Sắp xếp theo mã: quick sort và sắp xếp chèn
- Tìm trên mảng đã sắp: tìm nhị phân và tìm tuần tự

Kết quả mẫu (n = 100.000, 1.000 lần tìm): AVL 0,5 ms so với tuần tự 366 ms; quick sort 54 ms so với sắp xếp chèn khoảng 67 giây (ước tính).

## 5. Kiểm thử

```bash
g++ -std=c++17 -I. tests/test_BoSung.cpp 2.QuanLyMatHang.cpp 3.XuatKhoFIFO.cpp 4.XepChong.cpp 5.ViTriLuuTru.cpp 6.CanhBao.cpp 7.SapXepTimKiem.cpp 8.LichSu.cpp 9.DieuChuyen.cpp 11.DanhSachHangDoi.cpp 12.HieuNang.cpp -o test_BoSung
./test_BoSung

g++ -std=c++17 -I. tests/test_QuanLyMatHang_DieuChuyen.cpp 2.QuanLyMatHang.cpp 9.DieuChuyen.cpp -o test_2_9
./test_2_9
g++ -std=c++17 tests/test_3ChucNangMoi.cpp 13.KiemKe.cpp 14.PhanLoaiABC.cpp 15.HangDoiYeuCau.cpp -o test_3
./test_3
```

## 6. Ghi chú sử dụng

- **Xuất kho**: lấy từ lô nhập trước. Mỗi lô bị lấy có một phiếu riêng (`PX01`, hoặc `PX01#1`, `PX01#2` nếu lấy từ nhiều lô).
- **Hoàn tác** (menu 7): hoàn tác phiếu gần nhất (ngăn xếp). Phiếu xuất nhiều lô được hoàn tác cùng lúc, hàng trả về đúng lô cũ.
- **Điều chuyển** (menu 8 → 4): chỉ chuyển được pallet trên cùng của chồng (LIFO); chương trình in đường đi ngắn nhất giữa hai kho.
- Mã phiếu, mã lô, mã pallet, mã kho không được trùng.
