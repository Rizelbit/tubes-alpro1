#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/diagnosis.h"
#include "header/denah.h"
#include "header/utils.h"
#include "header/pengobatan.h"

void CreateDiagnosaList(DiagnosaList *list) {
    list->size = 0;
}

DiagnosaPasien* findDiagnosaByUserId(DiagnosaList *list, int user_id) {
    for (int i = 0; i < list->size; i++) {
        if (list->data[i].user_id == user_id) {
            return &list->data[i];
        }
    }
    return NULL;
}

void addDiagnosaPasien(DiagnosaList *list, int user_id) {
    if (list->size >= MAX_USERS) return;
    DiagnosaPasien *dp = &list->data[list->size++];
    dp->user_id = user_id;
    dp->penyakit_terdiagnosis[0] = '\0';
    dp->jumlah_resep = 0;
    dp->jumlah_diminu = 0;
    for (int i = 0; i < MAX_OBAT_PER_PASIEN; i++) {
        dp->resep_obat[i][0] = '\0';
        dp->obat_diminu[i][0] = '\0';
    }
}

void CreatePenyakitList(PenyakitList *list) {
    list->size = 0;
}

// Parser penyakit.csv  
int parsePenyakitCSV(PenyakitList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Gagal membuka file penyakit.csv");
        return 0;
    }

    char line[MAX_LINE_LENGTH];
    char *token;

    // Baca header
    if (!fgets(line, sizeof(line), file)) {
        fclose(file);
        return 0;
    }

    char *header_tokens[MAX_KRITERIA * 2 + 1];
    int header_count = 0;

    token = strtok(line, ",\n");
    while (token && header_count < MAX_KRITERIA * 2 + 1) {
        header_tokens[header_count++] = token;
        token = strtok(NULL, ",\n");
    }

    while (fgets(line, sizeof(line), file)) {
        if (list->size >= MAX_PENYAKIT) break;

        Penyakit *p = &list->data[list->size];
        list->size++;

        token = strtok(line, ",\n");
        if (!token) continue;

        strncpy(p->nama_penyakit, token, MAX_FIELD_LENGTH);
        p->nama_penyakit[MAX_FIELD_LENGTH - 1] = '\0';

        int k = 0;
        for (int i = 1; i < header_count; i += 2) {
            char *min_str = strtok(NULL, ",\n");
            char *max_str = strtok(NULL, ",\n");
            if (!min_str || !max_str) break;

            float batas_min = atof(min_str);
            float batas_max = atof(max_str);

            strncpy(p->nama_kriteria[k], header_tokens[i], MAX_FIELD_LENGTH);
            char *pos = strstr(p->nama_kriteria[k], "_min");
            if (pos) *pos = '\0';

            p->batas_bawah[k] = batas_min;
            p->batas_atas[k] = batas_max;

            k++;
            if (k >= MAX_KRITERIA) break;
        }

        p->jumlah_kriteria = k;
    }

    fclose(file);
    return 1;
}

// Fungsi bantu cek kriteria pasien sesuai penyakit p
bool cek_kondisi_pasien_terpenuhi(Penyakit *p, User *pasien) {
    for (int i = 0; i < p->jumlah_kriteria; i++) {
        float nilai = 0;

        // Cocokkin nama kriteria ke atribut pasien
        if (strcmp(p->nama_kriteria[i], "suhu_tubuh") == 0) {
            nilai = pasien->suhu_tubuh;
        } else if (strcmp(p->nama_kriteria[i], "tekanan_sistolik") == 0) {
            nilai = pasien->tekanan_darah_sistolik;
        } else if (strcmp(p->nama_kriteria[i], "tekanan_diastolik") == 0) {
            nilai = pasien->tekanan_darah_diastolik;
        } else if (strcmp(p->nama_kriteria[i], "detak_jantung") == 0) {
            nilai = pasien->detak_jantung;
        } else if (strcmp(p->nama_kriteria[i], "saturasi_oksigen") == 0) {
            nilai = pasien->saturasi_oksigen;
        } else if (strcmp(p->nama_kriteria[i], "kadar_gula_darah") == 0) {
            nilai = pasien->kadar_gula_darah;
        } else if (strcmp(p->nama_kriteria[i], "berat_badan") == 0) {
            nilai = pasien->berat_badan;
        } else if (strcmp(p->nama_kriteria[i], "tinggi_badan") == 0) {
            nilai = pasien->tinggi_badan;
        } else if (strcmp(p->nama_kriteria[i], "kadar_kolesterol") == 0) {
            nilai = pasien->kadar_kolesterol;
        } else if (strcmp(p->nama_kriteria[i], "kadar_kolesterol_ldl") == 0) {
            nilai = pasien->kadar_kolesterol_ldl;
        } else if (strcmp(p->nama_kriteria[i], "trombosit") == 0) {
            nilai = pasien->trombosit;
        } else {
            return false;
        }

        if (nilai < p->batas_bawah[i] || nilai > p->batas_atas[i]) {
            return false;
        }
    }
    return true;
}

// Fungsi utama diagnosa pasien 
void diagnosis_pasien(User *pasien, DiagnosaPasien *diagnosa, PenyakitList *list) {
    // Reset diagnosa dulu
    diagnosa->penyakit_terdiagnosis[0] = '\0';

    for (int i = 0; i < list->size; i++) {
        if (cek_kondisi_pasien_terpenuhi(&list->data[i], pasien)) {
            strncpy(diagnosa->penyakit_terdiagnosis, list->data[i].nama_penyakit, MAX_FIELD_LENGTH);
            diagnosa->penyakit_terdiagnosis[MAX_FIELD_LENGTH - 1] = '\0';
            return;
        }
    }

    // Jika tidak cocok penyakit apapun, diagnosa tetap kosong
}

void geser_pasien_dalam_ruangan(Ruangan *r) {
    for (int i = 1; i < r->jumlah_pasien; i++) {
        r->pasien[i - 1] = r->pasien[i];
    }
    r->jumlah_pasien--;
    if (r->jumlah_pasien == 0) {
        memset(&r->pasien[0], 0, sizeof(PasienNode));
    }
}

void fitur_diagnosis(User *dokter_login, Denah *denah, UserList *user_list, DiagnosaList *diag_list, PenyakitList *penyakit_list) {
    Ruangan *ruang = cari_ruangan_dokter(denah, dokter_login->id);
    if (!ruang) {
        printf("\nDOKTER BELUM ASSIGNED KE RUANGAN MANA PUN!\n");
        return;
    }
    if (ruang->jumlah_pasien == 0) {
        printf("\nTIDAK ADA PASIEN UNTUK DIPERIKSA DI DALAM RUANGAN!\n");
        return;
    }
    
    User *user_pasien = &ruang->pasien[0].pasien;
    DiagnosaPasien *dp = findDiagnosaByUserId(diag_list, user_pasien->id);
    if (!dp) {
        addDiagnosaPasien(diag_list, user_pasien->id);
        dp = findDiagnosaByUserId(diag_list, user_pasien->id);
    }
    extern PasienPengobatan pasien_aktif;
    strcpy(pasien_aktif.nama, user_pasien->username);
    strcpy(pasien_aktif.penyakit, dp->penyakit_terdiagnosis);
    pasien_aktif.sudah_diagnosis = 1;
    pasien_aktif.sudah_minum_semua_obat = 0;
    pasien_aktif.jumlah_obat_diminum = 0;
    pasien_aktif.resep_obat = NULL;
    if (strlen(user_pasien->riwayat_penyakit) > 0) {
        strcpy(dp->penyakit_terdiagnosis, user_pasien->riwayat_penyakit);
        dp->penyakit_terdiagnosis[MAX_FIELD_LENGTH - 1] = '\0';

        printf("%s memiliki riwayat penyakit %s.\n", user_pasien->username, dp->penyakit_terdiagnosis);
        printf("Langsung lanjut ke proses pengobatan...\n");

        strcpy(pasien_aktif.penyakit, dp->penyakit_terdiagnosis);

        fitur_ngobatin_dokter(dokter_login, denah, user_list, diag_list, &map_pengobatan);
        return;
    } else {
        diagnosis_pasien(user_pasien, dp, penyakit_list);
    }

    if (strlen(dp->penyakit_terdiagnosis) == 0) {
        printf("%s tidak terdiagnosis penyakit apapun!\n", user_pasien->username);

        for (int i = 1; i < ruang->jumlah_pasien; i++) {
            ruang->pasien[i - 1] = ruang->pasien[i];
        }
        ruang->jumlah_pasien--;
        if (ruang->jumlah_pasien == 0) {
            memset(&ruang->pasien[0], 0, sizeof(PasienNode));
        }
        if (ruang->jumlah_pasien < ruang->kapasitas && !isEmptyLL(&ruang->antrian)) {
            PasienNode next;
            dequeue(&ruang->antrian, &next);
            ruang->pasien[ruang->jumlah_pasien++] = next;
        }
        if (ruang->jumlah_pasien < ruang->kapasitas && !isEmptyLL(&ruang->antrian)) {
            PasienNode next;
            dequeue(&ruang->antrian, &next);
            ruang->pasien[ruang->jumlah_pasien++] = next;
        }
    } else {
        printf("%s terdiagnosa penyakit %s!\n", user_pasien->username, dp->penyakit_terdiagnosis);
    }
}