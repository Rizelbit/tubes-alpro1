#ifndef AUTH_H
#define AUTH_H

#include "user.h"
#include "denah.h"

/* Cek Login */
User* login(UserList *list, const char *username, const char *password);

/* Fungsi Login dengan UI */
User* login_ui(UserList *list);

/* Fungsi check case-insensitive */
int check_case(const char *a, const char *b);

/* Fungsi check validasi username */
int isValid_Usn(const char *username);

/* Fungsi Register dengan UI */
int Register(UserList *list, const char *filename);

/* Run Length Encoding */
void rle(const char *username, char *kodeunik);

/* Fungsi Lupa Password */
void lupa_password(UserList *list, const char *filename);

/* Fungsi Tambah Dokter */
int tambah_dokter(UserList *list, const char *filename);

/* Fungsi Assign Dokter ke Ruangan */
void assign_dokter(UserList *user_list, Denah *denah);

/* Fungsi Help */
void tampilkan_help(User *user_login);

/* Fungsi Keluar Program */
void Exit();

#endif