#include <stdio.h>
#include <string.h>
#include "../header/menu_user.h"
#include "../header/denah.h"
#include "../header/user.h"
#include "../header/antrian_saya.h"

void lihat_antrian_pasien(UserList *user_list, Denah *denah, int pasien_id) {
    // Cari pasien dalam antrian di semua ruangan
    int found = 0;
    
    for (int i = 0; i < denah->baris && !found; i++) {
        for (int j = 0; j < denah->kolom && !found; j++) {
            Ruangan *r = &denah->matrix[i][j];
            
            // Cek pasien dalam ruangan
            for (int k = 0; k < r->jumlah_pasien; k++) {
                if (r->pasien[k].id == pasien_id) {
                    printf("\nStatus antrian Anda:\n");
                    printf("Dokter: %s\n", r->dokter.nama);
                    printf("Ruangan: %s\n", r->id);
                    printf("Posisi antrian: Sedang dalam pemeriksaan\n");
                    found = 1;
                    return;
                }
            }
            
            // Cek pasien dalam antrian
            if (!isEmptyQueue(r->antrian)) {
                Queue temp = r->antrian;
                int posisi = 1;
                
                while (!isEmptyQueue(temp)) {
                    Pasien p;
                    dequeue(&temp, &p);
                    
                    if (p.id == pasien_id) {
                        printf("\nStatus antrian Anda:\n");
                        printf("Dokter: %s\n", r->dokter.nama);
                        printf("Ruangan: %s\n", r->id);
                        printf("Posisi antrian: %d\n", posisi);
                        found = 1;
                        return;
                    }
                    
                    posisi++;
                }
            }
        }
    }
    
    if (!found) {
        printf("\nAnda belum terdaftar dalam antrian check-up!\n");
        printf("Silakan daftar terlebih dahulu dengan command DAFTAR_CHECKUP.\n");
    }
}