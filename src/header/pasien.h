#ifndef PASIEN_H
#define PASIEN_H

#include "diagnosis.h"      
#include "pengobatan.h"
#include "denah.h"

void daftar_checkup(User *pasien, Denah *denah, UserList *user_list);

void fitur_minum_obat(User *pasien_login, DiagnosaList *diag_list, MapPenyakit *map_penyakit);

void fitur_minum_penawar(User *pasien_login, DiagnosaList *diag_list);

#endif