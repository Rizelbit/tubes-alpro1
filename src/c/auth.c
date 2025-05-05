#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "auth.h"
#include "user.h"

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