#include "Database.h"
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

static bool execSQL(sqlite3* db, const char* sql, string& loi) {
    char* err = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
        loi = err ? err : sqlite3_errmsg(db);
        sqlite3_free(err);
        return false;
    }
    return true;
}

static bool prepare(sqlite3* db, const char* sql, sqlite3_stmt*& st, string& loi) {
    if (sqlite3_prepare_v2(db, sql, -1, &st, nullptr) != SQLITE_OK) {
        loi = sqlite3_errmsg(db);
        return false;
    }
    return true;
}

static void bindText(sqlite3_stmt* st, int i, const string& s) {
    sqlite3_bind_text(st, i, s.c_str(), -1, SQLITE_TRANSIENT);
}
static string colText(sqlite3_stmt* st, int i) {
    const unsigned char* p = sqlite3_column_text(st, i);
    return p ? reinterpret_cast<const char*>(p) : "";
}
static void bindDate(sqlite3_stmt* st, int first, const ngay& d) {
    sqlite3_bind_int(st, first, d.date);
    sqlite3_bind_int(st, first + 1, d.month);
    sqlite3_bind_int(st, first + 2, d.year);
}
static ngay readDate(sqlite3_stmt* st, int first) {
    ngay d{sqlite3_column_int(st, first), sqlite3_column_int(st, first + 1), sqlite3_column_int(st, first + 2)};
    return d;
}

bool moCoSoDuLieu(sqlite3*& db, const char* tenFile, string& loi) {
    db = nullptr;
    if (sqlite3_open(tenFile, &db) != SQLITE_OK) {
        loi = db ? sqlite3_errmsg(db) : "Khong the mo SQLite.";
        if (db) sqlite3_close(db);
        db = nullptr;
        return false;
    }
    sqlite3_busy_timeout(db, 5000);
    return execSQL(db, "PRAGMA foreign_keys = ON;", loi);
}

bool taoBang(sqlite3* db, string& loi) {
    const char* sql = R"SQL(
    CREATE TABLE IF NOT EXISTS MatHang(
      maHang TEXT PRIMARY KEY, tenHang TEXT NOT NULL, donViTinh TEXT NOT NULL,
      donGia INTEGER NOT NULL, coHanSuDung INTEGER NOT NULL,
      mucTonToiThieu INTEGER NOT NULL, soLuongTon INTEGER NOT NULL
    );
    CREATE TABLE IF NOT EXISTS LoHang(
      id INTEGER PRIMARY KEY AUTOINCREMENT, maLo TEXT NOT NULL UNIQUE,
      maHang TEXT NOT NULL, soLuong INTEGER NOT NULL,
      ngayNhapNgay INTEGER, ngayNhapThang INTEGER, ngayNhapNam INTEGER,
      hanNgay INTEGER, hanThang INTEGER, hanNam INTEGER
    );
    CREATE INDEX IF NOT EXISTS idx_lo_maHang ON LoHang(maHang, id);
    CREATE TABLE IF NOT EXISTS Kho(
      maKho TEXT PRIMARY KEY, tenKho TEXT NOT NULL, diaChi TEXT NOT NULL,
      soDay INTEGER NOT NULL, soKe INTEGER NOT NULL, soTang INTEGER NOT NULL
    );
    CREATE TABLE IF NOT EXISTS Pallet(
      id INTEGER PRIMARY KEY AUTOINCREMENT, maPallet TEXT NOT NULL UNIQUE,
      maLo TEXT NOT NULL, maKho TEXT NOT NULL, soLuong INTEGER NOT NULL,
      trongLuong INTEGER NOT NULL, day INTEGER NOT NULL, ke INTEGER NOT NULL,
      tang INTEGER NOT NULL, thuTuStack INTEGER NOT NULL
    );
    CREATE TABLE IF NOT EXISTS PhieuNhapXuat(
      maPhieu TEXT PRIMARY KEY, maLo TEXT NOT NULL, maKho TEXT NOT NULL,
      maKhoDich TEXT NOT NULL, loaiPhieu TEXT NOT NULL,
      ngay INTEGER, thang INTEGER, nam INTEGER,
      soLuong INTEGER NOT NULL, daHoanTac INTEGER NOT NULL
    );
    CREATE TABLE IF NOT EXISTS TuyenVanChuyen(
      khoNguon TEXT NOT NULL, khoDich TEXT NOT NULL, khoangCach REAL NOT NULL,
      PRIMARY KEY(khoNguon, khoDich)
    );
    )SQL";
    return execSQL(db, sql, loi);
}

bool taiDuLieu(sqlite3* db, CayMatHang& cay,
               vector<QuanLyLo>& dsHangDoi,
               Kho dsKho[], SoDoKho dsSoDo[], HeThongChong dsChong[], int& soKhoThucTe,
               DoThiKho& doThi, DanhSachLichSu& lichSu, StackHoanTac& stackHoanTac,
               string& loi) {
    sqlite3_stmt* st = nullptr;
    if (!prepare(db, "SELECT maHang,tenHang,donViTinh,donGia,coHanSuDung,mucTonToiThieu,soLuongTon FROM MatHang ORDER BY maHang", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        MatHang m;
        m.maHang=colText(st,0); m.tenHang=colText(st,1); m.donViTinh=colText(st,2);
        m.donGia=sqlite3_column_int64(st,3); m.coHanSuDung=sqlite3_column_int(st,4)!=0;
        m.mucTonToiThieu=sqlite3_column_int(st,5); m.soLuongTon=sqlite3_column_int(st,6);
        if (!themMatHang(cay,m)) { sqlite3_finalize(st); loi="Ma mat hang bi trung khi nap database: "+m.maHang; return false; }
    }
    sqlite3_finalize(st);

    if (!prepare(db, "SELECT maLo,maHang,soLuong,ngayNhapNgay,ngayNhapThang,ngayNhapNam,hanNgay,hanThang,hanNam FROM LoHang ORDER BY maHang ASC, id ASC", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        LoHang l; l.maLo=colText(st,0); l.maHang=colText(st,1); l.soLuong=sqlite3_column_int(st,2);
        l.ngayNhap=readDate(st,3); l.hanSuDung=readDate(st,6);
        int idx = -1;

// Tìm hàng đợi của mặt hàng này
        for (int i = 0; i < static_cast<int>(dsHangDoi.size()); i++) {
            if (dsHangDoi[i].maHang == l.maHang) {
                idx = i;
                break;
            }
        }

// Nếu chưa có hàng đợi thì tạo mới
        if (idx == -1) {
            dsHangDoi.emplace_back();

            idx = static_cast<int>(dsHangDoi.size()) - 1;

            dsHangDoi[idx].maHang = l.maHang;
            khoiTaoHangDoi(dsHangDoi[idx].hangDoi);
        }

// Đưa lô hàng vào hàng đợi tương ứng
        nhapLoVaoHangDoi(dsHangDoi[idx].hangDoi, l);
    }
    sqlite3_finalize(st);

    if (!prepare(db, "SELECT maKho,tenKho,diaChi,soDay,soKe,soTang FROM Kho ORDER BY rowid", st, loi)) return false;
    while(sqlite3_step(st)==SQLITE_ROW){
        if(soKhoThucTe>=MAX_KHO){sqlite3_finalize(st);loi="Vuot qua MAX_KHO khi nap kho.";return false;}
        Kho k; k.maKho=colText(st,0);k.tenKho=colText(st,1);k.diaChi=colText(st,2);
        k.soDay=sqlite3_column_int(st,3);k.soKe=sqlite3_column_int(st,4);k.soTang=sqlite3_column_int(st,5);
        int i=soKhoThucTe++; dsKho[i]=k; khoiTaoSoDo(dsSoDo[i],k); khoiTaoHeThongChong(dsChong[i],k.soDay,k.soKe,k.soTang);
        if(!themKhoVaoDoThi(doThi,k)){sqlite3_finalize(st);loi="Khong nap duoc kho vao do thi: "+k.maKho;return false;}
    }
    sqlite3_finalize(st);

    // Thu tu tang dan theo tang va thuTuStack de push tu day len dinh cho tung chong [day][ke].
    if(!prepare(db,"SELECT maPallet,maLo,maKho,soLuong,trongLuong,day,ke,tang FROM Pallet ORDER BY maKho, day, ke, tang ASC, thuTuStack ASC",st,loi)) return false;
    while(sqlite3_step(st)==SQLITE_ROW){
        Pallet p; p.maPallet=colText(st,0);p.maLo=colText(st,1);p.maKho=colText(st,2);
        p.soLuong=sqlite3_column_int(st,3);p.trongLuong=sqlite3_column_int(st,4);
        p.day=sqlite3_column_int(st,5);p.ke=sqlite3_column_int(st,6);p.tang=sqlite3_column_int(st,7);
        int ik=-1;for(int i=0;i<soKhoThucTe;i++)if(dsKho[i].maKho==p.maKho){ik=i;break;}
        if(ik<0){sqlite3_finalize(st);loi="Pallet tham chieu den kho khong ton tai: "+p.maPallet;return false;}
        if(!xepVaoChong(dsChong[ik],p.day,p.ke,p) || !datPallet(dsSoDo[ik],p.day,p.ke,p.tang,p.maPallet)){
            sqlite3_finalize(st);loi="Khong the khoi phuc pallet: "+p.maPallet;return false;
        }
    }
    sqlite3_finalize(st);

    if(!prepare(db,"SELECT khoNguon,khoDich,khoangCach FROM TuyenVanChuyen ORDER BY khoNguon,khoDich",st,loi))return false;
    while(sqlite3_step(st)==SQLITE_ROW){
        string a=colText(st,0),b=colText(st,1); double km=sqlite3_column_double(st,2);
        // Do thi vo huong: chi nap mot lan cho moi cap kho.
        if(a<b && !themTuyen(doThi,a,b,km)){sqlite3_finalize(st);loi="Khong nap duoc tuyen van chuyen.";return false;}
    }
    sqlite3_finalize(st);

    if(!prepare(db,"SELECT maPhieu,maLo,maKho,maKhoDich,loaiPhieu,ngay,thang,nam,soLuong,daHoanTac FROM PhieuNhapXuat ORDER BY rowid",st,loi))return false;
    while(sqlite3_step(st)==SQLITE_ROW){
        PhieuNhapXuat p; p.maPhieu=colText(st,0);p.maLo=colText(st,1);p.maKho=colText(st,2);p.maKhoDich=colText(st,3);p.loaiPhieu=colText(st,4);
        p.ngayLap=readDate(st,5);p.soLuong=sqlite3_column_int(st,8);p.daHoanTac=sqlite3_column_int(st,9)!=0;
        NodePhieu* node=themPhieu(lichSu,p);
        if(!p.daHoanTac) dayPhieuHoanTac(stackHoanTac,node);
    }
    sqlite3_finalize(st);
    return true;
}

bool luuDuLieu(sqlite3* db, const CayMatHang& cay,
               const vector<QuanLyLo>& dsHangDoi,
               Kho dsKho[], SoDoKho dsSoDo[], HeThongChong dsChong[], int soKhoThucTe,
               const DoThiKho& doThi, const DanhSachLichSu& lichSu, string& loi) {
    (void)dsSoDo; // SoDoKho duoc khoi phuc tu toa do pallet khi nap database.
    if(!execSQL(db,"BEGIN IMMEDIATE;",loi))return false;
    const char* clearSQL="DELETE FROM TuyenVanChuyen; DELETE FROM Pallet; DELETE FROM PhieuNhapXuat; DELETE FROM LoHang; DELETE FROM MatHang; DELETE FROM Kho;";
    if(!execSQL(db,clearSQL,loi)){execSQL(db,"ROLLBACK;",loi);return false;}
    sqlite3_stmt *m=nullptr,*l=nullptr,*k=nullptr,*p=nullptr,*h=nullptr,*r=nullptr;
    auto fail=[&](){ if(m)sqlite3_finalize(m);if(l)sqlite3_finalize(l);if(k)sqlite3_finalize(k);if(p)sqlite3_finalize(p);if(h)sqlite3_finalize(h);if(r)sqlite3_finalize(r);execSQL(db,"ROLLBACK;",loi);return false;};
    if(!prepare(db,"INSERT INTO MatHang VALUES(?,?,?,?,?,?,?)",m,loi) ||
       !prepare(db,"INSERT INTO LoHang(maLo,maHang,soLuong,ngayNhapNgay,ngayNhapThang,ngayNhapNam,hanNgay,hanThang,hanNam) VALUES(?,?,?,?,?,?,?,?,?)",l,loi) ||
       !prepare(db,"INSERT INTO Kho VALUES(?,?,?,?,?,?)",k,loi) ||
       !prepare(db,"INSERT INTO Pallet(maPallet,maLo,maKho,soLuong,trongLuong,day,ke,tang,thuTuStack) VALUES(?,?,?,?,?,?,?,?,?)",p,loi) ||
       !prepare(db,"INSERT INTO PhieuNhapXuat VALUES(?,?,?,?,?,?,?,?,?,?)",h,loi) ||
       !prepare(db,"INSERT INTO TuyenVanChuyen VALUES(?,?,?)",r,loi)) return fail();

    vector<MatHang> dsMH(static_cast<size_t>(cay.soPhanTu));
    int n=layTatCaMatHang(cay, dsMH.data(), static_cast<int>(dsMH.size()));
    for(int i=0;i<n;i++){
        sqlite3_reset(m);sqlite3_clear_bindings(m);bindText(m,1,dsMH[i].maHang);bindText(m,2,dsMH[i].tenHang);bindText(m,3,dsMH[i].donViTinh);
        sqlite3_bind_int64(m,4,dsMH[i].donGia);sqlite3_bind_int(m,5,dsMH[i].coHanSuDung);sqlite3_bind_int(m,6,dsMH[i].mucTonToiThieu);sqlite3_bind_int(m,7,dsMH[i].soLuongTon);
        if(sqlite3_step(m)!=SQLITE_DONE){loi=sqlite3_errmsg(db);return fail();}
    }
    for (int i = 0; i < static_cast<int>(dsHangDoi.size()); i++) {
        for (NodeLo* q = dsHangDoi[i].hangDoi.front; q != nullptr; q = q->next) {
            sqlite3_reset(l);
            sqlite3_clear_bindings(l);
            bindText(l, 1, q->data.maLo);
            bindText(l, 2, q->data.maHang);
            sqlite3_bind_int(l, 3, q->data.soLuong);

            bindDate(l, 4, q->data.ngayNhap);
            bindDate(l, 7, q->data.hanSuDung);

            if (sqlite3_step(l) != SQLITE_DONE) {
                loi = sqlite3_errmsg(db);
                return fail();
            }
        }
    }
    for(int i=0;i<soKhoThucTe;i++){
        sqlite3_reset(k);sqlite3_clear_bindings(k);bindText(k,1,dsKho[i].maKho);bindText(k,2,dsKho[i].tenKho);bindText(k,3,dsKho[i].diaChi);
        sqlite3_bind_int(k,4,dsKho[i].soDay);sqlite3_bind_int(k,5,dsKho[i].soKe);sqlite3_bind_int(k,6,dsKho[i].soTang);
        if(sqlite3_step(k)!=SQLITE_DONE){loi=sqlite3_errmsg(db);return fail();}
    }
    int seq=0;
    for(int i=0;i<soKhoThucTe;i++){
        const HeThongChong& ht=dsChong[i];
        if(!ht.chong) continue;
        for(int d=0;d<ht.soDay;d++){
            for(int keIdx=0;keIdx<ht.soKe;keIdx++){
                vector<Pallet> v;
                for(NodePallet* q=ht.chong[d][keIdx].top;q;q=q->next)v.push_back(q->data);
                for(auto it=v.rbegin();it!=v.rend();++it){const Pallet& x=*it;
                    sqlite3_reset(p);sqlite3_clear_bindings(p);bindText(p,1,x.maPallet);bindText(p,2,x.maLo);bindText(p,3,x.maKho);
                    sqlite3_bind_int(p,4,x.soLuong);sqlite3_bind_int(p,5,x.trongLuong);sqlite3_bind_int(p,6,x.day);sqlite3_bind_int(p,7,x.ke);sqlite3_bind_int(p,8,x.tang);sqlite3_bind_int(p,9,++seq);
                    if(sqlite3_step(p)!=SQLITE_DONE){loi=sqlite3_errmsg(db);return fail();}
                }
            }
        }
    }
    for(NodePhieu* q=lichSu.head;q;q=q->next){const PhieuNhapXuat& x=q->data;
        sqlite3_reset(h);sqlite3_clear_bindings(h);bindText(h,1,x.maPhieu);bindText(h,2,x.maLo);bindText(h,3,x.maKho);bindText(h,4,x.maKhoDich);bindText(h,5,x.loaiPhieu);
        bindDate(h,6,x.ngayLap);sqlite3_bind_int(h,9,x.soLuong);sqlite3_bind_int(h,10,x.daHoanTac);
        if(sqlite3_step(h)!=SQLITE_DONE){loi=sqlite3_errmsg(db);return fail();}
    }
    for(int i=0;i<doThi.soKho;i++) for(CanhKe* c=doThi.ke[i];c;c=c->next) if(i<c->dich){
        sqlite3_reset(r);sqlite3_clear_bindings(r);bindText(r,1,doThi.dsKho[i].maKho);bindText(r,2,doThi.dsKho[c->dich].maKho);sqlite3_bind_double(r,3,c->trongSo);
        if(sqlite3_step(r)!=SQLITE_DONE){loi=sqlite3_errmsg(db);return fail();}
    }
    sqlite3_finalize(m);sqlite3_finalize(l);sqlite3_finalize(k);sqlite3_finalize(p);sqlite3_finalize(h);sqlite3_finalize(r);
    if(!execSQL(db,"COMMIT;",loi)){execSQL(db,"ROLLBACK;",loi);return false;}
    return true;
}
