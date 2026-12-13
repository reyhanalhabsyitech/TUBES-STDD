#include "RPG.h"
#include <iostream>

using namespace std;

int bacaAngka(const char prompt[], int minVal, int maxVal) {
    int nilai = 0;
    bool valid = false;
    while (!valid) {
        cout << prompt;
        if (!(cin >> nilai)) {
            cin.clear();
            char buang = '\0';
            while (cin.get(buang) && buang != '\n') {
            }
            cout << "Kesalahan: input harus berupa angka.\n";
        } else {
            char sisa = '\0';
            bool adaEkstra = false;
            while (cin.get(sisa) && sisa != '\n') {
                if (sisa != ' ' && sisa != '\t') {
                    adaEkstra = true;
                }
            }
            if (adaEkstra) {
                cout << "Kesalahan: masukkan satu angka saja.\n";
            } else if (nilai < minVal || nilai > maxVal) {
                cout << "Kesalahan: angka harus antara " << minVal << " sampai " << maxVal << ".\n";
            } else {
                valid = true;
            }
        }
    }
    return nilai;
}

void bacaTeks(const char prompt[], char hasil[], int kapasitas) {
    if (kapasitas <= 0) {
        return;
    }
    bool valid = false;
    while (!valid) {
        cout << prompt;
        cin.getline(hasil, kapasitas);
        if (cin.fail()) {
            cin.clear();
            char buang = '\0';
            while (cin.get(buang) && buang != '\n') {
            }
            cout << "Kesalahan: teks terlalu panjang (maksimal " << (kapasitas - 1) << " karakter).\n";
        } else if (teksKosong(hasil)) {
            cout << "Kesalahan: input teks tidak boleh kosong.\n";
        } else {
            valid = true;
        }
    }
}

infotypeParent mintaInputGuild(ListParent L) {
    infotypeParent data;
    bool unik = false;
    while (!unik) {
        char nama[50];
        bacaTeks("Nama Guild: ", nama, 50);
        if (findParent(L, nama) != nullptr) {
            cout << "Kesalahan: nama guild sudah terdaftar.\n";
        } else {
            salinTeks(data.namaGuild, nama, 50);
            unik = true;
        }
    }
    bacaTeks("Lokasi Guild: ", data.lokasi, 50);
    data.levelGuild = bacaAngka("Level Guild (1 sampai 100): ", 1, 100);
    return data;
}

bool simpanGuild(ListParent &L, infotypeParent data) {
    addressParent P = alokasiParent(data);
    if (P == nullptr) {
        return false;
    }
    return insertParent(L, P);
}

void tampilHasilGuild(bool berhasil) {
    if (berhasil) {
        cout << "Guild berhasil disimpan.\n";
    } else {
        cout << "Gagal menyimpan guild.\n";
    }
}

void aksiInputGuild(ListParent &L) {
    infotypeParent data = mintaInputGuild(L);
    bool berhasil = simpanGuild(L, data);
    tampilHasilGuild(berhasil);
}

infotypeChild mintaInputQuest(addressParent P) {
    infotypeChild data;
    bool unik = false;
    while (!unik) {
        char nama[50];
        bacaTeks("Nama Quest: ", nama, 50);
        if (findChild(P, nama) != nullptr) {
            cout << "Kesalahan: nama quest sudah ada di guild ini.\n";
        } else {
            salinTeks(data.namaQuest, nama, 50);
            unik = true;
        }
    }
    int levelSulit = bacaAngka("Tingkat Kesulitan (1 = Hard, 2 = Medium, 3 = Easy): ", 1, 3);
    konversiLevelKesulitan(levelSulit, data.kesulitan, 15);
    data.reward = bacaAngka("Reward (1 sampai 100000): ", 1, 100000);
    salinTeks(data.status, "Aktif", 20);
    return data;
}

bool simpanQuest(addressParent P, infotypeChild data) {
    addressChild C = alokasiChild(data);
    if (C == nullptr) {
        return false;
    }
    return insertChild(P, C);
}

void tampilHasilQuest(bool berhasil) {
    if (berhasil) {
        cout << "Quest berhasil disimpan.\n";
    } else {
        cout << "Gagal menyimpan quest.\n";
    }
}

void aksiInputQuest(ListParent L) {
    if (isEmptyParent(L)) {
        cout << "Kesalahan: belum ada guild terdaftar.\n";
        return;
    }
    char namaGuild[50];
    bacaTeks("Nama Guild tujuan: ", namaGuild, 50);
    addressParent P = findParent(L, namaGuild);
    if (P == nullptr) {
        cout << "Kesalahan: guild tidak ditemukan.\n";
        return;
    }
    infotypeChild data = mintaInputQuest(P);
    bool berhasil = simpanQuest(P, data);
    tampilHasilQuest(berhasil);
}

void subMenuInput(ListParent &L) {
    cout << "\n[ MENU INPUT ]\n";
    cout << "1. Input Guild\n";
    cout << "2. Input Quest\n";
    cout << "0. Kembali\n";
    int sub = bacaAngka("Pilih (0 sampai 2): ", 0, 2);
    if (sub == 1) {
        aksiInputGuild(L);
    } else if (sub == 2) {
        aksiInputQuest(L);
    }
}

void subMenuTampilCari(ListParent L) {
    cout << "\n[ MENU TAMPIL DAN CARI ]\n";
    cout << "1. Tampilkan Semua Guild dan Quest\n";
    cout << "2. Cari Quest\n";
    cout << "0. Kembali\n";
    int sub = bacaAngka("Pilih (0 sampai 2): ", 0, 2);
    if (sub == 1) {
        printAll(L);
    } else if (sub == 2) {
        if (isEmptyParent(L)) {
            cout << "Data guild masih kosong.\n";
        } else {
            char namaQuest[50];
            bacaTeks("Nama Quest yang dicari: ", namaQuest, 50);
            if (findChildGlobal(L, namaQuest) == 0) {
                cout << "Quest tidak ditemukan.\n";
            }
        }
    }
}

void subMenuKelola(ListParent L) {
    cout << "\n[ MENU KELOLA ]\n";
    cout << "1. Filter Quest (1 = Hard, 2 = Medium, 3 = Easy)\n";
    cout << "2. Perbarui Status Quest\n";
    cout << "0. Kembali\n";
    int sub = bacaAngka("Pilih (0 sampai 2): ", 0, 2);
    if (sub == 1) {
        if (isEmptyParent(L)) {
            cout << "Data guild masih kosong.\n";
        } else {
            int levelSulit = bacaAngka("Tingkat Kesulitan (1 = Hard, 2 = Medium, 3 = Easy): ", 1, 3);
            char target[15];
            konversiLevelKesulitan(levelSulit, target, 15);
            if (filterQuestByDifficulty(L, target) == 0) {
                cout << "Tidak ada quest dengan tingkat kesulitan tersebut.\n";
            }
        }
    } else if (sub == 2) {
        if (isEmptyParent(L)) {
            cout << "Data guild masih kosong.\n";
        } else {
            char namaGuild[50];
            bacaTeks("Nama Guild: ", namaGuild, 50);
            addressParent P = findParent(L, namaGuild);
            if (P == nullptr) {
                cout << "Kesalahan: guild tidak ditemukan.\n";
            } else {
                char namaQuest[50];
                bacaTeks("Nama Quest: ", namaQuest, 50);
                if (findChild(P, namaQuest) == nullptr) {
                    cout << "Kesalahan: quest tidak ditemukan.\n";
                } else {
                    int pilihStatus = bacaAngka("Status (1 = Aktif, 2 = Selesai): ", 1, 2);
                    char statusBaru[20];
                    if (pilihStatus == 2) {
                        salinTeks(statusBaru, "Selesai", 20);
                    } else {
                        salinTeks(statusBaru, "Aktif", 20);
                    }
                    if (updateStatusQuest(P, namaQuest, statusBaru)) {
                        cout << "Status quest diperbarui menjadi: " << deskripsiStatus(statusBaru) << "\n";
                    } else {
                        cout << "Gagal memperbarui status quest.\n";
                    }
                }
            }
        }
    }
}

void subMenuHapus(ListParent &L) {
    cout << "\n[ MENU HAPUS ]\n";
    cout << "1. Hapus Guild\n";
    cout << "2. Hapus Quest\n";
    cout << "0. Kembali\n";
    int sub = bacaAngka("Pilih (0 sampai 2): ", 0, 2);
    if (sub == 1) {
        if (isEmptyParent(L)) {
            cout << "Data guild masih kosong.\n";
        } else {
            char namaGuild[50];
            bacaTeks("Nama Guild yang dihapus: ", namaGuild, 50);
            addressParent terhapus = nullptr;
            deleteParent(L, namaGuild, terhapus);
            if (terhapus != nullptr) {
                dealokasiParent(terhapus);
                cout << "Guild berhasil dihapus.\n";
            } else {
                cout << "Kesalahan: guild tidak ditemukan.\n";
            }
        }
    } else if (sub == 2) {
        if (isEmptyParent(L)) {
            cout << "Data guild masih kosong.\n";
        } else {
            char namaGuild[50];
            bacaTeks("Nama Guild: ", namaGuild, 50);
            addressParent P = findParent(L, namaGuild);
            if (P == nullptr) {
                cout << "Kesalahan: guild tidak ditemukan.\n";
            } else {
                char namaQuest[50];
                bacaTeks("Nama Quest yang dihapus: ", namaQuest, 50);
                addressChild terhapus = nullptr;
                deleteChild(P, namaQuest, terhapus);
                if (terhapus != nullptr) {
                    dealokasiChild(terhapus);
                    cout << "Quest berhasil dihapus.\n";
                } else {
                    cout << "Kesalahan: quest tidak ditemukan.\n";
                }
            }
        }
    }
}

void tampilMenuUtama() {
    cout << "\n=== MANAJEMEN GUILD PETUALANGAN NEGORO ANGIN ===\n";
    cout << "1. Menu Input (Guild atau Quest)\n";
    cout << "2. Menu Tampil dan Cari\n";
    cout << "3. Menu Kelola (Filter atau Status)\n";
    cout << "4. Menu Hapus (Guild atau Quest)\n";
    cout << "0. Keluar\n";
    cout << "=================================================\n";
}

int main() {
    ListParent daftarGuild;
    createListParent(daftarGuild);

    int menu = -1;
    do {
        tampilMenuUtama();
        menu = bacaAngka("Pilih (0 sampai 4): ", 0, 4);

        if (menu == 1) {
            subMenuInput(daftarGuild);
        } else if (menu == 2) {
            subMenuTampilCari(daftarGuild);
        } else if (menu == 3) {
            subMenuKelola(daftarGuild);
        } else if (menu == 4) {
            subMenuHapus(daftarGuild);
        } else if (menu == 0) {
            destroyList(daftarGuild);
            cout << "Seluruh memori telah dibersihkan. Program selesai.\n";
        }
    } while (menu != 0);

    return 0;
}
