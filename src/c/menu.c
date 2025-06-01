#include "header/menu.h"

void menu_manager(User *user_login, DiagnosaList *diagnosaList, UserList *users, Denah *denah_rs, Set *usernameSet, const char *filename) {
    char input[MAX_INPUT_LENGTH];

    printKuningBold("\n█████████████████████████▓▒░\n");
    printKuningBold("PORTAL MANAJEMEN HEALTHCORE-N\n\n");
    printBold("Halo Manager "); printKuningBold(user_login->username); printBold(", Anda berhasil login.\n");
    printBold("Ketik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

    while (1) {
        printCyanBold("\n███▓▒░ ");
        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "LOGOUT") == 0) {
            printBold("\nAnda telah logout. Sampai jumpa kembali!\n");
            break;

        } else if (strcmp(input, "HELP") == 0) {
            printBold("\nMANAGER's COMMAND LIST:\n");
            printCyanBold("  #️⃣  LIHAT_DENAH       "); printBold("→ Menampilkan denah rumah sakit\n");
            printCyanBold("  #️⃣  LIHAT_RUANGAN <id>"); printBold("→ Detail isi ruangan\n");
            printCyanBold("  #️⃣  LIHAT_USER        "); printBold("→ Menampilkan seluruh user\n");
            printCyanBold("  #️⃣  LIHAT_DOKTER      "); printBold("→ Menampilkan daftar dokter\n");
            printCyanBold("  #️⃣  LIHAT_PASIEN      "); printBold("→ Menampilkan daftar pasien\n");
            printCyanBold("  #️⃣  CARI_USER         "); printBold("→ Mencari user berdasarkan username\n");
            printCyanBold("  #️⃣  CARI_DOKTER       "); printBold("→ Mencari dokter berdasarkan username\n");
            printCyanBold("  #️⃣  CARI_PASIEN       "); printBold("→ Mencari pasien berdasarkan username\n");
            printCyanBold("  #️⃣  LIHAT_ANTRIAN     "); printBold("→ Menampilkan antrian di seluruh ruangan\n");
            printCyanBold("  #️⃣  TAMBAH_DOKTER     "); printBold("→ Menambahkan dokter baru\n");
            printCyanBold("  #️⃣  ASSIGN_DOKTER     "); printBold("→ Menugaskan dokter ke ruangan\n");
            printCyanBold("  #️⃣  PINDAH_DOKTER     "); printBold("→ Memindahkan dokter antar ruangan\n");
            printCyanBold("  #️⃣  UBAH_DENAH        "); printBold("→ Mengubah ukuran denah (baris x kolom)\n");
            printCyanBold("  #️⃣  LOGOUT            "); printBold("→ Keluar dari akun manager\n");

        } else if (strcmp(input, "LIHAT_DENAH") == 0) {
            tampilkan_denah(denah_rs);

        } else if (strncmp(input, "LIHAT_RUANGAN ", 14) == 0) {
            char *id = input + 14;
            trim(id);
            tampilkan_detail_ruangan(denah_rs, id);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "LIHAT_USER") == 0) {
            lihat_user(users, "ALL");
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "LIHAT_DOKTER") == 0) {
            lihat_user(users, "Dokter");
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "LIHAT_PASIEN") == 0) {
            lihat_user(users, "Pasien");
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "CARI_USER") == 0) {
            cariUser(users);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "CARI_DOKTER") == 0) {
            cariDokter(users);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "CARI_PASIEN") == 0) {
            cariPasien(users);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "LIHAT_ANTRIAN") == 0) {
            lihat_semua_antrian(denah_rs);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "TAMBAH_DOKTER") == 0) {
            tambah_dokter(users, filename, usernameSet);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "ASSIGN_DOKTER") == 0) {
            assign_dokter(users, denah_rs);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "PINDAH_DOKTER") == 0) {
            char rAsal[10], rTujuan[10];
            printCyanBold("Ruangan Asal: "); fgets(rAsal, sizeof(rAsal), stdin); trim(rAsal);
            printCyanBold("Ruangan Tujuan: "); fgets(rTujuan, sizeof(rTujuan), stdin); trim(rTujuan);
            pindah_dokter(denah_rs, users, rAsal, rTujuan);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

        } else if (strcmp(input, "UBAH_DENAH") == 0) {
            char temp[10];
            int baris, kolom;
            printCyanBold("Baris baru: "); fgets(temp, sizeof(temp), stdin); trim(temp); baris = atoi(temp);
            printCyanBold("Kolom baru: "); fgets(temp, sizeof(temp), stdin); trim(temp); kolom = atoi(temp);
            ubah_denah(denah_rs, users, baris, kolom);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }
        else if (strcmp(input, "EXIT") == 0){
            printMerah("\n[!] Command "); printCyanBold("EXIT"); printMerah(" hanya dapat dilakukan jika sudah logout!\n");
            printMerah("    Silakan "); printCyanBold("LOGOUT"); printMerah(" terlebih dahulu.\n");
        } else {
            printMerah("\n[!] Perintah tidak dikenali. Ketik ");
            printCyanBold("HELP"); printMerah(" untuk melihat command list!\n");
        }
    }
}

void menu_dokter(User *user_login, DiagnosaList *diagnosaList, UserList *users, Denah *denah_rs) {
    printKuningBold("\n█████████████████████████▓▒░\n");
    printBold("\nSelamat datang, Dokter "); printKuningBold(user_login->username); printBold("!\n");
    printBold("Ketik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

    char input[MAX_INPUT_LENGTH];

    while (1) {
        printCyanBold("\n███▓▒░ ");
        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "HELP") == 0) {
            printBold("\nDOKTER's COMMAND LIST:\n");
            printCyanBold("  #️⃣  DIAGNOSIS           "); printBold("→ Mendiagnosis pasien di ruangan\n");
            printCyanBold("  #️⃣  NGOBATIN            "); printBold("→ Memberi resep ke pasien\n");
            printCyanBold("  #️⃣  LIHAT_DENAH         "); printBold("→ Melihat seluruh denah rumah sakit\n");
            printCyanBold("  #️⃣  LIHAT_RUANGAN <ID>  "); printBold("→ Melihat info detail ruangan\n");
            printCyanBold("  #️⃣  LOGOUT              "); printBold("→ Keluar dari sesi login\n");
        }

        else if (strcmp(input, "LIHAT_DENAH") == 0) {
            tampilkan_denah(denah_rs);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strncmp(input, "LIHAT_RUANGAN ", 14) == 0) {
            char *id_ruangan = input + 14;
            trim(id_ruangan);
            tampilkan_detail_ruangan(denah_rs, id_ruangan);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "DIAGNOSIS") == 0) {
            fitur_diagnosis(user_login, denah_rs, users, diagnosaList, NULL);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "NGOBATIN") == 0) {
            fitur_ngobatin_dokter(user_login, denah_rs, users, diagnosaList, &map_pengobatan);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "LOGOUT") == 0) {
            printBold("\nSampai jumpa, Dokter!\n");
            break;
        }
        else if (strcmp(input, "EXIT") == 0){
            printMerah("\n[!] Command "); printCyanBold("EXIT"); printMerah(" hanya dapat dilakukan jika sudah logout!\n");
            printMerah("    Silakan "); printCyanBold("LOGOUT"); printMerah(" terlebih dahulu.\n");
        }
        else {
            printMerah("\n[!] Perintah tidak dikenali. Ketik ");
            printCyanBold("HELP"); printMerah(" untuk melihat command list!\n");
        }
    }
}

void menu_pasien(User *user_login, DiagnosaList *diagnosaList, UserList *users, Denah *denah_rs) {
    printKuningBold("\n█████████████████████████▓▒░\n");
    printBold("\nSelamat datang, Pasien "); printKuningBold(user_login->username); printBold("!\n");
    printBold("Ketik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");

    char input[MAX_INPUT_LENGTH];

    while (1) {
        printCyanBold("\n███▓▒░ ");
        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "HELP") == 0) {
            printBold("\nPASIEN's COMMAND LIST:\n");
            printCyanBold("  #️⃣  DAFTAR_CHECKUP      "); printBold("→ Daftar antrian ke ruangan dokter\n");
            printCyanBold("  #️⃣  ANTRIAN             "); printBold("→ Lihat antrian pada ruangan check-up\n");
            printCyanBold("  #️⃣  MINUM_OBAT          "); printBold("→ Konsumsi obat dari resep dokter\n");
            printCyanBold("  #️⃣  PENAWAR             "); printBold("→ Minum penawar jika salah minum\n");
            printCyanBold("  #️⃣  PULANGDOK           "); printBold("→ Pulang dari ruangan setelah check-up\n");
            printCyanBold("  #️⃣  LIHAT_DENAH         "); printBold("→ Lihat denah rumah sakit\n");
            printCyanBold("  #️⃣  LIHAT_RUANGAN <ID>  "); printBold("→ Info detail ruangan\n");
            printCyanBold("  #️⃣  LOGOUT              "); printBold("→ Keluar dari sesi login\n");
        }

        else if (strcmp(input, "DAFTAR_CHECKUP") == 0) {
            daftar_checkup(user_login, denah_rs, users); 
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "ANTRIAN") == 0) {
            lihat_antrian_pasien(users, denah_rs, user_login->id);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "DIAGNOSIS") == 0) {
            for (int i = 0; i < users->size; i++) {
                if (users->data[i].id == user_login->id) {
                    DiagnosaPasien *d = findDiagnosaByUserId(diagnosaList, user_login->id);
                    if (d && d->penyakit_terdiagnosis[0] == '\0') {
                        diagnosis_pasien(&users->data[i], d, NULL);
                        if (d->penyakit_terdiagnosis[0] == '\0') {
                            printKuningBold(users->data[i].username); printBold(" tidak terdiagnosis penyakit apapun!\n");
                        } else {
                            printKuningBold(users->data[i].username); printBold(" terdiagnosa penyakit "); printKuningBold(d->penyakit_terdiagnosis);
                            if (strcmp(users->data[i].username, pasien_aktif.nama) == 0) {
                                strcpy(pasien_aktif.penyakit, d->penyakit_terdiagnosis);
                                pasien_aktif.sudah_diagnosis = 1;
                                pasien_aktif.sudah_minum_semua_obat = 0;
                                pasien_aktif.jumlah_obat_diminum = 0;
                                pasien_aktif.resep_obat = NULL;
                            }
                        }
                    } else {
                        printBold("Kamu sudah didiagnosis sebelumnya.\n");
                    }
                    break;
                }
            }
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "MINUM_OBAT") == 0) {
            fitur_minum_obat(user_login, diagnosaList, &map_pengobatan);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "PENAWAR") == 0) {
            fitur_minum_penawar(user_login, diagnosaList);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "PULANGDOK") == 0) {
            fitur_pulangdok(user_login, diagnosaList, users, denah_rs);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "LIHAT_DENAH") == 0) {
            tampilkan_denah(denah_rs);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strncmp(input, "LIHAT_RUANGAN ", 14) == 0) {
            char *id_ruangan = input + 14;
            trim(id_ruangan);
            tampilkan_detail_ruangan(denah_rs, id_ruangan);
            printBold("\nKetik "); printCyanBold("HELP"); printBold(" untuk melihat command list.\n");
        }

        else if (strcmp(input, "LOGOUT") == 0) {
            printBold("\nSemoga lekas sembuh! Anda telah logout.\n");
            break;
        }

        else if (strcmp(input, "EXIT") == 0) {
            printMerah("\n[!] Command "); printCyanBold("EXIT"); printMerah(" hanya dapat dilakukan jika sudah logout!\n");
            printMerah("    Silakan "); printCyanBold("LOGOUT"); printMerah(" terlebih dahulu.\n");
        }

        else {
            printMerah("\n[!] Perintah tidak dikenali. Ketik ");
            printCyanBold("HELP"); printMerah(" untuk melihat command list!\n");
        }
    }
}