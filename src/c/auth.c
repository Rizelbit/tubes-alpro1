#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "../header/auth.h"
#include "../header/user.h"

#define MAX_ATTEMPTS 5

User* login(UserList *list, const char *username, const char *password){
    for (int i = 0;i < list->size;i++){
        if (strcmp(list->data[i].username, username) == 0){
            if (strcmp(list->data[i].password, password) == 0){
                return &list->data[i];
            } else{
                printf("Password salah untuk pengguna yang bernama %s!\n", username);
                return NULL;
            }
        }
    }
    printf("Tidak ada Manager, Dokter, ataupun Pasien yang bernama %s!\n", username);
    return NULL;
}

User* login_ui(UserList *list){
    char username[MAX_FIELD_LENGTH];
    char password[MAX_FIELD_LENGTH];
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS){
        printf("\n=== LOGIN ===\n");

        printf("Username: ");
        if (!fgets(username, sizeof(username), stdin)) continue;
        username[strcspn(username, "\n")] = '\0';

        printf("Password: ");
        if (!fgets(password, sizeof(password), stdin)) continue;
        password[strcspn(password, "\n")] = '\0';

        User *user = login(list, username, password);
        if (user){
            if (strcmp(user->role, "Manager") == 0){
                printf("\nSelamat pagi Manager %s!\n", user->username);
            } else if (strcmp(user->role, "Dokter") == 0){
                printf("\nSelamat pagi Dokter %s!\n", user->username);
            } else{
                printf("\nSelamat pagi %s! Ada keluhan apa?\n", user->username);
            }
            return user;
        }

        attempts++;
        printf("Percobaan %d/%d gagal.\n", attempts, MAX_ATTEMPTS);
    }

    printf("\nAkses ditolak setelah %d percobaan.\n", MAX_ATTEMPTS);
    return NULL;
}

int check_case(const char *a, const char *b){
    while (*a && *b){
        char char_a = *a;
        char char_b = *b;

        if (char_a >= 'A' && char_a <= 'Z') char_a += 32;
        if (char_b >= 'A' && char_b <= 'Z') char_b += 32;

        if (char_a != char_b) return 0;
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

int isValid_Usn(const char *username){
    for (int i = 0;username[i];i++){
        if (!((username[i] >= 'A' && username[i] <= 'Z') || (username[i] >= 'a' && username[i] <= 'z'))){
            return 0;
        }
    }
    return 1;
}

int Register(UserList *list, const char *filename){
    char username[MAX_FIELD_LENGTH];
    char password[MAX_FIELD_LENGTH];

    printf("\n=== REGISTER PASIEN ===\n");

    printf("Username: ");
    if (!fgets(username, sizeof(username), stdin)) return -1;
    username[strcspn(username, "\n")] = '\0';

    if (!isValid_Usn(username)){
        printf("Invalid Username!\n");
        printf("Error: Username hanya boleh berisi huruf!\n");
        return -1;
    }

    for (int i = 0;i < list->size;i++){
        if (check_case(list->data[i].username, username)){
            printf("Username already exist!\n");
            printf("Error: Username %s sudah terdaftar\n", username);
            return 0;
        }
    }

    printf("Password: ");
    if (!fgets(password, sizeof(password), stdin)) return -1;
    password[strcspn(password, "\n")] = '\0';

    User new_user = {0};
    new_user.id = list->size + 1;
    strcpy(new_user.username, username);
    strcpy(new_user.password, password);
    strcpy(new_user.role, "Pasien");

    list->data[list->size++] = new_user;

    save_users(list, filename);

    printf("\nPasien %s berhasil terdaftar!\n", username);
    return 1;
}

void rle(const char *username, char *kodeunik){
    int count = 1;
    int j = 0;
    for (int i = 0; username[i] != '\0'; i++)
    {
        if (username[i] == username[i + 1])
        {
            count++;
        }
        else
        {
            if (count > 1)
            {
                kodeunik[j] = '0' + count;
                j++;
            }
            kodeunik[j] = username[i];
            j++;
            count = 1;
        }
    }
    kodeunik[j] = '\0';
}

void lupa_password(UserList *list, const char *filename){
    char username[MAX_FIELD_LENGTH];
    char kodeunik_input[MAX_FIELD_LENGTH];
    char kodeunik_benar[MAX_FIELD_LENGTH];
    char password_baru[MAX_FIELD_LENGTH];

    printf("\n=== LUPA PASSWORD ===\n");

    printf("Username: ");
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
        printf("Username tidak terdaftar\n");
        return;
    }

    rle(user->username, kodeunik_benar);

    printf("Kode Unik: ");
    if (!fgets(kodeunik_input, sizeof(kodeunik_input), stdin)) return;
    kodeunik_input[strcspn(kodeunik_input, "\n")] = '\0';

    if (strcmp(kodeunik_input, kodeunik_benar) != 0){
        printf("Kode unik salah!\n");
        return;
    }

    if (strcmp(user->role, "Manager") == 0){
        printf("Halo Manager %s, silakan daftar ulang password anda!\n", user->username);
    }
    else if (strcmp(user->role, "Dokter") == 0){
        printf("Halo Dokter %s, silakan daftar ulang password anda!\n", user->username);
    }
    else if (strcmp(user->role, "Pasien") == 0){
        printf("Halo %s, silakan daftar ulang password anda!\n", user->username);
    }

    printf("Password Baru: ");
    if (!fgets(password_baru, sizeof(password_baru), stdin)) return;
    password_baru[strcspn(password_baru, "\n")] = '\0';

    strcpy(user->password, password_baru);
    save_users(list, filename);

    printf("Password berhasil diperbarui!\n");
}

int tambah_dokter(UserList *list, const char *filename){
    char username[MAX_FIELD_LENGTH];
    char password[MAX_FIELD_LENGTH];
    
    printf("\n=== TAMBAH DOKTER BARU ===\n");

    printf("Username: ");
    if (!fgets(username, sizeof(username), stdin)) return -1;
    username[strcspn(username, "\n")] = '\0';

    if (!isValid_Usn(username)){
        printf("Invalid Username!\n");
        printf("Error: Username hanya boleh berisi huruf!\n");
        return -1;
    }

    for (int i = 0;i < list->size;i++){
        if (check_case(list->data[i].username, username)){
            printf("Sudah ada Dokter bernama %s!\n", username);
            return 0;
        }
    }

    printf("Password: ");
    if (!fgets(password, sizeof(password), stdin)) return -1;
    password[strcspn(password, "\n")] = '\0';

    User new_user = {0};
    new_user.id = list->size + 1;
    strcpy(new_user.username, username);
    strcpy(new_user.password, password);
    strcpy(new_user.role, "Dokter");

    list->data[list->size++] = new_user;
    save_users(list, filename);

    printf("\nDokter %s berhasil ditambahkan!\n", username);
    return 1;
}

void assign_dokter(UserList *user_list, Denah *denah){
    char username[MAX_FIELD_LENGTH];
    char ruangan_id[10];
    
    printf("\n=== ASSIGN DOKTER KE RUANGAN ===\n");

    printf("Username: ");
    if (!fgets(username, sizeof(username), stdin)) return;
    username[strcspn(username, "\n")] = '\0';

    User *dokter = NULL;
    for (int i = 0;i < user_list->size;i++){
        if (strcmp(user_list->data[i].role, "Dokter") == 0 && (check_case(user_list->data[i].username, username))){
            dokter = &user_list->data[i];
            break;
        }
    }

    if (!dokter){
        printf("Dokter dengan username %s tidak ditemukan!\n", username);
        return;
    }

    printf("Ruangan: ");
    if (!fgets(ruangan_id, sizeof(ruangan_id), stdin)) return;
    ruangan_id[strcspn(ruangan_id, "\n")] = '\0';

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
        printf("Ruangan %s tidak ditemukan!\n", ruangan_id);
        return;
    }

    if (current_ruangan_dokter){
        printf("Dokter %s sudah diassign ke ruangan %s!\n", dokter->username, current_ruangan_dokter->id);
        return;
    }

    if (ruangan->dokter.id != 0){
        printf("Ruangan %s sudah ditempati oleh Dokter %s!\n", ruangan->id, ruangan->dokter.nama);
        return;
    }

    ruangan->dokter.id = dokter->id;
    snprintf(ruangan->dokter.nama, sizeof(ruangan->dokter.nama), "Dr. %s", dokter->username);
    ruangan->is_terisi = true;

    printf("\nDokter %s berhasil diassign ke ruangan %s!\n", dokter->username, ruangan->id);
}

void tampilkan_help(User *user_login) {
    printf("\n=========== HELP ===========\n\n");

    if (user_login == NULL) {
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
        printf("LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("REGISTER: Membuat akun baru\n");
    } else if (strcmp(user_login->role, "Manager") == 0) {
        printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", user_login->username);
        printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
        printf("TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
        printf("ASSIGN_DOKTER: Menempatkan dokter ke dalam ruangan\n");
        printf("LIHAT_ANTRIAN: Melihat seluruh antrian pasien di semua ruangan\n");
        printf("LIHAT_DENAH: Menampilkan denah rumah sakit\n");
        printf("LIHAT_RUANGAN <ID>: Menampilkan detail ruangan tertentu\n");
    } else if (strcmp(user_login->role, "Dokter") == 0) {
        printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", user_login->username);
        printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
        printf("DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
        printf("LIHAT_DENAH: Menampilkan denah rumah sakit\n");
        printf("LIHAT_RUANGAN <ID>: Menampilkan detail ruangan tempat kamu bertugas\n");
    } else if (strcmp(user_login->role, "Pasien") == 0) {
        printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", user_login->username);
        printf("LOGOUT: Keluar dari akun yang sedang digunakan\n");
        printf("DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n");
        printf("LIHAT_DENAH: Menampilkan denah rumah sakit\n");
        printf("LIHAT_RUANGAN <ID>: Melihat ruangan tempat kamu terdaftar\n");
    }

    printf("\nFootnote:\n");
    printf("Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("Jangan lupa untuk memasukkan input yang valid\n");
}

void Exit(){
    char ans;
    while(1)
    {
        printf("Apakah Anda mau melakukan penyimpanan file yang sudah diubah? (y/n)");
        ans=fgetc(stdin);
        while ((getchar()) != '\n');
        if(ans=='y')
        {
            //savefile
            break;
        }
        else if(ans=='n')
        {
            //no savefile
            break;
        }
    }
}