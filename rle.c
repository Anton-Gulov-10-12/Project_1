#include "RLE.h"

void write_rle_to_file(const char *bword, int len, FILE *g) {
    if (len <= 0) return;
    int p = bword[0];
    int ct = 1;
    for (int i = 1; i < len; i++) {
        if (bword[i] == p) {
            ct++;
        } else {
            fwrite(&p, 1, 1, g);
            fwrite(&ct, sizeof(int), 1, g);
            p = bword[i];
            ct = 1;
        }
    }
    fwrite(&p, 1, 1, g);
    fwrite(&ct, sizeof(int), 1, g);
}

void toBits(char *word, char *bword, int k) {
    int pos = 0;
    for (int j = 0; j < k; j++) {
        unsigned char c = word[j];
        for (int i = 7; i >= 0; i--) {
            bword[pos++] = ((c >> i) & 1) + '0';
        }
    }
    bword[pos] = '\0';
}

char *words(FILE *f, char *word, int *kol) {
    *kol = 0;
    int c;
    while ((c = getc(f)) != EOF) {
        word = realloc(word, *kol + 1);
        word[*kol] = c;
        *kol += 1;
    }
    return word;
}

void read_rle_to_file(FILE *f, FILE *g) {
    char p;
    int ct;
    int pos = 0;
    int bb = 0;
    while (fread(&p, 1, 1, f) == 1 && fread(&ct, sizeof(int), 1, f) == 1) {
        for (int i = 0; i < ct; i++) {
            bb = (bb << 1) | (p - '0');
            pos++;
            if (pos == 8) {
                unsigned char byte = bb;
                fwrite(&byte, 1, 1, g);
                pos = 0;
                bb = 0;
            }
        }
    }
}
