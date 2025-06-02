#include <stdio.h>
#include "header/ui.h"

void printBiru(const char *str) {
    printf(BIRU "%s" RESET, str);
}

void printMerah(const char *str) {
    printf(MERAH "%s" RESET, str);
}

void printHijau(const char *str) {
    printf(HIJAU "%s" RESET, str);
}

void printKuning(const char *str) {
    printf(KUNING "%s" RESET, str);
}

void printBold(const char *str) {
    printf(BOLD "%s" RESET, str);
}

void printBiruTerang(const char *str) {
    printf(BIRU_TERANG "%s" RESET, str);
}

void printKuningTerang(const char *str) {
    printf(KUNING_TERANG "%s" RESET, str);
}

void printBiruBold(const char *str) {
    printf("\x1b[1m\x1b[38;2;0;102;204m%s\x1b[0m", str);
}

void printKuningBold(const char *str) {
    printf("\x1b[1m\x1b[93m%s\x1b[0m", str);
}

void printCyanBold(const char *str) {
    printf(CYAN_BOLD "%s" RESET, str);
}

void printLogo() {
    printKuning("                                           █████████████                                            \n");
    printKuning("                                         ████████████████                                           \n");
    printKuning("                                      ████████████████████                                          \n");
    printKuning("                                      ██████████████████████                                        \n");
    printKuning("                                     ███████████████████████                                        \n");
    printKuning("                                     ███████████████████████                                        \n");
    printKuning("                                      ████████████████████████                                      \n");
    printKuning("                                     █████████████████████████                                      \n");
    printKuning("                                     █████████████████████████                                      \n");
    printKuning("                                     ███████████████████████                                        \n");
    printKuning("                                     ████████████████████████                                       \n");
    printKuning("                                     ███████████████████████                                        \n");
    printKuning("                    ███████████████████████████████████ ██████████████████████                      \n");
    printKuning("                  █████████████████████        ███ ██    ██ ████████████████████                    \n");
    printKuning("                 ████████████████████          █ █           ████████████████████                   \n");
    printKuning("                ████████████████████                        █████████████████████                   \n");
    printKuning("                ████████████████████                           ███████████████████                  \n");
    printKuning("               ████████████████████                           ████████████████████                  \n");
    printKuning("              ██████████████████████                          █████████████████████                 \n");
    printKuning("                █████████████████████                        ██████████████████████                 \n");
    printKuning("                ██████████████████████                       ████████████████████                   \n");
    printKuning("                █████████████████████████                ████████████████████████                   \n");
    printKuning("                 ██████████████████████████            ██ ██████████████████████                    \n");
    printKuning("                  ███████████████████████████         █████████████████████████                     \n");
    printKuning("                     ████ ███████ █  ██████████ █    ███     █████████████ ██                       \n");
    printKuning("                                    ██████████████ ██                                               \n");
    printKuning("                                      ██████████████████                                            \n");
    printKuning("                                     █████████████████████                                          \n");
    printKuning("                                     █████████████████████                                          \n");
    printKuning("                                     ███████████████████████                                        \n");
    printKuning("                                     ████████████████████████                                       \n");
    printKuning("                                     ████████████████████████                                       \n");
    printKuning("                                     ███████████████████████                                        \n");
    printKuning("                                       █████████████████████                                        \n");
    printKuning("                                      ███████████████████                                           \n");
    printKuning("                                       █████████████████                                            \n");
    printKuning("                                          ████████  ███                                              \n");
    printf("\n");
    printf("\n");
    printBold("                                            Welcome to\n");
    printKuningBold("                          HEALTHCORE-N: Healthcare Core System by Nimons\n");
}

void printMinion() {
    printKuning("                                                    ██                                                     \n");
    printKuning("                                             █████████████████                                             \n");
    printKuning("                                         ██████            ██████                                           \n");
    printKuning("                                       █████                   ████                                         \n");
    printKuning("                                      ███                        ████                                       \n");
    printKuning("                                     ███        ██████████         ███                                      \n");
    printKuning("                                    ███       ██████  ███████       ███                                     \n");
    printKuning("                                   ███      ████           ████      ███                                    \n");
    printKuning("                                  ████████████              █████████████                                   \n");
    printKuning("                                 █████████████     █████     █████████████                                  \n");
    printKuning("                                 ████████████     ███████    █████████████                                  \n");
    printKuning("                                 ████████████     ███████    █████████████                                  \n");
    printKuning("                                  ████████████     █████     ████████████                                   \n");
    printKuning("                                  ██       ████             ███       ███                                   \n");
    printKuning("                                  ███       █████         ████        ███                                   \n");
    printKuning("                                  ██          ███████████████         ███████████ █████████                 \n");
    printKuning("                                  ██             ████████             █████    █████     ████               \n");
    printKuning("                    █████████████████                                 ███       ███       ███               \n");
    printKuning("                 █████                        ███         ███         ███                 ███               \n");
    printKuning("                ███                            █████████████          ███                 ███               \n");
    printKuning("               ███                                ███████              ███               ███                \n");
    printKuning("              ███                                                       ████           ████                 \n");
    printKuning("             ███                                                          ████       ██████                 \n");
    printKuning("             ███                                 █████████                  ████   █████ ██                 \n");
    printKuning("             ███                                 █████████                    ████████   ██                 \n");
    printKuning("              ██                                 ████████                       ████    ███                 \n");
    printKuning("              ███                          █████████████████████                        ███                 \n");
    printKuning("               ███                         █████████████████████                       ███                  \n");
    printKuning("                 ████                      █████████████████████                    ████                    \n");
    printKuning("                   ████████████████        █████████████████████        ██████████████                      \n");
    printKuning("                       █████████████       █████████████████████       ███████████                          \n");
    printKuning("                                 ███             ████████              ███                                  \n");
    printKuning("                                 ███             █ ███████             ███                                  \n");
    printKuning("                                 ███             █████████             ███                                  \n");
    printKuning("                                 ██                                     ██                                   \n");
    printKuning("                                ███                                     ███                                 \n");
    printKuning("                                ███                                     ███                                 \n");
    printKuning("                                ███                                     ███                                 \n");
    printKuning("                                ██                ███████                ██                                  \n");
    printKuning("                                ██               ███   ██                ██                                  \n");
    printKuning("                               ███               ███   ███               ███                                 \n");
    printKuning("                             ████               ███    ███                ████                               \n");
    printKuning("                            ███                 ███     ███                 ███                              \n");
    printKuning("                            ███               ████       ████               ███                              \n");
    printKuning("                             ███████████████████           ███████████████████                               \n");
    printf("\n");
    printf("\n");
    printKuningBold("                                                   Welcome to");
    printKuningBold("                                 HEALTHCORE-N: Healthcare Core System by Nimons\n");
}

void printMinion2() {
    printKuning("                                            ██                                            \n");
    printKuning("                                     ████████████████                                     \n");
    printKuning("                                  ████             ████                                   \n");
    printKuning("                                ████                  ███                                  \n");
    printKuning("                               ███       ███████        ██                                 \n");
    printKuning("                              ███     █████████████      ██                                \n");
    printKuning("                             ███     ███          ███     ██                               \n");
    printKuning("                            ███████████            ███████████                             \n");
    printKuning("                            ██████████    ██████    ██████████                             \n");
    printKuning("                            ██████████    ██████    ██████████                             \n");
    printKuning("                            ██████████     ████    ███████████                             \n");
    printKuning("                            ███     ███           ███      ██                              \n");
    printKuning("                            ███       ███       ████       ██  ███     ███                 \n");
    printKuning("                            ███         ██████████         ██████████████████              \n");
    printKuning("                  █████████████                            ███     ███     ███             \n");
    printKuning("               ████                    ██        ██        ██               ██             \n");
    printKuning("             ███                       ███████████         ███              ██             \n");
    printKuning("            ███                            ███              ███            ███             \n");
    printKuning("            ██                                               ████        ███              \n");
    printKuning("           ██                             ██████               ███     ██████             \n");
    printKuning("           ██                             ██████                 ███ ████  ██             \n");
    printKuning("           ███                            ██████                   ████   ███             \n");
    printKuning("            ███                     ██████████████████                    ██              \n");
    printKuning("             ███                    ██████████████████                   ██               \n");
    printKuning("               ████                 ██████████████████                ████                \n");
    printKuning("                  ████████████      ██████████████████      ███████████                   \n");
    printKuning("                            ██           ███████            ██                            \n");
    printKuning("                            ██           ███████            ██                            \n");
    printKuning("                            ██           ███████            ██                            \n");
    printKuning("                           ███                              ███                           \n");
    printKuning("                           ██                                ██                            \n");
    printKuning("                           ██                                ██                            \n");
    printKuning("                           ██             ██████             ██                            \n");
    printKuning("                           ██             ██  ██             ██                            \n");
    printKuning("                         ███             ██   ███             ███                          \n");
    printKuning("                        ███              ██    ██              ███                         \n");
    printKuning("                        ██             ███      ███             ██                         \n");
    printKuning("                         ████████████████        ████████████████                         \n");
    printf("\n");
    printf("\n");
    printBold("                                       Welcome to\n");
    printKuningBold("                      HEALTHCORE-N: Healthcare Core System by Nimons\n");
}