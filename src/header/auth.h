#ifndef AUTH_H
#define AUTH_H

#include "user.h"
#include "denah.h"
#include "set.h"

/* Cek Login */
User* login(UserList *list, const char *username, const char *password);

/* Fungsi Login dengan UI */
User* login_ui(UserList *list);

/* Fungsi Register dengan UI */
int Register(UserList *list, const char *filename, Set *usernameSet);

/* Fungsi Lupa Password */
void lupa_password(UserList *list, const char *filename);

/* Fungsi Tambah Dokter */
int tambah_dokter(UserList *list, const char *filename, Set *usernameSet);

/* Fungsi Assign Dokter ke Ruangan */
void assign_dokter(UserList *user_list, Denah *denah);

/* Fungsi Help */
void started_help();

/* Fungsi Keluar Program */
void Exit(UserList *list, const char *filename, Denah *denah,const char *configname);

#endif