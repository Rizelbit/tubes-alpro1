#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header/save.h"
#include "header/user.h"
#include "header/denah.h"
#include "header/utils.h"  // misal butuh folderExists()
#include "header/ui.h"

void saveAllData(char *folderName, UserList *list,Denah *denah) {
    char path[256];

    // Save user.csv
    sprintf(path, "data/%s/user.csv", folderName);
    save_users(list, path);

    // Save config.txt
    sprintf(path, "data/%s/config.txt", folderName);
    save_config(path, denah);

    // Tambahin save file lain kalau ada (obat.csv, penyakit.csv, dll)
}

void SAVE(UserList *list,Denah *denah) {

    
    char folderName[100];
    printCyanBold("Masukkan nama folder: ");
    fgets(folderName, sizeof(folderName), stdin);
    folderName[strcspn(folderName, "\n")] = '\0';

    char dataFolder[] = "data";
    char fullPath[150];
    sprintf(fullPath, "data/%s", folderName);
    printBold("Saving...\n");

    int result1 = folderExists(dataFolder);

    if (result1 == 0) {
        char cmd[200];
        sprintf(cmd, "mkdir -p %s", dataFolder);
        system(cmd);
        printf("Membuat folder %s...\n", dataFolder);
    }

    int result2 = folderExists(fullPath);
    if (result2 == 0) {
        char cmd[200];
        sprintf(cmd, "mkdir -p %s", fullPath);
        system(cmd);
        printf("Membuat folder %s...\n", fullPath);
    }

    saveAllData(folderName, list, denah);
    printf("Berhasil menyimpan data di folder %s!\n", fullPath);

}