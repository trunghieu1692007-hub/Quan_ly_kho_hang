/* 5.ViTriLuuTru.cpp - Chuc nang 4: Vi tri luu tru (day, ke, tang) bang mang 3 chieu
#include "5.ViTriLuuTru.h"

void khoiTaoSoDo(SoDoKho& sd, const Kho& kho) {
    // TODO: gan maKho, soDay, soKe, soTang (khong vuot MAX_*), dat moi o = ""
}

bool oHopLe(const SoDoKho& sd, int day, int ke, int tang) {
    // TODO: kiem tra chi so nam trong gioi han
    return false;
}

bool oTrong(const SoDoKho& sd, int day, int ke, int tang) {
    // TODO
    return false;
}

bool timOTrong(const SoDoKho& sd, int& day, int& ke, int& tang) {
    // TODO: tim o trong dau tien, tra vi tri qua tham so
    return false;
}

bool datPallet(SoDoKho& sd, int day, int ke, int tang, const string& maPallet) {
    // TODO: false neu o khong hop le hoac da co pallet
    return false;
}

bool giaiPhongO(SoDoKho& sd, int day, int ke, int tang) {
    // TODO
    return false;
}

bool timViTriPallet(const SoDoKho& sd, const string& maPallet, int& day, int& ke, int& tang) {
    // TODO: tim pallet trong mang, tra vi tri qua tham so
    return false;
}

int demOTrong(const SoDoKho& sd) {
    // TODO
    return 0;
}

int demODaDung(const SoDoKho& sd) {
    // TODO
    return 0;
}

void inSoDo(const SoDoKho& sd) {
    // TODO
}*/

#include "5.ViTriLuuTru.h"

// 1. Khoi tao so do kho
void khoiTaoSoDo(SoDoKho& sd, const Kho& kho) {
    sd.maKho = kho.maKho;

    // Gioi han kich thuoc kho khong vuot qua MAX_*
    sd.soDay = kho.soDay;
    sd.soKe = kho.soKe;
    sd.soTang = kho.soTang;

    if (sd.soDay < 0) sd.soDay = 0;
    if (sd.soDay > MAX_DAY) sd.soDay = MAX_DAY;

    if (sd.soKe < 0) sd.soKe = 0;
    if (sd.soKe > MAX_KE) sd.soKe = MAX_KE;

    if (sd.soTang < 0) sd.soTang = 0;
    if (sd.soTang > MAX_TANG) sd.soTang = MAX_TANG;

    // Lam trong tat ca cac o trong mang 3 chieu
    for (int d = 0; d < MAX_DAY; d++) {
        for (int k = 0; k < MAX_KE; k++) {
            for (int t = 0; t < MAX_TANG; t++) {
                sd.o[d][k][t] = "";
            }
        }
    }
}

// 2. Kiem tra vi tri co hop le khong
bool oHopLe(const SoDoKho& sd, int day, int ke, int tang) {
    return day >= 0 && day < sd.soDay &&
           ke >= 0 && ke < sd.soKe &&
           tang >= 0 && tang < sd.soTang &&
           day < MAX_DAY &&
           ke < MAX_KE &&
           tang < MAX_TANG;
}

// 3. Kiem tra o co trong khong
bool oTrong(const SoDoKho& sd, int day, int ke, int tang) {
    if (!oHopLe(sd, day, ke, tang)) {
        return false;
    }

    return sd.o[day][ke][tang].empty();
}

// 4. Tim o trong dau tien
bool timOTrong(const SoDoKho& sd, int& day, int& ke, int& tang) {
    day = -1;
    ke = -1;
    tang = -1;

    for (int d = 0; d < sd.soDay && d < MAX_DAY; d++) {
        for (int k = 0; k < sd.soKe && k < MAX_KE; k++) {
            for (int t = 0; t < sd.soTang && t < MAX_TANG; t++) {
                if (sd.o[d][k][t].empty()) {
                    day = d;
                    ke = k;
                    tang = t;
                    return true;
                }
            }
        }
    }

    return false;
}

// 5. Dat pallet vao mot o
bool datPallet(SoDoKho& sd, int day, int ke, int tang,
               const string& maPallet) {
    if (!oHopLe(sd, day, ke, tang)) {
        return false;
    }

    if (!sd.o[day][ke][tang].empty()) {
        return false;
    }

    if (maPallet.empty()) {
        return false;
    }

    sd.o[day][ke][tang] = maPallet;
    return true;
}

// 6. Giai phong o kho
bool giaiPhongO(SoDoKho& sd, int day, int ke, int tang) {
    if (!oHopLe(sd, day, ke, tang)) {
        return false;
    }

    if (sd.o[day][ke][tang].empty()) {
        return false;
    }

    sd.o[day][ke][tang] = "";
    return true;
}

// 7. Tim vi tri cua pallet
bool timViTriPallet(const SoDoKho& sd, const string& maPallet,
                    int& day, int& ke, int& tang) {
    day = -1;
    ke = -1;
    tang = -1;

    if (maPallet.empty()) {
        return false;
    }

    for (int d = 0; d < sd.soDay && d < MAX_DAY; d++) {
        for (int k = 0; k < sd.soKe && k < MAX_KE; k++) {
            for (int t = 0; t < sd.soTang && t < MAX_TANG; t++) {
                if (sd.o[d][k][t] == maPallet) {
                    day = d;
                    ke = k;
                    tang = t;
                    return true;
                }
            }
        }
    }

    return false;
}

// 8. Dem so o trong
int demOTrong(const SoDoKho& sd) {
    int dem = 0;

    for (int d = 0; d < sd.soDay && d < MAX_DAY; d++) {
        for (int k = 0; k < sd.soKe && k < MAX_KE; k++) {
            for (int t = 0; t < sd.soTang && t < MAX_TANG; t++) {
                if (sd.o[d][k][t].empty()) {
                    dem++;
                }
            }
        }
    }

    return dem;
}

// 9. Dem so o da su dung
int demODaDung(const SoDoKho& sd) {
    int dem = 0;

    for (int d = 0; d < sd.soDay && d < MAX_DAY; d++) {
        for (int k = 0; k < sd.soKe && k < MAX_KE; k++) {
            for (int t = 0; t < sd.soTang && t < MAX_TANG; t++) {
                if (!sd.o[d][k][t].empty()) {
                    dem++;
                }
            }
        }
    }

    return dem;
}

// 10. In so do kho
void inSoDo(const SoDoKho& sd) {
    cout << "\n========== SO DO KHO ==========\n";
    cout << "Ma kho: " << sd.maKho << "\n";
    cout << "So day: " << sd.soDay << "\n";
    cout << "So ke: " << sd.soKe << "\n";
    cout << "So tang: " << sd.soTang << "\n";

    if (sd.soDay <= 0 || sd.soKe <= 0 || sd.soTang <= 0) {
        cout << "Kho chua co vi tri luu tru.\n";
        return;
    }

    for (int d = 0; d < sd.soDay && d < MAX_DAY; d++) {
        cout << "\n--- Day " << d + 1 << " ---\n";

        for (int k = 0; k < sd.soKe && k < MAX_KE; k++) {
            cout << "Ke " << k + 1 << ":\n";

            for (int t = 0; t < sd.soTang && t < MAX_TANG; t++) {
                cout << "  Tang " << t + 1 << ": ";

                if (sd.o[d][k][t].empty()) {
                    cout << "[TRONG]";
                } else {
                    cout << sd.o[d][k][t];
                }

                cout << "\n";
            }
        }
    }

    cout << "\nSo o trong: " << demOTrong(sd) << "\n";
    cout << "So o da dung: " << demODaDung(sd) << "\n";
    cout << "===============================\n";
}
