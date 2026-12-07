// Database.cpp - Doc/ghi du lieu bang SQLite (chi de luu file, khong thay the CTDL)
// Moi lan luu: xoa het bang roi ghi lai toan bo trong MOT giao dich (transaction),
// neu loi giua chung thi ROLLBACK nen file khong bi ghi do dang.
#include "Database.h"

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

// Ham noi bo: kiem tra bang da co cot chua (de nang cap file .db cu).
static bool coCot(sqlite3* db, const char* bang, const char* cot) {
    sqlite3_stmt* st = nullptr;
    string sql = string("PRAGMA table_info(") + bang + ")";
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &st, nullptr) != SQLITE_OK) return false;
    bool co = false;
    while (sqlite3_step(st) == SQLITE_ROW)
        if (colText(st, 1) == cot) co = true;
    sqlite3_finalize(st);
    return co;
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
    if (!execSQL(db, sql, loi)) return false;

    // Nang cap file .db cu: them cac cot moi cho PhieuNhapXuat (neu chua co).
    if (!coCot(db, "PhieuNhapXuat", "maHang")) {
        const char* nangCap = R"SQL(
        ALTER TABLE PhieuNhapXuat ADD COLUMN maHang TEXT NOT NULL DEFAULT '';
        ALTER TABLE PhieuNhapXuat ADD COLUMN maPallet TEXT NOT NULL DEFAULT '';
        ALTER TABLE PhieuNhapXuat ADD COLUMN loNgay INTEGER NOT NULL DEFAULT 0;
        ALTER TABLE PhieuNhapXuat ADD COLUMN loThang INTEGER NOT NULL DEFAULT 0;
        ALTER TABLE PhieuNhapXuat ADD COLUMN loNam INTEGER NOT NULL DEFAULT 0;
        ALTER TABLE PhieuNhapXuat ADD COLUMN hanNgay INTEGER NOT NULL DEFAULT 0;
        ALTER TABLE PhieuNhapXuat ADD COLUMN hanThang INTEGER NOT NULL DEFAULT 0;
        ALTER TABLE PhieuNhapXuat ADD COLUMN hanNam INTEGER NOT NULL DEFAULT 0;
        -- Phieu XUAT cu luu ma hang o cot maLo
        UPDATE PhieuNhapXuat SET maHang = maLo WHERE loaiPhieu = 'XUAT';
        -- Phieu NHAP cu: lay ma hang tu bang LoHang
        UPDATE PhieuNhapXuat SET maHang = COALESCE(
            (SELECT maHang FROM LoHang WHERE LoHang.maLo = PhieuNhapXuat.maLo), '')
            WHERE loaiPhieu = 'NHAP';
        )SQL";
        if (!execSQL(db, nangCap, loi)) return false;
    }
    return true;
}

bool taiDuLieu(sqlite3* db, CayMatHang& cay,
               DanhSachHangDoi& dsHangDoi,
               Kho dsKho[], SoDoKho dsSoDo[], ChongPallet dsChong[][MAX_DAY][MAX_KE], int& soKhoThucTe,
               DoThiKho& doThi, DanhSachLichSu& lichSu, StackHoanTac& stackHoanTac,
               string& loi) {
    sqlite3_stmt* st = nullptr;

    // 1. Mat hang -> cay AVL
    if (!prepare(db, "SELECT maHang,tenHang,donViTinh,donGia,coHanSuDung,mucTonToiThieu,soLuongTon FROM MatHang", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        MatHang m;
        m.maHang = colText(st, 0); m.tenHang = colText(st, 1); m.donViTinh = colText(st, 2);
        m.donGia = sqlite3_column_int64(st, 3); m.coHanSuDung = sqlite3_column_int(st, 4) != 0;
        m.mucTonToiThieu = sqlite3_column_int(st, 5); m.soLuongTon = sqlite3_column_int(st, 6);
        if (!themMatHang(cay, m)) { sqlite3_finalize(st); loi = "Ma mat hang bi trung khi nap database: " + m.maHang; return false; }
    }
    sqlite3_finalize(st);

    // 2. Lo hang -> hang doi FIFO cua tung mat hang (ORDER BY id = thu tu nhap)
    if (!prepare(db, "SELECT maLo,maHang,soLuong,ngayNhapNgay,ngayNhapThang,ngayNhapNam,hanNgay,hanThang,hanNam FROM LoHang ORDER BY id", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        LoHang l; l.maLo = colText(st, 0); l.maHang = colText(st, 1); l.soLuong = sqlite3_column_int(st, 2);
        l.ngayNhap = readDate(st, 3); l.hanSuDung = readDate(st, 6);
        int idx = timHoacTaoHangDoi(dsHangDoi, l.maHang);
        nhapLoVaoHangDoi(dsHangDoi.a[idx].hangDoi, l);
    }
    sqlite3_finalize(st);

    // 3. Kho -> mang kho, so do 3 chieu, chong pallet tung o, dinh do thi
    if (!prepare(db, "SELECT maKho,tenKho,diaChi,soDay,soKe,soTang FROM Kho ORDER BY rowid", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        if (soKhoThucTe >= MAX_KHO) { sqlite3_finalize(st); loi = "Vuot qua MAX_KHO khi nap kho."; return false; }
        Kho k; k.maKho = colText(st, 0); k.tenKho = colText(st, 1); k.diaChi = colText(st, 2);
        k.soDay = sqlite3_column_int(st, 3); k.soKe = sqlite3_column_int(st, 4); k.soTang = sqlite3_column_int(st, 5);
        int i = soKhoThucTe++;
        dsKho[i] = k;
        khoiTaoSoDo(dsSoDo[i], k);
        for (int d = 0; d < MAX_DAY; d++)
            for (int e = 0; e < MAX_KE; e++) khoiTaoChong(dsChong[i][d][e], k.soTang);
        if (!themKhoVaoDoThi(doThi, k)) { sqlite3_finalize(st); loi = "Khong nap duoc kho vao do thi: " + k.maKho; return false; }
    }
    sqlite3_finalize(st);

    // 4. Pallet: day lai vao chong cua o [day][ke] theo thu tu da push (thuTuStack tang dan).
    //    Tang duoc tinh lai tu vi tri trong chong, nen file cu co tang sai van nap dung.
    if (!prepare(db, "SELECT maPallet,maLo,maKho,soLuong,trongLuong,day,ke FROM Pallet ORDER BY thuTuStack ASC", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        Pallet p; p.maPallet = colText(st, 0); p.maLo = colText(st, 1); p.maKho = colText(st, 2);
        p.soLuong = sqlite3_column_int(st, 3); p.trongLuong = sqlite3_column_int(st, 4);
        p.day = sqlite3_column_int(st, 5); p.ke = sqlite3_column_int(st, 6); p.tang = 0;
        int ik = -1;
        for (int i = 0; i < soKhoThucTe; i++) if (dsKho[i].maKho == p.maKho) { ik = i; break; }
        if (ik < 0) { sqlite3_finalize(st); loi = "Pallet tham chieu den kho khong ton tai: " + p.maPallet; return false; }
        if (p.day < 0 || p.day >= dsSoDo[ik].soDay || p.ke < 0 || p.ke >= dsSoDo[ik].soKe) {
            sqlite3_finalize(st); loi = "Vi tri pallet khong hop le: " + p.maPallet; return false;
        }
        ChongPallet& chong = dsChong[ik][p.day][p.ke];
        if (!xepLenChong(chong, p) || !datPallet(dsSoDo[ik], p.day, p.ke, chong.top->data.tang, p.maPallet)) {
            sqlite3_finalize(st); loi = "Khong the khoi phuc pallet: " + p.maPallet; return false;
        }
    }
    sqlite3_finalize(st);

    // 5. Tuyen van chuyen: moi cap kho chi luu 1 dong, them ca hai chieu khi nap
    if (!prepare(db, "SELECT khoNguon,khoDich,khoangCach FROM TuyenVanChuyen", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        string a = colText(st, 0), b = colText(st, 1); double km = sqlite3_column_double(st, 2);
        if (!themTuyen(doThi, a, b, km)) { sqlite3_finalize(st); loi = "Khong nap duoc tuyen " + a + "-" + b; return false; }
    }
    sqlite3_finalize(st);

    // 6. Phieu -> DSLK lich su; phieu chua hoan tac -> stack hoan tac
    if (!prepare(db, "SELECT maPhieu,maLo,maKho,maKhoDich,loaiPhieu,ngay,thang,nam,soLuong,daHoanTac,"
                     "maHang,maPallet,loNgay,loThang,loNam,hanNgay,hanThang,hanNam FROM PhieuNhapXuat ORDER BY rowid", st, loi)) return false;
    while (sqlite3_step(st) == SQLITE_ROW) {
        PhieuNhapXuat p;
        p.maPhieu = colText(st, 0); p.maLo = colText(st, 1); p.maKho = colText(st, 2); p.maKhoDich = colText(st, 3);
        p.loaiPhieu = colText(st, 4); p.ngayLap = readDate(st, 5); p.soLuong = sqlite3_column_int(st, 8);
        p.daHoanTac = sqlite3_column_int(st, 9) != 0;
        p.maHang = colText(st, 10); p.maPallet = colText(st, 11);
        p.ngayNhapLo = readDate(st, 12); p.hanLo = readDate(st, 15);
        NodePhieu* node = themPhieu(lichSu, p);
        if (!p.daHoanTac) dayPhieuHoanTac(stackHoanTac, node);
    }
    sqlite3_finalize(st);
    return true;
}

// Ham noi bo: huy cac cau lenh va ROLLBACK khi luu loi.
static bool huyLuu(sqlite3* db, sqlite3_stmt* ds[], int n, string& loi) {
    if (loi.empty()) loi = sqlite3_errmsg(db);   // lay thong bao loi truoc khi huy
    for (int i = 0; i < n; i++) if (ds[i]) sqlite3_finalize(ds[i]);
    string bo;
    execSQL(db, "ROLLBACK;", bo);
    return false;
}

bool luuDuLieu(sqlite3* db, const CayMatHang& cay,
               const DanhSachHangDoi& dsHangDoi,
               Kho dsKho[], ChongPallet dsChong[][MAX_DAY][MAX_KE], int soKhoThucTe,
               const DoThiKho& doThi, const DanhSachLichSu& lichSu, string& loi) {
    loi.clear();
    if (!execSQL(db, "BEGIN IMMEDIATE;", loi)) return false;
    sqlite3_stmt* lenh[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
    if (!execSQL(db, "DELETE FROM TuyenVanChuyen; DELETE FROM Pallet; DELETE FROM PhieuNhapXuat; "
                     "DELETE FROM LoHang; DELETE FROM MatHang; DELETE FROM Kho;", loi))
        return huyLuu(db, lenh, 6, loi);
    sqlite3_stmt*& m = lenh[0]; sqlite3_stmt*& l = lenh[1]; sqlite3_stmt*& k = lenh[2];
    sqlite3_stmt*& p = lenh[3]; sqlite3_stmt*& h = lenh[4]; sqlite3_stmt*& r = lenh[5];
    if (!prepare(db, "INSERT INTO MatHang VALUES(?,?,?,?,?,?,?)", m, loi) ||
        !prepare(db, "INSERT INTO LoHang(maLo,maHang,soLuong,ngayNhapNgay,ngayNhapThang,ngayNhapNam,hanNgay,hanThang,hanNam) VALUES(?,?,?,?,?,?,?,?,?)", l, loi) ||
        !prepare(db, "INSERT INTO Kho VALUES(?,?,?,?,?,?)", k, loi) ||
        !prepare(db, "INSERT INTO Pallet(maPallet,maLo,maKho,soLuong,trongLuong,day,ke,tang,thuTuStack) VALUES(?,?,?,?,?,?,?,?,?)", p, loi) ||
        !prepare(db, "INSERT INTO PhieuNhapXuat(maPhieu,maLo,maKho,maKhoDich,loaiPhieu,ngay,thang,nam,soLuong,daHoanTac,"
                     "maHang,maPallet,loNgay,loThang,loNam,hanNgay,hanThang,hanNam) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)", h, loi) ||
        !prepare(db, "INSERT INTO TuyenVanChuyen VALUES(?,?,?)", r, loi))
        return huyLuu(db, lenh, 6, loi);

    // 1. Mat hang: duyet giua cay ra mang cap phat dong
    MatHang* dsMH = new MatHang[cay.soPhanTu > 0 ? cay.soPhanTu : 1];
    int n = layTatCaMatHang(cay, dsMH, cay.soPhanTu);
    for (int i = 0; i < n; i++) {
        sqlite3_reset(m); sqlite3_clear_bindings(m);
        bindText(m, 1, dsMH[i].maHang); bindText(m, 2, dsMH[i].tenHang); bindText(m, 3, dsMH[i].donViTinh);
        sqlite3_bind_int64(m, 4, dsMH[i].donGia); sqlite3_bind_int(m, 5, dsMH[i].coHanSuDung);
        sqlite3_bind_int(m, 6, dsMH[i].mucTonToiThieu); sqlite3_bind_int(m, 7, dsMH[i].soLuongTon);
        if (sqlite3_step(m) != SQLITE_DONE) { delete[] dsMH; return huyLuu(db, lenh, 6, loi); }
    }
    delete[] dsMH;

    // 2. Lo hang: duyet tung hang doi tu dau den cuoi (giu thu tu FIFO qua cot id)
    for (int i = 0; i < dsHangDoi.soLuong; i++) {
        for (NodeLo* q = dsHangDoi.a[i].hangDoi.front; q != nullptr; q = q->next) {
            sqlite3_reset(l); sqlite3_clear_bindings(l);
            bindText(l, 1, q->data.maLo); bindText(l, 2, q->data.maHang);
            sqlite3_bind_int(l, 3, q->data.soLuong);
            bindDate(l, 4, q->data.ngayNhap); bindDate(l, 7, q->data.hanSuDung);
            if (sqlite3_step(l) != SQLITE_DONE) return huyLuu(db, lenh, 6, loi);
        }
    }

    // 3. Kho
    for (int i = 0; i < soKhoThucTe; i++) {
        sqlite3_reset(k); sqlite3_clear_bindings(k);
        bindText(k, 1, dsKho[i].maKho); bindText(k, 2, dsKho[i].tenKho); bindText(k, 3, dsKho[i].diaChi);
        sqlite3_bind_int(k, 4, dsKho[i].soDay); sqlite3_bind_int(k, 5, dsKho[i].soKe); sqlite3_bind_int(k, 6, dsKho[i].soTang);
        if (sqlite3_step(k) != SQLITE_DONE) return huyLuu(db, lenh, 6, loi);
    }

    // 4. Pallet: moi chong ghi tu DAY len DINH (de khi nap, push lai dung thu tu)
    int seq = 0;
    for (int i = 0; i < soKhoThucTe; i++)
        for (int d = 0; d < MAX_DAY; d++)
            for (int e = 0; e < MAX_KE; e++) {
                ChongPallet& chong = dsChong[i][d][e];
                if (chong.soPallet == 0) continue;
                Pallet* tam = new Pallet[chong.soPallet];
                int c = chong.soPallet;
                for (NodePallet* q = chong.top; q != nullptr; q = q->next) tam[--c] = q->data;  // dao nguoc
                for (int j = 0; j < chong.soPallet; j++) {
                    const Pallet& x = tam[j];
                    sqlite3_reset(p); sqlite3_clear_bindings(p);
                    bindText(p, 1, x.maPallet); bindText(p, 2, x.maLo); bindText(p, 3, x.maKho);
                    sqlite3_bind_int(p, 4, x.soLuong); sqlite3_bind_int(p, 5, x.trongLuong);
                    sqlite3_bind_int(p, 6, x.day); sqlite3_bind_int(p, 7, x.ke); sqlite3_bind_int(p, 8, x.tang);
                    sqlite3_bind_int(p, 9, ++seq);
                    if (sqlite3_step(p) != SQLITE_DONE) { delete[] tam; return huyLuu(db, lenh, 6, loi); }
                }
                delete[] tam;
            }

    // 5. Phieu
    for (NodePhieu* q = lichSu.head; q != nullptr; q = q->next) {
        const PhieuNhapXuat& x = q->data;
        sqlite3_reset(h); sqlite3_clear_bindings(h);
        bindText(h, 1, x.maPhieu); bindText(h, 2, x.maLo); bindText(h, 3, x.maKho); bindText(h, 4, x.maKhoDich);
        bindText(h, 5, x.loaiPhieu); bindDate(h, 6, x.ngayLap); sqlite3_bind_int(h, 9, x.soLuong);
        sqlite3_bind_int(h, 10, x.daHoanTac);
        bindText(h, 11, x.maHang); bindText(h, 12, x.maPallet);
        bindDate(h, 13, x.ngayNhapLo); bindDate(h, 16, x.hanLo);
        if (sqlite3_step(h) != SQLITE_DONE) return huyLuu(db, lenh, 6, loi);
    }

    // 6. Tuyen: moi canh vo huong chi ghi 1 lan (i < chi so dinh dich)
    for (int i = 0; i < doThi.soKho; i++)
        for (CanhKe* c = doThi.ke[i]; c != nullptr; c = c->next)
            if (i < c->dich) {
                sqlite3_reset(r); sqlite3_clear_bindings(r);
                bindText(r, 1, doThi.dsKho[i].maKho); bindText(r, 2, doThi.dsKho[c->dich].maKho);
                sqlite3_bind_double(r, 3, c->trongSo);
                if (sqlite3_step(r) != SQLITE_DONE) return huyLuu(db, lenh, 6, loi);
            }

    for (int i = 0; i < 6; i++) sqlite3_finalize(lenh[i]);
    if (!execSQL(db, "COMMIT;", loi)) { string bo; execSQL(db, "ROLLBACK;", bo); return false; }
    return true;
}
