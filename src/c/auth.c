#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include "header/auth.h"
#include "header/user.h"
#include "header/utils.h"
#include "header/set.h"
#include "header/ui.h"

#define MAX_ATTEMPTS 5

User* login(UserList *list, const char *username, const char *password){
    for (int i = 0;i < list->size;i++){
        if (strcmp(list->data[i].username, username) == 0){
            if (strcmp(list->data[i].password, password) == 0){
                return &list->data[i];
            } else{
                printMerah("\n[!] Passowrd salah untuk pengguna yang bernama "); printKuningBold(username); printf("\n");
                return NULL;
            }
        }
    }
    printMerah("\n[!] Tidak ada Manager, Dokter, ataupun Pasien yang bernama "); printKuningBold(username); printMerah("!\n");
    return NULL;
}

User* login_ui(UserList *list){
    char username[MAX_FIELD_LENGTH];
    char password[MAX_FIELD_LENGTH];
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS){
        printf("\n");
        printKuningBold("█████████████████████████▓▒░\n");
        printKuningBold("LOGIN PAGE\n\n");

        printCyanBold("Username: ");
        if (!fgets(username, sizeof(username), stdin)) continue;
        username[strcspn(username, "\n")] = '\0';

        printCyanBold("Password: ");
        if (!fgets(password, sizeof(password), stdin)) continue;
        password[strcspn(password, "\n")] = '\0';

        User *user = login(list, username, password);
        if (user){
            return user;
        }

        attempts++;
        printMerah("[!] Percobaan ");
        printf("%d/%d", attempts, MAX_ATTEMPTS);
        printMerah(" Gagal.\n");
    }

    printMerah("\n[!] Akses ditolak setelah ");
    printf("%d", MAX_ATTEMPTS);
    printMerah(" percobaan.\n");
    return NULL;
}

int Register(UserList *list, const char *filename, Set *usernameSet){
    char username[MAX_FIELD_LENGTH];
    char password[MAX_FIELD_LENGTH];

    printf("\n");
    printKuningBold("█████████████████████████▓▒░\n");
    printKuningBold("REGISTER PAGE\n\n");

    printCyanBold("Username: ");
    if (!fgets(username, sizeof(username), stdin)) return -1;
    username[strcspn(username, "\n")] = '\0';

    if (!isValid_Usn(username)){
        printMerah("[!] Invalid Username!\n");
        printMerah("Error: Username hanya boleh berisi huruf!\n");
        return -1;
    }

    if (isInSet(usernameSet, username)) {
        printMerah("[!] Username already exist!\n");
        printMerah("Error: Username "); printKuningBold(username); printMerah(" sudah terdaftar\n");
        return 0;
    }

    printCyanBold("Password: ");
    if (!fgets(password, sizeof(password), stdin)) return -1;
    password[strcspn(password, "\n")] = '\0';

    insertSet(usernameSet, username);

    User new_user = {0};
    new_user.id = list->size + 1;
    strcpy(new_user.username, username);
    strcpy(new_user.password, password);
    strcpy(new_user.role, "Pasien");

    list->data[list->size++] = new_user;

    printBold("\n☑️  Pasien ");
    printKuningBold(username);
    printBold(" berhasil terdaftar!\n");
    return 1;
}

void lupa_password(UserList *list, const char *filename){
    char username[MAX_FIELD_LENGTH];
    char kodeunik_input[MAX_FIELD_LENGTH];
    char kodeunik_benar[MAX_FIELD_LENGTH];
    char password_baru[MAX_FIELD_LENGTH];

    printf("\n");
    printKuningBold("█████████████████████████▓▒░\n");
    printKuningBold("LUPA PASSWORD PAGE\n\n");

    printCyanBold("Username: ");
    if (!fgets(username, sizeof(username), stdin)) return;
    username[strcspn(username, "\n")] = '\0';

    User *user = NULL;
    for (int i = 0;i < list->size;i++){
        if (check_case(list->data[i].username, username)){
            user = &list->data[i];
            break;
        }
    }

    if (!user){
        printMerah("[!] Username tidak terdaftar\n");
        return;
    }

    rle(user->username, kodeunik_benar);

    printCyanBold("Kode Unik: ");
    if (!fgets(kodeunik_input, sizeof(kodeunik_input), stdin)) return;
    kodeunik_input[strcspn(kodeunik_input, "\n")] = '\0';

    if (strcmp(kodeunik_input, kodeunik_benar) != 0){
        printMerah("[!] Kode unik salah!\n");
        return;
    }

    if (strcmp(user->role, "Manager") == 0){
        printBold("Halo "); printKuningBold(" Manager "); printKuningBold(user->username); printBold(" , silakan daftar ulang password Anda!\n");
    }
    else if (strcmp(user->role, "Dokter") == 0){
        printBold("Halo "); printKuningBold(" Dokter "); printKuningBold(user->username); printBold(" , silakan daftar ulang password Anda!\n");
    }
    else if (strcmp(user->role, "Pasien") == 0){
        printBold("Halo "); printKuningBold(" Pasien "); printKuningBold(user->username); printBold(" , silakan daftar ulang password Anda!\n");
    }

    printBold("Password Baru: ");
    if (!fgets(password_baru, sizeof(password_baru), stdin)) return;
    password_baru[strcspn(password_baru, "\n")] = '\0';

    strcpy(user->password, password_baru);

    printBold("☑️  Password berhasil diperbarui!\n");
}

int tambah_dokter(UserList *list, const char *filename, Set *usernameSet){
    char username[MAX_FIELD_LENGTH];
    char password[MAX_FIELD_LENGTH];

    printCyanBold("Username: ");
    if (!fgets(username, sizeof(username), stdin)) return -1;
    username[strcspn(username, "\n")] = '\0';

    if (!isValid_Usn(username)){
        printMerah("[!] Invalid Username!\n");
        printMerah("Error: Username hanya boleh berisi huruf!\n");
        return -1;
    }

    if (isInSet(usernameSet, username)) {
        printBold("Sudah ada Dokter bernama "); printKuningBold(username); printKuningBold(" !\n");
        return 0;
    }

    printCyanBold("Password: ");
    if (!fgets(password, sizeof(password), stdin)) return -1;
    password[strcspn(password, "\n")] = '\0';

    insertSet(usernameSet, username);

    User new_user = {0};
    new_user.id = list->size + 1;
    strcpy(new_user.username, username);
    strcpy(new_user.password, password);
    strcpy(new_user.role, "Dokter");

    list->data[list->size++] = new_user;

    printKuningBold("\nDokter "); printKuningBold(username); printBold(" berhasil ditambahkan!\n");
    return 1;
}

void assign_dokter(UserList *user_list, Denah *denah){
    char username[MAX_FIELD_LENGTH];
    char ruangan_id[10];

    printCyanBold("Username: ");
    if (!fgets(username, sizeof(username), stdin)) return;
    username[strcspn(username, "\n")] = '\0';
    trim(username);  // Hapus spasi depan belakang

    User *dokter = NULL;
    for (int i = 0;i < user_list->size;i++){
        if (strcmp(user_list->data[i].role, "Dokter") == 0 && (check_case(user_list->data[i].username, username))){
            dokter = &user_list->data[i];
            break;
        }
    }

    if (!dokter){
        printMerah("[!] Dokter dengan username "); printKuningBold(username); printMerah(" tidak ditemukan!\n");
        return;
    }

    printCyanBold("Ruangan: ");
    if (!fgets(ruangan_id, sizeof(ruangan_id), stdin)) return;
    ruangan_id[strcspn(ruangan_id, "\n")] = '\0';
    trim(ruangan_id);  // Hapus spasi depan belakang

    Ruangan *ruangan = NULL;
    Ruangan *current_ruangan_dokter = NULL;

    for (int i = 0;i < denah->baris;i++){
        for (int j = 0;j < denah->kolom;j++){
            Ruangan *r = &denah->matrix[i][j];

            if (strcasecmp(r->id, ruangan_id) == 0){
                ruangan = r;
            }

            if (r->dokter.id == dokter->id){
                current_ruangan_dokter = r;
            }
        }
    }

    if (!ruangan){
        printMerah("[!] Ruangan "); printKuningBold(ruangan_id); printMerah(" tidak ditemukan!\n");
        return;
    }

    if (current_ruangan_dokter){
        printMerah("[!] "); printKuningBold("Dokter "); printKuningBold(dokter->username); printMerah(" sudah assigned ke ruangan ");
        printKuningBold(current_ruangan_dokter->id); printMerah("!\n");
        return;
    }

    if (ruangan->dokter.id != 0){
        printMerah("[!] Ruangan "); printKuningBold(ruangan->id); printMerah(" sudah ditempati oleh ");
        printKuningBold("Dokter "); printKuningBold(ruangan->dokter.nama);
        return;
    }

    ruangan->dokter.id = dokter->id;
    snprintf(ruangan->dokter.nama, sizeof(ruangan->dokter.nama), "Dr. %.95s", dokter->username);
    ruangan->is_terisi = true;

    printKuningBold("\n☑️  Dokter "); printKuningBold(dokter->username); printBold(" berhasil assigned ke ruangan "); printKuningBold(ruangan->id); printBold(".\n");
}

void Exit(UserList *list, const char *filename, Denah *denah,const char *configname){
    char ans;
    while(1)
    {
        printBold("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n) ");
        ans=fgetc(stdin);
        while ((getchar()) != '\n');
        ans = tolower(ans);
        if(ans == 'y')
        {
            save_users(list, filename);
            save_config(configname, denah);
            printBold("☑️  Data berhasil disimpan. Keluar program.\n");
            exit(0);
        }
        else if(ans == 'n')
        {
            printBold("☑️  Keluar program tanpa menyimpan data.\n");
            exit(0);
        }
        else
        {
            printMerah("[!] Input tidak valid. Silakan masukkan "); printCyanBold("y"); printMerah(" atau "); printCyanBold("n"); printMerah(".\n");
        }
    }
}

void started_help() {
    printBold("\n📘 GUIDE BOOK\n");
    printBold("\nSelamat datang di Sistem Manajemen Rumah Sakit, HEALTCORE-N!\n");
    printBold("Berikut ini adalah perintah-perintah yang dapat Anda gunakan:\n\n");

    printCyanBold("  #️⃣  LOGIN\n");
    printBold("       → Gunakan perintah ini untuk masuk ke akun Anda.\n");
    printBold("         Anda harus memasukkan username dan password yang valid.\n");
    printBold("         Setelah login, Anda akan diarahkan ke fitur sesuai peran Anda (Manager, Dokter, atau Pasien).\n\n");

    printCyanBold("  #️⃣  REGISTER\n");
    printBold("       → Digunakan untuk mendaftarkan akun baru sebagai pasien.\n");
    printBold("         Anda akan diminta mengisi username dan password.\n");
    printBold("         Pastikan username hanya terdiri dari huruf dan belum digunakan oleh pengguna lain.\n\n");

    printCyanBold("  #️⃣  LUPA_PASSWORD\n");
    printBold("       → Jika Anda lupa password, gunakan perintah ini untuk melakukan reset.\n");
    printBold("         Sistem akan meminta verifikasi data agar dapat mengganti password Anda.\n\n");

    printCyanBold("  #️⃣  HELP\n");
    printBold("       → Menampilkan daftar perintah dan penjelasan penggunaannya.\n");
    printBold("         Jika Anda merasa bingung, ketik HELP kapan saja untuk mendapatkan panduan.\n\n");

    printCyanBold("  #️⃣  SAVE\n");
    printBold("       → Menyimpan seluruh progress dan perubahan data selama penggunaan aplikasi.\n");
    printBold("         Sangat disarankan untuk melakukan SAVE secara berkala agar data tidak hilang.\n\n");

    printCyanBold("  #️⃣  EXIT\n");
    printBold("       → Keluar dari aplikasi dengan aman.\n");
    printBold("         Pastikan Anda telah menyimpan (SAVE) sebelum keluar agar data tidak hilang.\n\n");

    printBold("📌 Tips tambahan:\n");
    printBold(" - Gunakan huruf kapital untuk nama perintah, misalnya: LOGIN, REGISTER\n");
    printBold(" - Ketik perintah dengan tepat agar tidak terjadi kesalahan\n");
    printBold(" - Setelah login, perintah yang tersedia akan menyesuaikan dengan role Anda\n");

    printBold("\nSelamat menggunakan sistem rumah sakit kami 😉\n");
}