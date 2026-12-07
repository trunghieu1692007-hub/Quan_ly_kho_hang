// Dich: g++ -std=c++17 -I. tests/test_QuanLyMatHang_DieuChuyen.cpp 2.QuanLyMatHang.cpp 9.DieuChuyen.cpp -o test_2_9
// Test cho 2.QuanLyMatHang va 9.DieuChuyen
#include "2.QuanLyMatHang.h"
#include "9.DieuChuyen.h"
int dat = 0, truot = 0;
void kt(bool dk, const char* ten){ if(dk){dat++;} else {truot++; cout<<"TRUOT: "<<ten<<"\n";} }
MatHang mh(string ma, string ten, int ton){ MatHang m; m.maHang=ma; m.tenHang=ten; m.donViTinh="cai"; m.donGia=1000; m.coHanSuDung=false; m.mucTonToiThieu=5; m.soLuongTon=ton; return m; }
// kiem tra tinh chat AVL + BST cho moi node
bool hopLe(NodeMatHang* n, string* minv, string* maxv){
  if(!n) return true;
  if(minv && n->data.maHang <= *minv) return false;
  if(maxv && n->data.maHang >= *maxv) return false;
  int hs = heSoCanBang(n); if(hs<-1||hs>1) return false;
  int ct=chieuCaoNode(n->trai), cp=chieuCaoNode(n->phai);
  if(n->chieuCao != 1+(ct>cp?ct:cp)) return false;
  return hopLe(n->trai,minv,&n->data.maHang) && hopLe(n->phai,&n->data.maHang,maxv);
}
string ma(int i){ string s="MH"; if(i<100)s+="0"; if(i<10)s+="0"; return s+to_string(i); }
int main(){
  // ===== AVL =====
  CayMatHang c; khoiTaoCay(c);
  kt(timMatHang(c,"X")==nullptr,"tim cay rong");
  kt(!xoaMatHang(c,"X"),"xoa cay rong");
  kt(chieuCaoCay(c)==0,"cao cay rong");
  // them tang dan 1..100 (truong hop xau cua BST thuong)
  for(int i=1;i<=100;i++) kt(themMatHang(c,mh(ma(i),"Hang "+to_string(i),i)),"them");
  kt(c.soPhanTu==100,"so phan tu 100");
  kt(hopLe(c.goc,nullptr,nullptr),"AVL hop le sau them tang");
  kt(chieuCaoCay(c)<=8,"chieu cao <= 1.44log2(100)");
  kt(!themMatHang(c,mh("MH050","trung",1)),"them trung ma");
  kt(c.soPhanTu==100,"khong tang khi trung");
  MatHang* p=timMatHang(c,"MH042"); kt(p && p->soLuongTon==42,"tim MH042");
  kt(suaMatHang(c,mh("MH042","Da sua",7)),"sua");
  kt(timMatHang(c,"MH042")->tenHang=="Da sua","sua dung");
  kt(!suaMatHang(c,mh("ZZZ","x",1)),"sua khong co");
  MatHang ds[200]; int n=layTatCaMatHang(c,ds,200);
  bool tang=true; for(int i=1;i<n;i++) if(ds[i-1].maHang>=ds[i].maHang) tang=false;
  kt(n==100 && tang,"duyet giua tang dan");
  kt(layTatCaMatHang(c,ds,10)==10,"gioi han toiDa");
  // xoa: la, 1 con, 2 con (goc)
  string goc=c.goc->data.maHang;
  kt(xoaMatHang(c,goc),"xoa goc (2 con)");
  kt(timMatHang(c,goc)==nullptr,"goc da mat");
  for(int i=1;i<=100;i+=2) if(ma(i)!=goc) kt(xoaMatHang(c,ma(i)),"xoa le");
  kt(hopLe(c.goc,nullptr,nullptr),"AVL hop le sau xoa");
  kt(!xoaMatHang(c,"MH001"),"xoa lai lan 2");
  for(int i=2;i<=100;i+=2) xoaMatHang(c,ma(i));
  kt(c.soPhanTu==0 && c.goc==nullptr,"xoa het");
  themMatHang(c,mh("B","b",1)); themMatHang(c,mh("A","a",1)); themMatHang(c,mh("C","c",1));
  inMatHang(c);
  giaiPhongCay(c); kt(c.goc==nullptr&&c.soPhanTu==0,"giai phong");
  inMatHang(c);

  // ===== Do thi + Dijkstra =====
  DoThiKho g; khoiTaoDoThi(g);
  string dd[MAX_KHO]; int sd; double tong;
  kt(!timDuongNganNhat(g,"HN","HP",dd,sd,tong),"do thi rong");
  const char* ten[]={"HN","HP","ND","TB","QN","LS"};
  for(int i=0;i<6;i++){ Kho k; k.maKho=ten[i]; k.tenKho=string("Kho ")+ten[i]; k.diaChi=""; k.soDay=k.soKe=k.soTang=1; kt(themKhoVaoDoThi(g,k),"them kho"); }
  Kho trung; trung.maKho="HN"; kt(!themKhoVaoDoThi(g,trung),"trung kho");
  kt(themTuyen(g,"HN","HP",120),"t1"); kt(themTuyen(g,"HN","ND",90),"t2");
  kt(themTuyen(g,"ND","TB",20),"t3"); kt(themTuyen(g,"TB","HP",70),"t4");
  kt(themTuyen(g,"HP","QN",70),"t5");
  kt(!themTuyen(g,"HN","XX",5),"kho khong ton tai");
  kt(!themTuyen(g,"HN","HN",5),"tu chinh no");
  kt(!themTuyen(g,"HN","QN",-3),"khoang cach am");
  kt(timDuongNganNhat(g,"HN","QN",dd,sd,tong),"co duong HN-QN");
  kt(tong==190 && sd==3 && dd[0]=="HN"&&dd[1]=="HP"&&dd[2]=="QN","HN-HP-QN 190");
  kt(timDuongNganNhat(g,"HN","TB",dd,sd,tong) && tong==110 && sd==3 && dd[1]=="ND","HN-ND-TB 110");
  // cap nhat tuyen: HN-HP thanh 200 -> HN-ND-TB-HP = 180
  kt(themTuyen(g,"HN","HP",200),"cap nhat tuyen");
  kt(timDuongNganNhat(g,"HP","HN",dd,sd,tong) && tong==180 && sd==4 && dd[0]=="HP" && dd[3]=="HN","chieu nguoc 180");
  kt(timDuongNganNhat(g,"HN","HN",dd,sd,tong) && tong==0 && sd==1,"nguon = dich");
  kt(!timDuongNganNhat(g,"HN","LS",dd,sd,tong),"LS khong lien thong");
  kt(!timDuongNganNhat(g,"HN","ZZ",dd,sd,tong),"dich khong ton tai");
  inDoThi(g);
  // day MAX_KHO
  DoThiKho g2; khoiTaoDoThi(g2); int ok=0;
  for(int i=0;i<MAX_KHO+3;i++){ Kho k; k.maKho="K"+to_string(i); if(themKhoVaoDoThi(g2,k)) ok++; }
  kt(ok==MAX_KHO,"gioi han MAX_KHO");
  giaiPhongDoThi(g); giaiPhongDoThi(g2); kt(g.soKho==0,"giai phong do thi");
  cout<<"\nDat: "<<dat<<"  Truot: "<<truot<<"\n"; return truot!=0;
}
