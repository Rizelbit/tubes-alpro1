#ifndef UI_H
#define UI_H

#define BIRU "\x1b[94m"    
#define KUNING "\x1b[93m"
#define MERAH   "\x1b[31m"
#define HIJAU   "\x1b[32m"
#define RESET   "\x1b[0m"
#define BIRU_TERANG   "\x1b[94m"
#define KUNING_TERANG "\x1b[93m"
#define BIRU_BOLD "\x1b[1m\x1b[38;2;0;102;204m"
#define CYAN_BOLD "\x1b[1m\x1b[36m"
#define RESET    "\x1b[0m"

#define BOLD    "\x1b[1m"

// warna biasa ajah
void printBiru(const char *str);
void printMerah(const char *str);
void printHijau(const char *str);
void printKuning(const char *str);

// terang
void printBiruTerang(const char *str);
void printKuningTerang(const char *str);

// bold + warna
void printBiruBold(const char *str);
void printKuningBold(const char *str);
void printCyanBold(const char *str);

// bold doang
void printBold(const char *str);

// banner
void printLogo();
void printMinion();
void printMinion2();

// others shi

#endif