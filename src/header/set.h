#ifndef SET_H
#define SET_H

#define HASH_TABLE_SIZE 1031

typedef struct SetNode {
    char key[64];
    struct SetNode *next;
} SetNode;

typedef struct {
    SetNode *table[HASH_TABLE_SIZE];
} Set;

// Inisialisasi set kosong
void CreateSet(Set *set);

// Cek apakah val sudah ada dalam set
int isInSet(Set *set, const char *val);

// Tambahkan val ke set jika belum ada
void insertSet(Set *set, const char *val);

// Bebaskan seluruh memori dalam set
void freeSet(Set *set);

#endif