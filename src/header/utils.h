#ifndef UTILS_H
#define UTILS_H

// Hilangkan spasi di awal dan akhir string (in-place)
void trim(char *str);

// Konversi string ke lowercase (in-place)
void to_lowercase(char *str);

// Hilangkan spasi di awal string (mengembalikan pointer baru)
char *skip_leading_space(char *str);

// Hilangkan newline akhir (\n) jika ada
void strip_newline(char *str);

#endif
