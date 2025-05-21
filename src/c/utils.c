#include <ctype.h>
#include <string.h>
#include "../header/utils.h"
#include "../header/user.h"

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

void sort(UserList user, int n){
    int pass, tukar, temp;
    
    pass = 1;
    tukar = 1;
    
    while (pass < n && tukar == 1){
        tukar = 0;
        for(int i = n-1;i >= pass;i--){
            if (user.data[i].id < user.data[i-1].id){
                temp = user.data[i].id;
                user.data[i].id = user.data[i-1].id;
                user.data[i-1].id = temp;
                tukar = 1;
            }
        }
        pass++;
    }
}

void sort_by_name(User *arr, int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((ascending && strcmp(arr[i].username, arr[j].username) > 0) ||
                (!ascending && strcmp(arr[i].username, arr[j].username) < 0)) {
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