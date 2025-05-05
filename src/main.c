#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "user.h"
#include "auth.h"

int main(){
    UserList users;
    CreateUserList(&users);
    const char *filename = "user.csv";
    load_users(&users, filename);
    
    char input[MAX_INPUT_LENGTH];

    while(1){
        printf("\n>>> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "LOGIN") == 0){
            login_ui(&users);
            while(1){
                printf("\n>>> ");
                if (!fgets(input, sizeof(input), stdin)) break;
                input[strcspn(input, "\n")] = '\0';

                if (strcmp(input, "LOGOUT") == 0){
                    printf("Sayonara!\n");
                    break;
                }
            }
        }
        else if (strcmp(input, "REGISTER") == 0){
            int result = Register(&users, filename);
            switch (result){
                case 1: break;
                case 0: printf("Silahkan menggunakan username lain.\n"); break;
                case -1: break;
            }
        }
        else if (strcmp(input, "LOGOUT") == 0){
            printf("Logout gagal!\n");
            printf("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
        }
        else if (strcmp(input, "LUPA_PASSWORD") == 0){
            lupa_password(&users, filename);
        }
    }

    return 0;
}