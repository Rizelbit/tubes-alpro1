#ifndef USER_H
#define USER_H

#define MAX_USERS 100
#define MAX_FIELD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define MAX_INPUT_LENGTH 50
#define MAX_OBAT_PER_PASIEN 10

/* ADT User */
typedef struct {
    int id;
    char username[MAX_FIELD_LENGTH];
    char password[MAX_FIELD_LENGTH];
    char role[MAX_FIELD_LENGTH];
    char riwayat_penyakit[MAX_FIELD_LENGTH];
    float suhu_tubuh;
    int tekanan_darah_sistolik;
    int tekanan_darah_diastolik;
    int detak_jantung;
    float saturasi_oksigen;
    int kadar_gula_darah;
    float berat_badan;
    int tinggi_badan;
    int kadar_kolesterol;
    int kadar_kolesterol_ldl;
    int trombosit;
    int aura;
} User;

/* ADT User List */
typedef struct{
    User data[MAX_USERS];
    int size;
} UserList;

// Fungsi inisialisasi  UserList
void CreateUserList(UserList *list);

// Fungsi untuk parsing CSV
void ParseLine(char *line, User *user);

// Fungsi untuk load data file CSV
void load_users(UserList *list, const char *filename);

// Fungsi untuk save data file CSV
void save_users(UserList *list, const char *filename);

User* get_user_by_id(UserList *list, int id);

#endif