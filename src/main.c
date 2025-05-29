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
<<<<<<< HEAD

=======
>>>>>>> feat/alfonzo-minum_obat

MapPenyakit map_pengobatan;
PasienPengobatan pasien_aktif; 

int main(int argc, char *argv[]) {
<<<<<<< HEAD

=======
>>>>>>> feat/alfonzo-minum_obat
    UserList users;
    CreateUserList(&users);
    char filename[256];
    char configname[256];

<<<<<<< HEAD


    Denah denah_rs;


    if (argc == 2) 
    {
        // Mode dengan parameter folder
=======
    Denah denah_rs;

    if (argc == 2) 
    {
>>>>>>> feat/alfonzo-minum_obat
        char folderPath[256];
        sprintf(folderPath, "data/%s", argv[1]);

        if (!folderExists(folderPath)) {
            printf("Folder \"%s\" tidak ditemukan.\n", argv[1]);
            return 1;
        }

<<<<<<< HEAD
        // Load data dari folder
=======
>>>>>>> feat/alfonzo-minum_obat
        sprintf(filename, "data/%s/user.csv", argv[1]);
        sprintf(configname, "data/%s/config.txt", argv[1]);
        load_users(&users, filename);
        load_config(configname, &denah_rs, &users);
        printf("Selamat datang kembali di rumah sakit Nimons !\n");
    } 
    else if (argc == 1) {
<<<<<<< HEAD
        // Mode default/manual: load dari file/user.csv dan file/config.txt
=======
>>>>>>> feat/alfonzo-minum_obat
        strcpy(filename, "file/user.csv");
        strcpy(configname, "file/config.txt");
        load_users(&users, filename);
        load_config(configname, &denah_rs, &users);
    } else {
<<<<<<< HEAD
        // Salah penggunaan
=======
>>>>>>> feat/alfonzo-minum_obat
        printf("Penggunaan salah!\n");
        printf("Usage: ./main [nama_folder]\n");
        return 1;
    }

    Set usernameSet;
    CreateSet(&usernameSet);

    for (int i = 0; i < users.size; i++) {
        insertSet(&usernameSet, users.data[i].username);
    }

<<<<<<< HEAD


=======
>>>>>>> feat/alfonzo-minum_obat
    DiagnosaList diagnosaList;
    CreateDiagnosaList(&diagnosaList);

    PenyakitList penyakitList;
    CreatePenyakitList(&penyakitList);
    if (!parsePenyakitCSV(&penyakitList, "file/penyakit.csv")) {
        printf("Gagal memuat data penyakit!\n");
    }

    for (int i = 0; i < users.size; i++) {
        addDiagnosaPasien(&diagnosaList, users.data[i].id);
    }

    init_map_penyakit(&map_pengobatan);
    load_data_pengobatan("file/penyakit.csv", "file/obat.csv", "file/obat_penyakit.csv", &map_pengobatan);

    char input[MAX_INPUT_LENGTH];
    User *user_login = NULL;

    while (1) {
        printf("\n>>> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "LOGIN") == 0) {
            user_login = login_ui(&users);
            if (user_login) {
                if (strcmp(user_login->role, "Dokter") == 0) {
                    Ruangan *ruang = cari_ruangan_dokter(&denah_rs, user_login->id);
                    if (!ruang) {
                        printf("Anda belum ditugaskan ke ruangan mana pun. Silakan hubungi Manager untuk melakukan ASSIGN_DOKTER.\n");
                    }
                }

                while (1) {
                    printf("\n>>> ");
                    if (!fgets(input, sizeof(input), stdin)) break;
                    input[strcspn(input, "\n")] = '\0';

                    if (strcmp(input, "LOGOUT") == 0) {
                        printf("Sayonara!\n");
                        user_login = NULL;
                        break;
                    }
                    else if (strcmp(input, "HELP") == 0) {
                        tampilkan_help(user_login);
                    }
                    else if (strcmp(input, "LIHAT_DENAH") == 0) {
                        tampilkan_denah(&denah_rs);
                    }
                    else if (strncmp(input, "LIHAT_RUANGAN ", 13) == 0) {
                        char *id_ruangan = input + 13;
                        trim(id_ruangan);
                        tampilkan_detail_ruangan(&denah_rs, id_ruangan);
                    }
                    else if (strcmp(input, "DIAGNOSIS") == 0) {
                        if (strcmp(user_login->role, "Dokter") == 0) {
                            fitur_diagnosis(user_login, &denah_rs, &users, &diagnosaList, &penyakitList);
                        } else if (strcmp(user_login->role, "Pasien") == 0){
                            int pasien_ditemukan = 0;
                            for (int i = 0; i < users.size; i++) {
                                DiagnosaPasien *d = findDiagnosaByUserId(&diagnosaList, users.data[i].id);
                                if (d && d->penyakit_terdiagnosis[0] == '\0') {
                                    diagnosis_pasien(&users.data[i], d, &penyakitList);
                                    if (d->penyakit_terdiagnosis[0] == '\0') {
                                        printf("\n%s tidak terdiagnosis penyakit apapun!\n", users.data[i].username);
                                    } else {
                                        printf("\n%s terdiagnosa penyakit %s!\n", users.data[i].username, d->penyakit_terdiagnosis);

                                        if (strcmp(users.data[i].username, pasien_aktif.nama) == 0) {
                                            strcpy(pasien_aktif.penyakit, d->penyakit_terdiagnosis);
                                            pasien_aktif.sudah_diagnosis = 1;
                                            pasien_aktif.sudah_minum_semua_obat = 0;
                                            pasien_aktif.jumlah_obat_diminum = 0;
                                            pasien_aktif.resep_obat = NULL;
                                        }
                                    }
                                    pasien_ditemukan = 1;
                                    break;
                                }
                            }
                            if (!pasien_ditemukan) {
                                printf("\nTidak ada pasien untuk diperiksa!\n");
                            }
                        } else {
                            printf("Akses ditolak. Hanya dokter yang dapat melakukan diagnosa.\n");
                        }
                    }
                    else if (strcmp(input, "NGOBATIN") == 0) {
                        if (strcmp(user_login->role, "Dokter") == 0) {
                            fitur_ngobatin_dokter(user_login, &denah_rs, &users, &diagnosaList, &map_pengobatan);
                        } else {
                            printf("Akses ditolak. Hanya Dokter yang dapat mengobati pasien.\n");
                        }
                    }
                    else if (strcmp(input, "PULANGDOK") == 0) {
                        if (strcmp(user_login->role, "Pasien") == 0) {
                            if (strcmp(user_login->role, "Dokter") == 0) {
                                Ruangan *ruang = cari_ruangan_dokter(&denah_rs, user_login->id);
                                if (!ruang) {
                                    printf("Anda belum ditugaskan ke ruangan mana pun. Silakan hubungi Manager untuk melakukan ASSIGN_DOKTER.\n");
                                }
                            }
                                fitur_pulangdok(user_login, &diagnosaList, &users, &denah_rs);
                            } else {
                                printf("Akses ditolak. Hanya Pasien yang dapat menggunakan perintah ini.\n");
                            }
                    } 
                    else if (strcmp(input, "LIHAT_ANTRIAN") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            lihat_semua_antrian(&denah_rs);
                        } else {
                            printf("Anda tidak memiliki akses untuk perintah ini.\n");
                        }
                    }
                    else if (strcmp(input, "TAMBAH_DOKTER") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            tambah_dokter(&users, filename, &usernameSet);
                        } else {
                            printf("Akses ditolak. Hanya Manager yang bisa menambahkan dokter.\n");
                        }
                    }
                    else if (strcmp(input, "ASSIGN_DOKTER") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            assign_dokter(&users, &denah_rs);
                        } else {
                            printf("Akses ditolak. Hanya Manager yang bisa assign dokter.\n");
                        }
                    }
                    else if (strcmp(input, "LIHAT_USER") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            lihat_user(&users, "ALL");
                        } else {
                            printf("Akses ditolak. Hanya Manager yang bisa melihat daftar user.\n");
                        }
                    }
                    else if (strcmp(input, "LIHAT_DOKTER") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            lihat_user(&users, "Dokter");
                        } else {
                            printf("Akses ditolak. Hanya Manager yang bisa melihat daftar dokter.\n");
                        }
                    }
                    else if (strcmp(input, "LIHAT_PASIEN") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            lihat_user(&users, "Pasien");
                        } else {
                            printf("Akses ditolak. Hanya Manager yang bisa melihat daftar pasien.\n");
                        }
                    }
                    else if (strcmp(input, "CARI_USER") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            cariUser(&users);
                        } else {
                            printf("Akses ditolak. Hanya Manager yang memiliki akses.\n");
                        }
                    }
                    else if (strcmp(input, "CARI_PASIEN") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            cariPasien(&users);
                        } else {
                            printf("Akses ditolak. Hanya Manager yang memiliki akses.\n");
                        }
                    }
                    else if (strcmp(input, "CARI_DOKTER") == 0) {
                        if (strcmp(user_login->role, "Manager") == 0) {
                            cariDokter(&users);
                        } else {
                            printf("Akses ditolak. Hanya Manager yang memiliki akses.\n");
                        }
                    }
                    else if (strcmp(input, "UBAH_DENAH") == 0){
                        if (strcmp(user_login->role, "Manager") == 0) {
                            int baris_new, kolom_new;
                            char temp_input[10];

                            printf("Baris baru: ");
                            fgets(temp_input, sizeof(temp_input), stdin);
                            trim(temp_input);
                            baris_new = atoi(temp_input);

                            printf("\nKolom baru: ");
                            fgets(temp_input, sizeof(temp_input), stdin);
                            trim(temp_input);
                            kolom_new = atoi(temp_input);

                            ubah_denah(&denah_rs, &users, baris_new, kolom_new);
                        }
                        else{
                            printf("Akses ditolak. Hanya Manager yang memiliki akses.\n");
                        }
                    }
                    else if (strcmp(input, "PINDAH_DOKTER") == 0){
                        if (strcmp(user_login->role, "Manager") == 0) {
                            char rAsal[10];
                            char rTujuan[10];

                            printf("Ruangan Asal: ");
                            fgets(rAsal, sizeof(rAsal), stdin);
                            trim(rAsal);

                            printf("Ruangan Tujuan: ");
                            fgets(rTujuan, sizeof(rTujuan), stdin);
                            trim(rTujuan);

                            pindah_dokter(&denah_rs, &users, rAsal, rTujuan);
                        }
                        else{
                            printf("Akses ditolak. Hanya Manager yang memiliki akses.\n");
                        }
                    }
                    else if (strcmp(input, "ANTRIAN") == 0) {
                        if (strcmp(user_login->role, "Pasien") == 0) {
                            if (strcmp(user_login->role, "Dokter") == 0) {
                                Ruangan *ruang = cari_ruangan_dokter(&denah_rs, user_login->id);
                                if (!ruang) {
                                    printf("Anda belum ditugaskan ke ruangan mana pun. Silakan hubungi Manager untuk melakukan ASSIGN_DOKTER.\n");
                                }
                            }
                            lihat_antrian_pasien(&users, &denah_rs, user_login->id);
                        } else {
                            printf("Akses ditolak. Hanya Pasien yang bisa melihat daftar pasien.\n");
                        }
                    }
                    else if (strcmp(input, "DAFTAR_CHECKUP") == 0) {
                        if (strcmp(user_login->role, "Pasien") == 0){
                            daftar_checkup(user_login, &denah_rs);
                        } else{
                            printf("Akses ditolak. Hanya pasien yang dapat mendaftar check-up.\n");
                        }
                    }
                    else if (strcmp(input, "MINUM_OBAT") == 0) {
                        if (strcmp(user_login->role, "Pasien") == 0){
                            fitur_minum_obat(user_login, &diagnosaList, &map_pengobatan);
                        } else{
                            printf("Akses ditolak. Hanya pasien yang dapat mengakses fitur MINUM_OBAT.\n");
                        }
                    }
                    else if (strcmp(input, "PENAWAR") == 0) {
                        if (strcmp(user_login->role, "Pasien") == 0){
                            fitur_minum_penawar(user_login, &diagnosaList);
                        } else {
                            printf("Akses ditolak. Hanya pasien yang dapat mengakses fitur PENAWAR.\n");
                        }
                    }
                }
            }
        }
        else if (strcmp(input, "REGISTER") == 0) {
            int result = Register(&users, filename, &usernameSet);
            switch (result) {
                case 1: break;
                case 0: printf("Silahkan menggunakan username lain.\n"); break;
                case -1: break;
            }
        }
        else if (strcmp(input, "HELP") == 0) {
            tampilkan_help(user_login);
        }
        else if (strcmp(input, "LOGOUT") == 0) {
            printf("Logout gagal!\n");
            printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
        }
        else if (strcmp(input, "LUPA_PASSWORD") == 0) {
            lupa_password(&users, filename);
        }
        else if (strcmp(input, "LIHAT_DENAH") == 0) {
            printf("Silakan login terlebih dahulu untuk melihat denah.\n");
        }
        else if (strncmp(input, "LIHAT_RUANGAN ", 13) == 0) {
            printf("Silakan login terlebih dahulu untuk melihat detail ruangan.\n");
        }
        else if (strcmp(input, "EXIT") == 0) {
            Exit(&users, filename, &denah_rs,configname);
        }
        else if (strcmp(input, "SAVE") == 0) {
            SAVE(&users,&denah_rs);
        }
    }

    free_denah(&denah_rs);
    free_map_penyakit(&map_pengobatan);
    freeSet(&usernameSet);
    return 0;
}