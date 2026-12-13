#include "multilist.h"
#include <cmath>

void createListDaerah(ListDaerah &L) {
    L.first = NIL;
}

void createListPotensi(ListPotensi &L) {
    L.first = NIL;
    L.last = NIL;
}

adrDaerah createElmDaerah(InfoDaerah info) {
    adrDaerah P = new ElmDaerah;
    P->info = info;
    P->next = NIL;
    P->firstRelasi = NIL;
    return P;
}

adrPotensi createElmPotensi(InfoPotensi info) {
    adrPotensi P = new ElmPotensi;
    P->info = info;
    P->next = NIL;
    P->prev = NIL;
    return P;
}

adrRelasi createElmRelasi(adrPotensi P) {
    adrRelasi R = new ElmRelasi;
    R->potensi = P;
    R->next = NIL;
    return R;
}

void deleteElmDaerah(adrDaerah &P) {
    delete P;
    P = NIL;
}

void deleteElmPotensi(adrPotensi &P) {
    delete P;
    P = NIL;
}

void deleteElmRelasi(adrRelasi &R) {
    delete R;
    R = NIL;
}

void insertFirstDaerah(ListDaerah &L, adrDaerah P) {
    P->next = L.first;
    L.first = P;
}

void insertLastPotensi(ListPotensi &L, adrPotensi P) {
    if (L.first == NIL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertAfterRelasi(adrDaerah D, adrRelasi Prec, adrRelasi R) {
    if (Prec == NIL) {
        R->next = D->firstRelasi;
        D->firstRelasi = R;
    } else {
        R->next = Prec->next;
        Prec->next = R;
    }
}

adrDaerah findDaerah(ListDaerah L, string ID) {
    adrDaerah P = L.first;
    while (P != NIL) {
        if (P->info.idDaerah == ID) {
            return P;
        }
        P = P->next;
    }
    return NIL;
}

adrPotensi findPotensi(ListPotensi L, string ID) {
    adrPotensi P = L.first;
    while (P != NIL) {
        if (P->info.idPotensi == ID) {
            return P;
        }
        P = P->next;
    }
    return NIL;
}

adrRelasi findRelasi(adrDaerah D, adrPotensi P) {
    adrRelasi R = D->firstRelasi;
    while (R != NIL) {
        if (R->potensi == P) {
            return R;
        }
        R = R->next;
    }
    return NIL;
}

adrRelasi findPrecRelasi(adrDaerah D, string idPotensi) {
    adrRelasi Prec = NIL;
    adrRelasi R = D->firstRelasi;
    while (R != NIL && R->potensi->info.idPotensi < idPotensi) {
        Prec = R;
        R = R->next;
    }
    return Prec;
}

void deleteAllRelasi(adrDaerah D) {
    while (D->firstRelasi != NIL) {
        adrRelasi R = D->firstRelasi;
        D->firstRelasi = R->next;
        deleteElmRelasi(R);
    }
}

void deleteRelasiByPotensi(adrDaerah D, adrPotensi P) {
    adrRelasi Prec = NIL;
    adrRelasi R = D->firstRelasi;
    while (R != NIL && R->potensi != P) {
        Prec = R;
        R = R->next;
    }
    if (R != NIL) {
        if (Prec == NIL) {
            D->firstRelasi = R->next;
        } else {
            Prec->next = R->next;
        }
        deleteElmRelasi(R);
    }
}

bool deleteDaerah(ListDaerah &L, string ID) {
    adrDaerah P = L.first;
    adrDaerah Prec = NIL;
    while (P != NIL && P->info.idDaerah != ID) {
        Prec = P;
        P = P->next;
    }
    if (P == NIL) {
        return false;
    }
    if (Prec == NIL) {
        L.first = P->next;
    } else {
        Prec->next = P->next;
    }
    deleteAllRelasi(P);
    deleteElmDaerah(P);
    return true;
}

bool deletePotensi(ListPotensi &L, string ID) {
    adrPotensi P = findPotensi(L, ID);
    if (P == NIL) {
        return false;
    }
    if (P == L.first && P == L.last) {
        L.first = NIL;
        L.last = NIL;
    } else if (P == L.first) {
        L.first = P->next;
        L.first->prev = NIL;
    } else if (P == L.last) {
        L.last = P->prev;
        L.last->next = NIL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    deleteElmPotensi(P);
    return true;
}

double hitungTotalNilai(adrDaerah D) {
    double total = 0;
    adrRelasi R = D->firstRelasi;
    while (R != NIL) {
        total = total + R->potensi->info.nilaiEkonomi;
        R = R->next;
    }
    return total;
}

int hitungJumlahPotensi(adrDaerah D) {
    int n = 0;
    adrRelasi R = D->firstRelasi;
    while (R != NIL) {
        n++;
        R = R->next;
    }
    return n;
}

string bacaTeks(string pesan) {
    string s;
    cout << pesan;
    getline(cin, s);
    while (s.empty()) {
        cout << "Input tidak boleh kosong!" << endl;
        cout << pesan;
        getline(cin, s);
    }
    return s;
}

double bacaNilai(string pesan) {
    double x;
    cout << pesan;
    while (!(cin >> x) || x < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus berupa angka dan tidak boleh negatif!" << endl;
        cout << pesan;
    }
    cin.ignore(1000, '\n');
    return x;
}

void tambahDaerah(ListDaerah &LD) {
    InfoDaerah info;
    info.idDaerah = bacaTeks("ID daerah   : ");
    if (findDaerah(LD, info.idDaerah) != NIL) {
        cout << "Gagal: ID daerah " << info.idDaerah << " sudah digunakan." << endl;
        return;
    }
    info.namaDaerah = bacaTeks("Nama daerah : ");
    insertFirstDaerah(LD, createElmDaerah(info));
    cout << "Daerah " << info.namaDaerah << " berhasil ditambahkan." << endl;
}

void tambahPotensi(ListPotensi &LP) {
    InfoPotensi info;
    info.idPotensi = bacaTeks("ID potensi   : ");
    if (findPotensi(LP, info.idPotensi) != NIL) {
        cout << "Gagal: ID potensi " << info.idPotensi << " sudah digunakan." << endl;
        return;
    }
    info.namaPotensi = bacaTeks("Nama potensi : ");
    info.nilaiEkonomi = bacaNilai("Nilai ekonomi (miliar rupiah) : ");
    insertLastPotensi(LP, createElmPotensi(info));
    cout << "Potensi " << info.namaPotensi << " berhasil ditambahkan." << endl;
}

void buatRelasi(ListDaerah &LD, ListPotensi &LP) {
    if (LD.first == NIL || LP.first == NIL) {
        cout << "Data daerah atau data potensi masih kosong." << endl;
        return;
    }
    cout << "Pilih cara menentukan relasi:" << endl;
    cout << "1. Pilih daerah lalu potensi" << endl;
    cout << "2. Pilih potensi lalu daerah" << endl;
    string pilih = bacaTeks("Pilihan : ");
    while (pilih != "1" && pilih != "2") {
        cout << "Pilihan harus 1 atau 2!" << endl;
        pilih = bacaTeks("Pilihan : ");
    }
    string idD, idP;
    if (pilih == "1") {
        idD = bacaTeks("ID daerah  : ");
        idP = bacaTeks("ID potensi : ");
    } else {
        idP = bacaTeks("ID potensi : ");
        idD = bacaTeks("ID daerah  : ");
    }
    adrDaerah D = findDaerah(LD, idD);
    adrPotensi P = findPotensi(LP, idP);
    if (D == NIL) {
        cout << "Data daerah dengan ID " << idD << " tidak ditemukan." << endl;
    } else if (P == NIL) {
        cout << "Data potensi dengan ID " << idP << " tidak ditemukan." << endl;
    } else if (findRelasi(D, P) != NIL) {
        cout << "Gagal: relasi tersebut sudah ada." << endl;
    } else {
        adrRelasi R = createElmRelasi(P);
        insertAfterRelasi(D, findPrecRelasi(D, idP), R);
        cout << D->info.namaDaerah << " sekarang memiliki potensi " << P->info.namaPotensi << "." << endl;
    }
}

void hapusDaerah(ListDaerah &LD) {
    if (LD.first == NIL) {
        cout << "Data daerah kosong." << endl;
        return;
    }
    string id = bacaTeks("ID daerah yang dihapus : ");
    adrDaerah D = findDaerah(LD, id);
    if (D == NIL) {
        cout << "Data daerah dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    string nama = D->info.namaDaerah;
    deleteDaerah(LD, id);
    cout << "Daerah " << nama << " beserta seluruh relasinya berhasil dihapus." << endl;
}

void hapusPotensi(ListDaerah &LD, ListPotensi &LP) {
    if (LP.first == NIL) {
        cout << "Data potensi kosong." << endl;
        return;
    }
    string id = bacaTeks("ID potensi yang dihapus : ");
    adrPotensi P = findPotensi(LP, id);
    if (P == NIL) {
        cout << "Data potensi dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    string nama = P->info.namaPotensi;
    adrDaerah D = LD.first;
    while (D != NIL) {
        deleteRelasiByPotensi(D, P);
        D = D->next;
    }
    deletePotensi(LP, id);
    cout << "Potensi " << nama << " beserta seluruh relasinya berhasil dihapus." << endl;
}

void tampilSemuaDaerah(ListDaerah LD) {
    if (LD.first == NIL) {
        cout << "Data daerah kosong." << endl;
        return;
    }
    adrDaerah D = LD.first;
    while (D != NIL) {
        cout << "Daerah [" << D->info.idDaerah << "] " << D->info.namaDaerah << endl;
        if (D->firstRelasi == NIL) {
            cout << "   (belum memiliki potensi)" << endl;
        } else {
            adrRelasi R = D->firstRelasi;
            while (R != NIL) {
                cout << "   - [" << R->potensi->info.idPotensi << "] "
                     << R->potensi->info.namaPotensi << " (nilai "
                     << R->potensi->info.nilaiEkonomi << " miliar)" << endl;
                R = R->next;
            }
        }
        D = D->next;
    }
}

void tampilDaerahByPotensi(ListDaerah LD, ListPotensi LP) {
    if (LP.first == NIL) {
        cout << "Data potensi kosong." << endl;
        return;
    }
    string id = bacaTeks("ID potensi : ");
    adrPotensi P = findPotensi(LP, id);
    if (P == NIL) {
        cout << "Data potensi dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    cout << "Daerah yang memiliki potensi " << P->info.namaPotensi << ":" << endl;
    bool ada = false;
    adrDaerah D = LD.first;
    while (D != NIL) {
        if (findRelasi(D, P) != NIL) {
            cout << "   - [" << D->info.idDaerah << "] " << D->info.namaDaerah << endl;
            ada = true;
        }
        D = D->next;
    }
    if (!ada) {
        cout << "   (tidak ada daerah yang memiliki potensi ini)" << endl;
    }
}

void tampilPotensiByDaerah(ListDaerah LD) {
    if (LD.first == NIL) {
        cout << "Data daerah kosong." << endl;
        return;
    }
    string id = bacaTeks("ID daerah : ");
    adrDaerah D = findDaerah(LD, id);
    if (D == NIL) {
        cout << "Data daerah dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }
    cout << "Potensi yang dimiliki " << D->info.namaDaerah << ":" << endl;
    if (D->firstRelasi == NIL) {
        cout << "   (belum memiliki potensi)" << endl;
        return;
    }
    adrRelasi R = D->firstRelasi;
    while (R != NIL) {
        cout << "   - [" << R->potensi->info.idPotensi << "] "
             << R->potensi->info.namaPotensi << " (nilai "
             << R->potensi->info.nilaiEkonomi << " miliar)" << endl;
        R = R->next;
    }
}

void tampilDaerahKayaMiskin(ListDaerah LD) {
    if (LD.first == NIL) {
        cout << "Data daerah kosong." << endl;
        return;
    }
    double maks = hitungTotalNilai(LD.first);
    double mins = maks;
    adrDaerah D = LD.first;
    while (D != NIL) {
        double total = hitungTotalNilai(D);
        if (total > maks) {
            maks = total;
        }
        if (total < mins) {
            mins = total;
        }
        D = D->next;
    }
    cout << "Daerah paling kaya (total nilai " << maks << " miliar):" << endl;
    D = LD.first;
    while (D != NIL) {
        if (fabs(hitungTotalNilai(D) - maks) < 1e-9) {
            cout << "   - [" << D->info.idDaerah << "] " << D->info.namaDaerah
                 << " (" << hitungJumlahPotensi(D) << " potensi)" << endl;
        }
        D = D->next;
    }
    cout << "Daerah paling miskin (total nilai " << mins << " miliar):" << endl;
    D = LD.first;
    while (D != NIL) {
        if (fabs(hitungTotalNilai(D) - mins) < 1e-9) {
            cout << "   - [" << D->info.idDaerah << "] " << D->info.namaDaerah
                 << " (" << hitungJumlahPotensi(D) << " potensi)" << endl;
        }
        D = D->next;
    }
}

void hapusSemua(ListDaerah &LD, ListPotensi &LP) {
    while (LD.first != NIL) {
        adrDaerah D = LD.first;
        LD.first = D->next;
        deleteAllRelasi(D);
        deleteElmDaerah(D);
    }
    while (LP.first != NIL) {
        adrPotensi P = LP.first;
        LP.first = P->next;
        deleteElmPotensi(P);
    }
    LP.last = NIL;
}
