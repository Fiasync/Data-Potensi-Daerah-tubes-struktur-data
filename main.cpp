#include "multilist.h"
#include <iomanip>

int bacaMenu() {
    int x;
    cout << "Masukkan menu : ";
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus berupa angka!" << endl;
        cout << "Masukkan menu : ";
    }
    cin.ignore(1000, '\n');
    return x;
}

int main() {
    cout << fixed << setprecision(2);

    ListDaerah LD;
    ListPotensi LP;
    createListDaerah(LD);
    createListPotensi(LP);

    int pilihan;
    do {
        cout << "======= DATA POTENSI DAERAH =======" << endl;
        cout << "1. Tambah data daerah" << endl;
        cout << "2. Tambah data potensi" << endl;
        cout << "3. Tentukan relasi daerah dan potensi" << endl;
        cout << "4. Hapus data daerah" << endl;
        cout << "5. Hapus data potensi" << endl;
        cout << "6. Tampilkan semua daerah beserta potensi unggulannya" << endl;
        cout << "7. Tampilkan daerah yang memiliki potensi tertentu" << endl;
        cout << "8. Tampilkan potensi yang dimiliki suatu daerah" << endl;
        cout << "9. Tampilkan daerah paling kaya dan paling miskin" << endl;
        cout << "0. Keluar" << endl;
        pilihan = bacaMenu();
        cout << endl;

        switch (pilihan) {
        case 1:
            tambahDaerah(LD);
            break;
        case 2:
            tambahPotensi(LP);
            break;
        case 3:
            buatRelasi(LD, LP);
            break;
        case 4:
            hapusDaerah(LD);
            break;
        case 5:
            hapusPotensi(LD, LP);
            break;
        case 6:
            tampilSemuaDaerah(LD);
            break;
        case 7:
            tampilDaerahByPotensi(LD, LP);
            break;
        case 8:
            tampilPotensiByDaerah(LD);
            break;
        case 9:
            tampilDaerahKayaMiskin(LD);
            break;
        case 0:
            cout << "Program selesai." << endl;
            break;
        default:
            cout << "Menu tidak valid." << endl;
        }
        cout << endl;
    } while (pilihan != 0);

    hapusSemua(LD, LP);
    return 0;
}
