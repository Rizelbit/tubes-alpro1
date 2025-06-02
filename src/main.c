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
#include "header/menu.h"

MapPenyakit map_pengobatan;
PasienPengobatan pasien_aktif;

int main(int argc, char *argv[]) {
    UserList users;
    CreateUserList(&users);
    char filename[256];
    char configname[256];
    Denah denah_rs;

    if (argc == 2) {
        char folderPath[256];
        sprintf(folderPath, "data/%s", argv[1]);
        if (!folderExists(folderPath)) {
            printf("\nFolder \"%s\" tidak ditemukan.\n", argv[1]);
            return 1;
        }
        sprintf(filename, "data/%s/user.csv", argv[1]);
        sprintf(configname, "data/%s/config.txt", argv[1]);
    } else if (argc == 1) {
        strcpy(filename, "file/user.csv");
        strcpy(configname, "file/config.txt");
    } else {
        printMerah("\n[!] Penggunaan salah!\nUsage: ./main [nama_folder]\n");
        return 1;
    }

    load_users(&users, filename);
    load_config(configname, &denah_rs, &users);

    Set usernameSet;
    CreateSet(&usernameSet);
    for (int i = 0; i < users.size; i++) {
        insertSet(&usernameSet, users.data[i].username);
    }

    DiagnosaList diagnosaList;
    CreateDiagnosaList(&diagnosaList);
    PenyakitList penyakitList;
    CreatePenyakitList(&penyakitList);
    if (!parsePenyakitCSV(&penyakitList, "file/penyakit.csv")) {
        printMerah("\n[!] Gagal memuat data penyakit!\n");
    }
    for (int i = 0; i < users.size; i++) {
        addDiagnosaPasien(&diagnosaList, users.data[i].id);
    }

    init_map_penyakit(&map_pengobatan);
    load_data_pengobatan("file/penyakit.csv", "file/obat.csv", "file/obat_penyakit.csv", &map_pengobatan);

    char input[MAX_INPUT_LENGTH];
    User *user_login = NULL;

    printLogo();
    // printMinion2();

    while (1) {
        printBold("\nPERINTAH YANG TERSEDIA:\n");
        printCyanBold("  #️⃣  LOGIN           "); printBold("→ Masuk ke akun Anda\n");
        printCyanBold("  #️⃣  REGISTER        "); printBold("→ Daftarkan akun baru\n");
        printCyanBold("  #️⃣  LUPA_PASSWORD   "); printBold("→ Reset kata sandi\n");
        printCyanBold("  #️⃣  HELP            "); printBold("→ Lihat command list\n");
        printCyanBold("  #️⃣  SAVE            "); printBold("→ Menyimpan progress\n");
        printCyanBold("  #️⃣  EXIT            "); printBold("→ Keluar dari aplikasi\n");

        printCyanBold("\n███▓▒░ ");
        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "LOGIN") == 0) {
            user_login = login_ui(&users);
            if (user_login) {
                if (strcmp(user_login->role, "Manager") == 0) {
                    menu_manager(user_login, &diagnosaList, &users, &denah_rs, &usernameSet, filename);
                } else if (strcmp(user_login->role, "Dokter") == 0) {
                    menu_dokter(user_login, &diagnosaList, &users, &denah_rs);
                } else if (strcmp(user_login->role, "Pasien") == 0) {
                    menu_pasien(user_login, &diagnosaList, &users, &denah_rs);
                }
                user_login = NULL;
            }
        } else if (strcmp(input, "REGISTER") == 0) {
            int result = Register(&users, filename, &usernameSet);
            if (result == 0) printMerah("\n[!] Silahkan menggunakan username lain.\n");
        } else if (strcmp(input, "HELP") == 0) {
            started_help();
        } else if (strcmp(input, "LUPA_PASSWORD") == 0) {
            lupa_password(&users, filename);
        } else if (strcmp(input, "EXIT") == 0) {
            Exit(&users, filename, &denah_rs, configname);
        } else if (strcmp(input, "SAVE") == 0) {
            SAVE(&users, &denah_rs);
        } else {
            printMerah("\n[!] Perintah tidak dikenali. Ketik ");
            printCyanBold("HELP"); printMerah(" untuk melihat command list!\n");
        }
    }

    free_denah(&denah_rs);
    free_map_penyakit(&map_pengobatan);
    freeSet(&usernameSet);
    return 0;
}