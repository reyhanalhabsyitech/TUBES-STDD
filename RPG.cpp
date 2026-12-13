#include "RPG.h"
#include <iostream>

using namespace std;

void salinTeks(char tujuan[], const char sumber[], int kapasitas) {
    if (kapasitas <= 0) {
        return;
    }
    int i = 0;
    while (sumber[i] != '\0' && i < kapasitas - 1) {
        tujuan[i] = sumber[i];
        i++;
    }
    tujuan[i] = '\0';
}
bool samaTeks(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}
bool teksKosong(const char a[]) {
    return a[0] == '\0';
}
void konversiLevelKesulitan(int levelAngka, char hasil[], int kapasitas) {
    if (levelAngka == 1) {
        salinTeks(hasil, "Hard", kapasitas);
    } else if (levelAngka == 2) {
        salinTeks(hasil, "Medium", kapasitas);
    } else if (levelAngka == 3) {
        salinTeks(hasil, "Easy", kapasitas);
    } else {
        salinTeks(hasil, "", kapasitas);
    }
}
bool isValidKesulitan(const char kesulitan[]) {
    return samaTeks(kesulitan, "Hard") || samaTeks(kesulitan, "Medium") || samaTeks(kesulitan, "Easy");
}
bool isValidStatus(const char status[]) {
    return samaTeks(status, "Aktif") || samaTeks(status, "Selesai");
}
const char *deskripsiStatus(const char status[]) {
    if (samaTeks(status, "Aktif")) {
        return "Aktif (Sedang dikerjakan)";
    }
    if (samaTeks(status, "Selesai")) {
        return "Selesai (Sudah diselesaikan)";
    }
    return "Status tidak diketahui";
}
bool isEmptyParent(ListParent L) {
    return L.first == nullptr;
}

bool isEmptyChild(addressParent P) {
    if (P == nullptr) {
        return true;
    }
    return P->firstChild == nullptr;
}

void createListParent(ListParent &L) {
    L.first = nullptr;
}

addressParent alokasiParent(infotypeParent data) {
    addressParent P = new elmParent;
    salinTeks(P->info.namaGuild, data.namaGuild, 50);
    salinTeks(P->info.lokasi, data.lokasi, 50);
    P->info.levelGuild = data.levelGuild;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

void dealokasiParent(addressParent &P) {
    delete P;
    P = nullptr;
}

addressChild alokasiChild(infotypeChild data) {
    addressChild C = new elmChild;
    salinTeks(C->info.namaQuest, data.namaQuest, 50);
    salinTeks(C->info.kesulitan, data.kesulitan, 15);
    C->info.reward = data.reward;
    salinTeks(C->info.status, data.status, 20);
    C->next = nullptr;
    return C;
}

void dealokasiChild(addressChild &C) {
    delete C;
    C = nullptr;
}

bool insertFirstParent(ListParent &L, addressParent P) {
    if (P == nullptr) {
        return false;
    }
    P->next = L.first;
    L.first = P;
    return true;
}

bool insertLastParent(ListParent &L, addressParent P) {
    if (P == nullptr) {
        return false;
    }
    P->next = nullptr;
    if (isEmptyParent(L)) {
        L.first = P;
    } else {
        addressParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

bool insertParent(ListParent &L, addressParent P) {
    return insertLastParent(L, P);
}

void deleteFirstParent(ListParent &L, addressParent &P) {
    if (isEmptyParent(L)) {
        P = nullptr;
        return;
    }
    P = L.first;
    L.first = P->next;
    P->next = nullptr;
    deleteAllChild(P);
}

void deleteLastParent(ListParent &L, addressParent &P) {
    if (isEmptyParent(L)) {
        P = nullptr;
        return;
    }
    if (L.first->next == nullptr) {
        P = L.first;
        L.first = nullptr;
        deleteAllChild(P);
        return;
    }
    addressParent prev = nullptr;
    addressParent curr = L.first;
    while (curr->next != nullptr) {
        prev = curr;
        curr = curr->next;
    }
    P = curr;
    prev->next = nullptr;
    deleteAllChild(P);
}

void deleteParent(ListParent &L, const char namaGuild[], addressParent &P) {
    P = nullptr;
    if (isEmptyParent(L)) {
        return;
    }
    addressParent prev = nullptr;
    addressParent curr = L.first;
    while (curr != nullptr && !samaTeks(curr->info.namaGuild, namaGuild)) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return;
    }
    if (prev == nullptr) {
        L.first = curr->next;
    } else {
        prev->next = curr->next;
    }
    P = curr;
    P->next = nullptr;
    deleteAllChild(P);
}
addressParent findParent(ListParent L, const char namaGuild[]) {
    addressParent curr = L.first;
    while (curr != nullptr) {
        if (samaTeks(curr->info.namaGuild, namaGuild)) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}
void printParent(ListParent L) {
    if (isEmptyParent(L)) {
        cout << "Daftar guild masih kosong.\n";
        return;
    }
    int nomor = 1;
    addressParent curr = L.first;
    while (curr != nullptr) {
        cout << nomor << ". Guild: " << curr->info.namaGuild
             << " | Lokasi: " << curr->info.lokasi
             << " | Level: " << curr->info.levelGuild
             << " | Jumlah Quest: " << countChild(curr) << "\n";
        nomor++;
        curr = curr->next;
    }
}
bool insertFirstChild(addressParent P, addressChild C) {
    if (P == nullptr || C == nullptr) {
        return false;
    }
    C->next = P->firstChild;
    P->firstChild = C;
    return true;
}
bool insertLastChild(addressParent P, addressChild C) {
    if (P == nullptr || C == nullptr) {
        return false;
    }
    C->next = nullptr;
    if (isEmptyChild(P)) {
        P->firstChild = C;
    } else {
        addressChild Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
    return true;
}
bool insertChild(addressParent P, addressChild C) {
    return insertLastChild(P, C);
}
void deleteFirstChild(addressParent P, addressChild &C) {
    C = nullptr;
    if (P == nullptr || isEmptyChild(P)) {
        return;
    }
    C = P->firstChild;
    P->firstChild = C->next;
    C->next = nullptr;
}
void deleteLastChild(addressParent P, addressChild &C) {
    C = nullptr;
    if (P == nullptr || isEmptyChild(P)) {
        return;
    }
    if (P->firstChild->next == nullptr) {
        C = P->firstChild;
        P->firstChild = nullptr;
        return;
    }
    addressChild prev = nullptr;
    addressChild curr = P->firstChild;
    while (curr->next != nullptr) {
        prev = curr;
        curr = curr->next;
    }
    C = curr;
    prev->next = nullptr;
}
void deleteChild(addressParent P, const char namaQuest[], addressChild &C) {
    C = nullptr;
    if (P == nullptr || isEmptyChild(P)) {
        return;
    }
    addressChild prev = nullptr;
    addressChild curr = P->firstChild;
    while (curr != nullptr && !samaTeks(curr->info.namaQuest, namaQuest)) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) {
        return;
    }
    if (prev == nullptr) {
        P->firstChild = curr->next;
    } else {
        prev->next = curr->next;
    }
    C = curr;
    C->next = nullptr;
}
addressChild findChild(addressParent P, const char namaQuest[]) {
    if (P == nullptr) {
        return nullptr;
    }
    addressChild curr = P->firstChild;
    while (curr != nullptr) {
        if (samaTeks(curr->info.namaQuest, namaQuest)) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}
int findChildGlobal(ListParent L, const char namaQuest[]) {
    int jumlahDitemukan = 0;
    addressParent currParent = L.first;
    while (currParent != nullptr) {
        addressChild ketemu = findChild(currParent, namaQuest);
        if (ketemu != nullptr) {
            jumlahDitemukan++;
            cout << "   - Guild: " << currParent->info.namaGuild
                 << " | Kesulitan: " << ketemu->info.kesulitan
                 << " | Reward: " << ketemu->info.reward
                 << " | Status: " << deskripsiStatus(ketemu->info.status) << "\n";
        }
        currParent = currParent->next;
    }
    return jumlahDitemukan;
}
void printChild(addressParent P) {
    if (P == nullptr) {
        cout << "Guild tidak ditemukan.\n";
        return;
    }
    if (isEmptyChild(P)) {
        cout << "   (Belum ada quest pada guild ini)\n";
        return;
    }
    int idx = 1;
    addressChild curr = P->firstChild;
    while (curr != nullptr) {
        cout << "   " << idx << ". Quest: " << curr->info.namaQuest
             << " | Kesulitan: " << curr->info.kesulitan
             << " | Reward: " << curr->info.reward
             << " | Status: " << deskripsiStatus(curr->info.status) << "\n";
        idx++;
        curr = curr->next;
    }
}
void deleteAllChild(addressParent P) {
    if (P == nullptr) {
        return;
    }
    addressChild curr = P->firstChild;
    while (curr != nullptr) {
        addressChild nextNode = curr->next;
        dealokasiChild(curr);
        curr = nextNode;
    }
    P->firstChild = nullptr;
}
void delAllParent(ListParent &L) {
    addressParent curr = L.first;
    while (curr != nullptr) {
        addressParent nextParent = curr->next;
        deleteAllChild(curr);
        dealokasiParent(curr);
        curr = nextParent;
    }
    L.first = nullptr;
}

void destroyList(ListParent &L) {
    delAllParent(L);
}
void printAll(ListParent L) {
    if (isEmptyParent(L)) {
        cout << "Data guild dan quest masih kosong.\n";
        return;
    }
    int noGuild = 1;
    addressParent currParent = L.first;
    while (currParent != nullptr) {
        cout << "========================================\n";
        cout << noGuild << ". Guild: " << currParent->info.namaGuild
             << " (Lokasi: " << currParent->info.lokasi << ", Level " << currParent->info.levelGuild << ")\n";
        cout << "   Total Quest: " << countChild(currParent)
             << " | Quest Aktif: " << countActiveChild(currParent)
             << " | Total Reward: " << totalRewardGuild(currParent) << "\n";
        printChild(currParent);
        noGuild++;
        currParent = currParent->next;
    }
    cout << "========================================\n";
}
int nbChild(addressParent P) {
    return countChild(P);
}
int countChild(addressParent P) {
    if (P == nullptr) {
        return 0;
    }
    int jumlah = 0;
    addressChild curr = P->firstChild;
    while (curr != nullptr) {
        jumlah++;
        curr = curr->next;
    }
    return jumlah;
}
int countActiveChild(addressParent P) {
    if (P == nullptr) {
        return 0;
    }
    int aktif = 0;
    addressChild curr = P->firstChild;
    while (curr != nullptr) {
        if (samaTeks(curr->info.status, "Aktif")) {
            aktif++;
        }
        curr = curr->next;
    }
    return aktif;
}
int totalRewardGuild(addressParent P) {
    if (P == nullptr) {
        return 0;
    }
    int total = 0;
    addressChild curr = P->firstChild;
    while (curr != nullptr) {
        total += curr->info.reward;
        curr = curr->next;
    }
    return total;
}
int filterQuestByDifficulty(ListParent L, const char kesulitan[]) {
    int jumlahCocok = 0;
    addressParent currParent = L.first;
    while (currParent != nullptr) {
        addressChild currChild = currParent->firstChild;
        while (currChild != nullptr) {
            if (samaTeks(currChild->info.kesulitan, kesulitan)) {
                jumlahCocok++;
                cout << "   " << jumlahCocok << ". Guild: " << currParent->info.namaGuild
                     << " | Quest: " << currChild->info.namaQuest
                     << " | Reward: " << currChild->info.reward
                     << " | Status: " << deskripsiStatus(currChild->info.status) << "\n";
            }
            currChild = currChild->next;
        }
        currParent = currParent->next;
    }
    return jumlahCocok;
}
bool updateStatusQuest(addressParent P, const char namaQuest[], const char statusBaru[]) {
    if (!isValidStatus(statusBaru)) {
        return false;
    }
    addressChild target = findChild(P, namaQuest);
    if (target == nullptr) {
        return false;
    }
    salinTeks(target->info.status, statusBaru, 20);
    return true;
}
