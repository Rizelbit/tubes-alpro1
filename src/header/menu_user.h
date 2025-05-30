#ifndef MENU_USER_H
#define MENU_USER_H

#include "user.h"
#include "utils.h"
#include "denah.h"
#include "diagnosis.h"

void lihat_user(UserList *list, const char *filterRole);

void cariUser(UserList *user_list);

void cariPasien(UserList *user_list);

void cariDokter(UserList *user_list);

void lihat_antrian_pasien(UserList *user_list, Denah *denah, int pasien_id);

#endif