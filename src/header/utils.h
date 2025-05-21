#ifndef UTILS_H
#define UTILS_H

#include "user.h"

// Hilangkan spasi di awal dan akhir string (in-place)
void trim(char *str);

// Konversi string ke lowercase (in-place)
void to_lowercase(char *str);

// Hilangkan spasi di awal string (mengembalikan pointer baru)
char *skip_leading_space(char *str);

// Hilangkan newline akhir (\n) jika ada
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

#endif