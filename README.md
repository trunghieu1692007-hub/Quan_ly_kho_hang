# Hệ Thống Quản Lý Kho Hàng 

Dự án bài tập lớn môn Cấu trúc Dữ liệu & Giải thuật bằng C++, ứng dụng cấu trúc **Danh sách liên kết đơn (Singly Linked List)** để quản lý danh mục hàng hóa trong kho.

## Các chức năng chính
- Thao tác kho: Nhập thêm hàng, xuất hàng (kiểm tra tồn kho an toàn).
- Tìm kiếm sản phẩm theo Mã (ID) và theo Tên.
- Thống kê sản phẩm sắp hết hàng (dưới ngưỡng an toàn).
- Sắp xếp danh mục theo số lượng (tăng dần) và đơn giá (giảm dần).

## Cấu trúc thư mục
- `SanPham.h`: Định nghĩa cấu trúc `sanPham` và `node`.
- `ThaoTacKho.h` / `ThaoTacKho.cpp`: Các thao tác thêm, xuất, nhập, xóa hàng hóa.
- `HienThi_TimKiem_ThongKe.h` / `.cpp`: Tìm kiếm, hiển thị và thống kê kho.
- `SapXep.h` / `SapXep.cpp`: Các thuật toán sắp xếp danh sách liên kết.
- `DangNhap.h` / `DangNhap.cpp`: Xác thực đăng nhập vào hệ thống.
- `main.cpp`: Giao diện dòng lệnh (CLI) điều hướng toàn bộ chương trình.

## Hướng dẫn biên dịch và chạy
Mở Terminal tại thư mục gốc và chạy lệnh:
```bash
g++ main.cpp ThaoTacKho.cpp HienThi_TimKiem_ThongKe.cpp SapXep.cpp DangNhap.cpp -o main
./main
## Các thao tác trước khi code
Kéo code về bằng git clone 
Mở terminal trong vs code và dùng câu lệnh git switch "Tên branch mà mình phụ trách"
Code xong thì up lên nhánh của mình, KHÔNG UP LÊN NHÁNH MAIN
VD : làm chức năng QuanLyMatHang
git clone https://github.com/trunghieu1692007-hub/Quan_ly_kho_hang.git
cd Quan_ly_kho_hang
git checkout QuanLyMatHang

Tự hoàn thiện nhánh của mình, kiểm tra chức năng
Làm xong thì đẩy lên nhánh chức năng của mình
chỉ code hàm ở file.cpp, file.h dùng để khai báo nguyên mẫu hàm

Cách chạy chương trình : 
Tải MSYS2 UCRT64 để biên dịch dự án
gcc --version không được là phiên bản quá cũ