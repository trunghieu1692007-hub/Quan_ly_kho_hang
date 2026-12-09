#include "4.XepChong.h"
#include <iostream>
using namespace std;

void khoiTaoChong(ChongPallet& st, int soTangToiDa) {
    st.top = nullptr;
    st.soPallet = 0;
    st.soTangToiDa = (soTangToiDa > 0) ? soTangToiDa : 0;
}

bool chongRong(const ChongPallet& st) {
    return st.top == nullptr;
}

bool chongDay(const ChongPallet& st) {
    return st.soPallet >= st.soTangToiDa;
}

bool xepLenChong(ChongPallet& st, const Pallet& p) {
    if (chongDay(st)) {
        return false;
    }

    NodePallet* nodeMoi = new NodePallet;
    nodeMoi->data = p;
    nodeMoi->data.tang = st.soPallet; // 0-based (0 .. soTangToiDa - 1), dong bo voi SoDoKho
    nodeMoi->next = st.top;

    st.top = nodeMoi;
    st.soPallet++;
    return true;
}

bool layRaKhoiChong(ChongPallet& st, Pallet& p) {
    if (chongRong(st)) {
        return false;
    }

    NodePallet* temp = st.top;
    p = temp->data;
    st.top = temp->next;

    delete temp;
    st.soPallet--;
    return true;
}

Pallet* xemDinhChong(ChongPallet& st) {
    if (chongRong(st)) {
        return nullptr;
    }
    return &(st.top->data);
}

void inChong(const ChongPallet& st) {
    if (chongRong(st)) {
        cout << "Chong pallet dang rong!\n";
        return;
    }

    cout << "=== CHONG PALLET (" << st.soPallet << "/" << st.soTangToiDa << " tang) ===\n";
    NodePallet* cur = st.top;
    while (cur != nullptr) {
        const Pallet& p = cur->data;
        cout << "Tang " << (p.tang + 1)
             << " | Ma pallet: " << p.maPallet
             << " | Ma lo: " << p.maLo
             << " | Kho: " << p.maKho
             << " | SL: " << p.soLuong
             << " | Trong luong: " << p.trongLuong
             << " | Vi tri: Day " << (p.day + 1) << " - Ke " << (p.ke + 1) << "\n";
        cur = cur->next;
    }
}

void giaiPhongChong(ChongPallet& st) {
    while (st.top != nullptr) {
        NodePallet* temp = st.top;
        st.top = st.top->next;
        delete temp;
    }
    st.soPallet = 0;
}

// ==================== QUAN LY NHIEU CHONG TRONG 1 KHO ====================

void khoiTaoHeThongChong(HeThongChong& ht, int soDay, int soKe, int soTangToiDa) {
    if (ht.chong != nullptr) {
        giaiPhongHeThongChong(ht);
    }

    ht.soDay = (soDay > 0) ? soDay : 0;
    ht.soKe = (soKe > 0) ? soKe : 0;
    ht.soTangToiDa = (soTangToiDa > 0) ? soTangToiDa : 0;

    if (ht.soDay == 0 || ht.soKe == 0) {
        ht.chong = nullptr;
        return;
    }

    ht.chong = new ChongPallet*[ht.soDay];
    for (int d = 0; d < ht.soDay; ++d) {
        ht.chong[d] = new ChongPallet[ht.soKe];
        for (int k = 0; k < ht.soKe; ++k) {
            khoiTaoChong(ht.chong[d][k], ht.soTangToiDa);
        }
    }
}

bool viTriChongHopLe(const HeThongChong& ht, int day, int ke) {
    return ht.chong != nullptr &&
           day >= 0 && day < ht.soDay &&
           ke >= 0 && ke < ht.soKe;
}

bool xepVaoChong(HeThongChong& ht, int day, int ke, Pallet& p) {
    if (!viTriChongHopLe(ht, day, ke)) {
        return false;
    }

    ChongPallet& st = ht.chong[day][ke];
    if (chongDay(st)) {
        return false;
    }

    p.day = day;
    p.ke = ke;
    p.tang = st.soPallet; // 0-based
    return xepLenChong(st, p);
}

bool xepTuDongVaoKho(HeThongChong& ht, Pallet& p) {
    if (ht.chong == nullptr) {
        return false;
    }

    for (int d = 0; d < ht.soDay; ++d) {
        for (int k = 0; k < ht.soKe; ++k) {
            if (!chongDay(ht.chong[d][k])) {
                return xepVaoChong(ht, d, k, p);
            }
        }
    }
    return false;
}

bool layRaTuChong(HeThongChong& ht, int day, int ke, Pallet& p) {
    if (!viTriChongHopLe(ht, day, ke)) {
        return false;
    }
    return layRaKhoiChong(ht.chong[day][ke], p);
}

Pallet* xemDinhChongTai(HeThongChong& ht, int day, int ke) {
    if (!viTriChongHopLe(ht, day, ke)) {
        return nullptr;
    }
    return xemDinhChong(ht.chong[day][ke]);
}

int tongSoPallet(const HeThongChong& ht) {
    if (ht.chong == nullptr) {
        return 0;
    }

    int tong = 0;
    for (int d = 0; d < ht.soDay; ++d) {
        for (int k = 0; k < ht.soKe; ++k) {
            tong += ht.chong[d][k].soPallet;
        }
    }
    return tong;
}

void inChongTai(const HeThongChong& ht, int day, int ke) {
    if (!viTriChongHopLe(ht, day, ke)) {
        cout << "Vi tri day/ke khong hop le!\n";
        return;
    }

    cout << "--- Vi tri Day " << (day + 1) << " - Ke " << (ke + 1) << " ---\n";
    inChong(ht.chong[day][ke]);
}

void inTatCaChong(const HeThongChong& ht) {
    int tong = tongSoPallet(ht);
    int sucChua = ht.soDay * ht.soKe * ht.soTangToiDa;
    cout << "=== HE THONG CHONG PALLET (" << tong << "/" << sucChua
         << " pallet | " << ht.soDay << " day x " << ht.soKe
         << " ke x " << ht.soTangToiDa << " tang) ===\n";

    if (tong == 0) {
        cout << "Kho hien chua co pallet nao!\n";
        return;
    }

    for (int d = 0; d < ht.soDay; ++d) {
        for (int k = 0; k < ht.soKe; ++k) {
            if (!chongRong(ht.chong[d][k])) {
                cout << "\n[Day " << (d + 1) << " - Ke " << (k + 1) << "]\n";
                inChong(ht.chong[d][k]);
            }
        }
    }
}

void giaiPhongHeThongChong(HeThongChong& ht) {
    if (ht.chong != nullptr) {
        for (int d = 0; d < ht.soDay; ++d) {
            for (int k = 0; k < ht.soKe; ++k) {
                giaiPhongChong(ht.chong[d][k]);
            }
            delete[] ht.chong[d];
        }
        delete[] ht.chong;
        ht.chong = nullptr;
    }
    ht.soDay = 0;
    ht.soKe = 0;
    ht.soTangToiDa = 0;
}