#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "header/user.h"
#include "header/diagnosis.h"
#include "header/ui.h"

void CreateUserList(UserList *list){
    list->size = 0;
}

void ParseLine(char *line, User *user){
    int field = 0;
    char *start = line;

    for (char *ptr = line;*ptr;ptr++){
        if (*ptr == ';' || *ptr == '\n'){
            char temp[MAX_FIELD_LENGTH];
            int len = ptr - start;
            strncpy(temp, start, len);
            temp[len] = '\0';

            switch(field){
                case 0: user->id = atoi(temp); break;
                case 1: strcpy(user->username, temp); break;
                case 2: strcpy(user->password, temp); break;
                case 3: strcpy(user->role, temp); break;
                case 4: strcpy(user->riwayat_penyakit, temp); break;
                case 5: user->suhu_tubuh = atof(temp); break;
                case 6: user->tekanan_darah_sistolik = atoi(temp); break;
                case 7: user->tekanan_darah_diastolik = atoi(temp); break;
                case 8: user->detak_jantung = atoi(temp); break;
                case 9: user->saturasi_oksigen = atof(temp); break;
                case 10: user->kadar_gula_darah = atoi(temp); break;
                case 11: user->berat_badan = atof(temp); break;
                case 12: user->tinggi_badan = atoi(temp); break;
                case 13: user->kadar_kolesterol= atoi(temp); break;
                case 14: user->kadar_kolesterol_ldl = atoi(temp); break;
                case 15: user->trombosit = atoi(temp); break;
                case 16: user->aura = atoi(temp); break;
            }

            start = ptr + 1;
            field++;
        }
    }
}

void load_users(UserList *list, const char *filename){
    FILE *file = fopen(filename, "r");
    if (!file){
        printMerah("[!] Error: Tidak bisa membuka file "); printKuningBold(filename); printf("\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file)){
        if (list->size >= MAX_USERS) break;

        User user;
        ParseLine(line, &user);
        list->data[list->size++] = user;
    }

    fclose(file);
}

void save_users(UserList *list, const char *filename){
    FILE *file = fopen(filename, "w");
    if (!file){
        printMerah("[!] Gagal menyimpan data ke file:  "); printKuningBold(filename); printf("\n");
        return;
    }

    fprintf(file, "id;username;password;role;riwayat_penyakit;suhu_tubuh;tekanan_darah_sistolik;tekanan_darah_diastolik;detak_jantung;saturasi_oksigen;kadar_gula_darah;berat_badan;tinggi_badan;kadar_kolesterol;kadar_kolesterol_ldl;trombosit;aura\n");

    
    for (int i = 0;i < list->size;i++){
        User *u = &list->data[i];
            fprintf(file, "%d;%s;%s;%s;%s;%.1f;%d;%d;%d;%.1f;%d;%.1f;%d;%d;%d;%d;%d\n",
            u->id,
            u->username,
            u->password,
            u->role,
            u->riwayat_penyakit,
            u->suhu_tubuh,
            u->tekanan_darah_sistolik,
            u->tekanan_darah_diastolik,
            u->detak_jantung,
            u->saturasi_oksigen,
            u->kadar_gula_darah,
            u->berat_badan,
            u->tinggi_badan,
            u->kadar_kolesterol,
            u->kadar_kolesterol_ldl,
            u->trombosit,
            u->aura
        );
    }
    
    fclose(file);
}

void syncDiagnosaListWithUserList(UserList *userList, DiagnosaList *diagnosaList) {
    CreateDiagnosaList(diagnosaList);
    for (int i = 0; i < userList->size; i++) {
        addDiagnosaPasien(diagnosaList, userList->data[i].id);
    }
}

User* get_user_by_id(UserList *list, int id) {
    for (int i = 0; i < list->size; i++) {
        if (list->data[i].id == id) {
            return &list->data[i];
        }
    }
    return NULL;
}

extern UserList userList; // kalau global
extern Denah denah;       // kalau global