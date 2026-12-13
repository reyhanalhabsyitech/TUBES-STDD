#ifndef RPG_H_INCLUDED
#define RPG_H_INCLUDED

struct infotypeParent {
    char namaGuild[50];
    char lokasi[50];
    int levelGuild;
};
struct infotypeChild {
    char namaQuest[50];
    char kesulitan[15];
    int reward;
    char status[20];
};
struct elmParent;
struct elmChild;

typedef elmParent *addressParent;
typedef elmChild *addressChild;

struct elmChild {
    infotypeChild info;
    addressChild next;
};

struct elmParent {
    infotypeParent info;
    addressParent next;
    addressChild firstChild;
};

struct ListParent {
    addressParent first;
};

void salinTeks(char tujuan[], const char sumber[], int kapasitas);
bool samaTeks(const char a[], const char b[]);
bool teksKosong(const char a[]);
void konversiLevelKesulitan(int levelAngka, char hasil[], int kapasitas);
bool isValidKesulitan(const char kesulitan[]);
bool isValidStatus(const char status[]);
const char *deskripsiStatus(const char status[]);

bool isEmptyParent(ListParent L);
bool isEmptyChild(addressParent P);

void createListParent(ListParent &L);
addressParent alokasiParent(infotypeParent data);
void dealokasiParent(addressParent &P);

addressChild alokasiChild(infotypeChild data);
void dealokasiChild(addressChild &C);

bool insertFirstParent(ListParent &L, addressParent P);
bool insertLastParent(ListParent &L, addressParent P);
bool insertParent(ListParent &L, addressParent P);

void deleteFirstParent(ListParent &L, addressParent &P);
void deleteLastParent(ListParent &L, addressParent &P);
void deleteParent(ListParent &L, const char namaGuild[], addressParent &P);

addressParent findParent(ListParent L, const char namaGuild[]);
void printParent(ListParent L);

bool insertFirstChild(addressParent P, addressChild C);
bool insertLastChild(addressParent P, addressChild C);
bool insertChild(addressParent P, addressChild C);

void deleteFirstChild(addressParent P, addressChild &C);
void deleteLastChild(addressParent P, addressChild &C);
void deleteChild(addressParent P, const char namaQuest[], addressChild &C);

addressChild findChild(addressParent P, const char namaQuest[]);
int findChildGlobal(ListParent L, const char namaQuest[]);
void printChild(addressParent P);

void deleteAllChild(addressParent P);
void delAllParent(ListParent &L);
void destroyList(ListParent &L);

void printAll(ListParent L);
int nbChild(addressParent P);
int countChild(addressParent P);
int countActiveChild(addressParent P);
int totalRewardGuild(addressParent P);
int filterQuestByDifficulty(ListParent L, const char kesulitan[]);
bool updateStatusQuest(addressParent P, const char namaQuest[], const char statusBaru[]);

#endif // RPG_H_INCLUDED
