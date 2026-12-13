#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <string>
#include <cstddef>
using namespace std;

#define NIL NULL

struct InfoDaerah {
    string idDaerah;
    string namaDaerah;
};

struct InfoPotensi {
    string idPotensi;
    string namaPotensi;
    double nilaiEkonomi;
};

typedef struct ElmDaerah *adrDaerah;
typedef struct ElmPotensi *adrPotensi;
typedef struct ElmRelasi *adrRelasi;

struct ElmDaerah {
    InfoDaerah info;
    adrDaerah next;
    adrRelasi firstRelasi;
};

struct ElmPotensi {
    InfoPotensi info;
    adrPotensi next;
    adrPotensi prev;
};

struct ElmRelasi {
    adrPotensi potensi;
    adrRelasi next;
};

struct ListDaerah {
    adrDaerah first;
};

struct ListPotensi {
    adrPotensi first;
    adrPotensi last;
};

void createListDaerah(ListDaerah &L);
void createListPotensi(ListPotensi &L);

adrDaerah createElmDaerah(InfoDaerah info);
adrPotensi createElmPotensi(InfoPotensi info);
adrRelasi createElmRelasi(adrPotensi P);

void deleteElmDaerah(adrDaerah &P);
void deleteElmPotensi(adrPotensi &P);
void deleteElmRelasi(adrRelasi &R);

void insertFirstDaerah(ListDaerah &L, adrDaerah P);
void insertLastPotensi(ListPotensi &L, adrPotensi P);
void insertAfterRelasi(adrDaerah D, adrRelasi Prec, adrRelasi R);

bool deleteDaerah(ListDaerah &L, string ID);
bool deletePotensi(ListPotensi &L, string ID);
void deleteRelasiByPotensi(adrDaerah D, adrPotensi P);
void deleteAllRelasi(adrDaerah D);

adrDaerah findDaerah(ListDaerah L, string ID);
adrPotensi findPotensi(ListPotensi L, string ID);
adrRelasi findRelasi(adrDaerah D, adrPotensi P);
adrRelasi findPrecRelasi(adrDaerah D, string idPotensi);

double hitungTotalNilai(adrDaerah D);
int hitungJumlahPotensi(adrDaerah D);

string bacaTeks(string pesan);
double bacaNilai(string pesan);

void tambahDaerah(ListDaerah &LD);
void tambahPotensi(ListPotensi &LP);
void buatRelasi(ListDaerah &LD, ListPotensi &LP);
void hapusDaerah(ListDaerah &LD);
void hapusPotensi(ListDaerah &LD, ListPotensi &LP);
void tampilSemuaDaerah(ListDaerah LD);
void tampilDaerahByPotensi(ListDaerah LD, ListPotensi LP);
void tampilPotensiByDaerah(ListDaerah LD);
void tampilDaerahKayaMiskin(ListDaerah LD);

void hapusSemua(ListDaerah &LD, ListPotensi &LP);

#endif
