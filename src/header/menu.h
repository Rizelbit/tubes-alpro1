#ifndef MENU_H
#define MENU_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "header/menu_user.h"
#include "header/user.h"
#include "header/auth.h"
#include "header/denah.h"
#include "header/utils.h"
#include "header/diagnosis.h"
#include "header/pengobatan.h"
#include "header/pasien.h"
#include "header/set.h"
#include "header/queueLL.h"
#include "header/save.h"
#include "header/ui.h"

void menu_manager(User *user_login, DiagnosaList *diagnosaList, UserList *users, Denah *denah_rs, Set *usernameSet, const char *filename);
void menu_dokter(User *user_login, DiagnosaList *diagnosaList, UserList *users, Denah *denah_rs);
void menu_pasien(User *user_login, DiagnosaList *diagnosaList, UserList *users, Denah *denah_rs);

#endif