#ifndef UTILS_H
#define UTILS_H

#include "user.h"
#include "denah.h"

// Hilangin spasi di awal dan akhir string (in-place)
void trim(char *str);

// Konversi string ke lowercase (in-place)
void to_lowercase(char *str);

// Hilangin spasi di awal string (mengembalikan pointer baru)
char *skip_leading_space(char *str);

// Hilangin newline akhir (\n) jika ada
void strip_newline(char *str);

int binarySearch(UserList user, int low, int high, int x);

void sort_by_id(User *arr, int n, int ascending);

void sort_by_name(User *arr, int n, int ascending);

int find(UserList user, int n, int target);

void reverseArray(int arr[], int n);

/* Fungsi check case-insensitive */
int check_case(const char *a, const char *b);

/* Fungsi check validasi username */
int isValid_Usn(const char *username);

/* Run Length Encoding */
void rle(const char *username, char *kodeunik);

void remove_nonprintable(char *str);

Ruangan* cari_ruangan_dokter(Denah *denah, int id_dokter);

<<<<<<< HEAD

int folderExists(const char *path);


=======
int folderExists(const char *path);

>>>>>>> feat/alfonzo-minum_obat
#endif