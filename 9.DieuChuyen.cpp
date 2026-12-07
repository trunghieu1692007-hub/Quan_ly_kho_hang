// 9.DieuChuyen.cpp - Chuc nang 8: Dieu chuyen giua nhieu kho (do thi + duong di ngan nhat)
// Do thi vo huong (sach muc 7.1), bieu dien bang danh sach ke (muc 7.2.2).
// Duong di ngan nhat: Dijkstra (muc 7.6.1), cai dat bang mang (muc 7.6.2).
#include "9.DieuChuyen.h"
#include <iomanip>

const double VO_CUNG = 1e18;   // khoang cach "chua toi duoc"

// Muc dich: tao do thi rong.
void khoiTaoDoThi(DoThiKho& g) {
    g.soKho = 0;
    for (int i = 0; i < MAX_KHO; i++) g.ke[i] = nullptr;
}

// Muc dich: tim chi so dinh cua kho theo ma (tim tuan tu, muc 6.1.1).
// Vao: g, maKho. Ra: chi so, -1 neu khong co.
int chiSoKho(const DoThiKho& g, const string& maKho) {
    for (int i = 0; i < g.soKho; i++)
        if (g.dsKho[i].maKho == maKho) return i;
    return -1;
}

// Muc dich: them mot kho (dinh) vao do thi.
// Ra: false neu day hoac trung ma.
bool themKhoVaoDoThi(DoThiKho& g, const Kho& kho) {
    if (g.soKho >= MAX_KHO) return false;
    if (chiSoKho(g, kho.maKho) != -1) return false;
    g.dsKho[g.soKho] = kho;
    g.ke[g.soKho] = nullptr;
    g.soKho++;
    return true;
}

// Ham noi bo: them canh u -> v vao dau danh sach ke cua u.
static void themCanhMotChieu(DoThiKho& g, int u, int v, double trongSo) {
    CanhKe* moi = new CanhKe;
    moi->dich = v;
    moi->trongSo = trongSo;
    moi->next = g.ke[u];
    g.ke[u] = moi;
}

// Ham noi bo: tim canh u -> v, nullptr neu chua co.
static CanhKe* timCanh(const DoThiKho& g, int u, int v) {
    for (CanhKe* c = g.ke[u]; c != nullptr; c = c->next)
        if (c->dich == v) return c;
    return nullptr;
}

// Muc dich: them tuyen van chuyen hai chieu giua hai kho.
// Neu tuyen da co thi cap nhat khoang cach moi (khong tao canh trung).
// Ra: false neu kho khong ton tai, trung nhau, hoac khoang cach <= 0.
bool themTuyen(DoThiKho& g, const string& nguon, const string& dich, double khoangCach) {
    int u = chiSoKho(g, nguon);
    int v = chiSoKho(g, dich);
    if (u == -1 || v == -1 || u == v) return false;
    if (khoangCach <= 0) return false;      // Dijkstra yeu cau trong so khong am

    CanhKe* uv = timCanh(g, u, v);
    if (uv != nullptr) {                    // da co tuyen: cap nhat ca hai chieu
        uv->trongSo = khoangCach;
        timCanh(g, v, u)->trongSo = khoangCach;
        return true;
    }
    themCanhMotChieu(g, u, v, khoangCach);
    themCanhMotChieu(g, v, u, khoangCach);  // do thi vo huong
    return true;
}

// Muc dich: tim duong di ngan nhat tu kho nguon den kho dich bang Dijkstra.
// Y tuong:
//   - d[i]: khoang cach ngan nhat tam thoi tu nguon den i; truoc[i]: dinh di truoc i.
//   - Moi buoc chon dinh chua co dinh co d nho nhat, co dinh no,
//     roi "noi long" (relax) cac canh ke: neu d[u] + w < d[v] thi cap nhat d[v].
// Vao: g, nguon, dich. Ra: true neu co duong;
//   duongDi[] (ma kho tu nguon -> dich), soDinh, tongKhoangCach qua tham so.
bool timDuongNganNhat(const DoThiKho& g, const string& nguon, const string& dich,
                      string duongDi[], int& soDinh, double& tongKhoangCach) {
    soDinh = 0;
    tongKhoangCach = 0;
    int s = chiSoKho(g, nguon);
    int t = chiSoKho(g, dich);
    if (s == -1 || t == -1) return false;

    double d[MAX_KHO];
    int truoc[MAX_KHO];
    bool coDinh[MAX_KHO];
    for (int i = 0; i < g.soKho; i++) {
        d[i] = VO_CUNG;
        truoc[i] = -1;
        coDinh[i] = false;
    }
    d[s] = 0;

    for (int lan = 0; lan < g.soKho; lan++) {
        // 1. Chon dinh u chua co dinh co d[u] nho nhat
        int u = -1;
        for (int i = 0; i < g.soKho; i++)
            if (!coDinh[i] && (u == -1 || d[i] < d[u])) u = i;
        if (u == -1 || d[u] >= VO_CUNG) break;   // cac dinh con lai khong toi duoc
        coDinh[u] = true;
        if (u == t) break;                        // da co dinh dich, dung som

        // 2. Noi long cac canh ke cua u
        for (CanhKe* c = g.ke[u]; c != nullptr; c = c->next) {
            int v = c->dich;
            if (!coDinh[v] && d[u] + c->trongSo < d[v]) {
                d[v] = d[u] + c->trongSo;
                truoc[v] = u;
            }
        }
    }

    if (d[t] >= VO_CUNG) return false;            // khong co duong

    // 3. Truy vet nguoc tu dich ve nguon, roi dao nguoc mang
    int dem = 0;
    for (int v = t; v != -1; v = truoc[v]) {
        duongDi[dem] = g.dsKho[v].maKho;
        dem++;
    }
    for (int i = 0, j = dem - 1; i < j; i++, j--) {
        string tam = duongDi[i];
        duongDi[i] = duongDi[j];
        duongDi[j] = tam;
    }
    soDinh = dem;
    tongKhoangCach = d[t];
    return true;
}

// Muc dich: in danh sach kho va cac tuyen ke.
void inDoThi(const DoThiKho& g) {
    if (g.soKho == 0) {
        cout << "Chua co kho nao.\n";
        return;
    }
    cout << "Danh sach kho va tuyen van chuyen:\n";
    for (int i = 0; i < g.soKho; i++) {
        cout << " " << left << setw(6) << g.dsKho[i].maKho
             << "(" << g.dsKho[i].tenKho << ") -> ";
        if (g.ke[i] == nullptr) cout << "(chua co tuyen)";
        for (CanhKe* c = g.ke[i]; c != nullptr; c = c->next) {
            cout << g.dsKho[c->dich].maKho << ":" << c->trongSo << "km";
            if (c->next != nullptr) cout << ", ";
        }
        cout << "\n";
    }
}

// Muc dich: giai phong moi canh.
void giaiPhongDoThi(DoThiKho& g) {
    for (int i = 0; i < g.soKho; i++) {
        CanhKe* c = g.ke[i];
        while (c != nullptr) {
            CanhKe* xoa = c;
            c = c->next;
            delete xoa;
        }
        g.ke[i] = nullptr;
    }
    g.soKho = 0;
}

// ============================================================
// ----- Nang cap: bang khoang cach va goi y kho gan nhat -----
// ============================================================

// Muc dich: voi moi kho dich, goi lai timDuongNganNhat va in khoang cach + duong di.
// Vao: g, nguon. Ra: khong.
void inBangKhoangCach(const DoThiKho& g, const string& nguon) {
    if (chiSoKho(g, nguon) == -1) { cout << "Kho nguon khong ton tai.\n"; return; }
    cout << "Khoang cach ngan nhat tu " << nguon << ":\n";
    for (int i = 0; i < g.soKho; i++) {
        const string& dich = g.dsKho[i].maKho;
        if (dich == nguon) continue;
        string duong[MAX_KHO];
        int soDinh;
        double km;
        cout << "  -> " << left << setw(6) << dich;
        if (!timDuongNganNhat(g, nguon, dich, duong, soDinh, km)) {
            cout << "khong co duong\n";
            continue;
        }
        cout << right << setw(8) << km << " km   ";
        for (int j = 0; j < soDinh; j++) cout << duong[j] << (j + 1 < soDinh ? " - " : "\n");
    }
}

// Muc dich: tim kho gan nhat (theo duong di ngan nhat) trong cac kho co duocChon[i] = true.
// Vao: g, nguon, duocChon. Ra: chi so kho, -1 neu khong co; khoangCach qua tham so.
int timKhoGanNhat(const DoThiKho& g, const string& nguon, const bool duocChon[], double& khoangCach) {
    int tot = -1;
    khoangCach = 0;
    for (int i = 0; i < g.soKho; i++) {
        if (!duocChon[i] || g.dsKho[i].maKho == nguon) continue;
        string duong[MAX_KHO];
        int soDinh;
        double km;
        if (timDuongNganNhat(g, nguon, g.dsKho[i].maKho, duong, soDinh, km) && (tot == -1 || km < khoangCach)) {
            tot = i;
            khoangCach = km;
        }
    }
    return tot;
}
