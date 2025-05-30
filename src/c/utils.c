#include <ctype.h>
#include <string.h>
#include <sys/stat.h>
#include "header/user.h"
#include "header/utils.h"
#include "header/denah.h"

void trim(char *str) {
    char *start = str;
    while (*start == ' ') start++;
    char *end = start + strlen(start) - 1;
    while (end > start && (*end == ' ' || *end == '\n')) {
        *end = '\0';
        end--;
    }

    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

void to_lowercase(char *str) {
    while (*str) {
        *str = tolower(*str);
        str++;
    }
}

char *skip_leading_space(char *str) {
    while (*str == ' ') str++;
    return str;
}

void strip_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int binarySearch(UserList user, int low, int high, int x)
{
    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (user.data[mid].id == x)
            return mid;

        if (user.data[mid].id < x)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

void sort_by_id(User *arr, int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((ascending && arr[j].id > arr[j+1].id) || 
                (!ascending && arr[j].id < arr[j+1].id)) {
                User temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

void sort_by_name(User *arr, int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            char name1[64], name2[64];
            strcpy(name1, arr[i].username);
            strcpy(name2, arr[j].username);
            to_lowercase(name1);
            to_lowercase(name2);
            
            if ((ascending && strcmp(name1, name2) > 0) ||
                (!ascending && strcmp(name1, name2) < 0)) {
                User temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}


int find(UserList user, int n, int target){
    int Itarget;
    
    for (int i = 0;i < n;i++){
        if (user.data[i].id == target){
            Itarget = i;
            return Itarget;
        }
    }

    return -1;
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

Ruangan* cari_ruangan_dokter(Denah *denah, int id_dokter) {
    for (int i = 0; i < denah->baris; i++) {
        for (int j = 0; j < denah->kolom; j++) {
            if (denah->matrix[i][j].dokter.id == id_dokter) {
                return &denah->matrix[i][j];
            }
        }
    }
    return NULL;
}

int folderExists(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
void remove_nonprintable(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (isprint((unsigned char)*src)) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}
