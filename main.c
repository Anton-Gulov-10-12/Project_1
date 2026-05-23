#include <stdio.h>
#include <stdlib.h>
#include "RLE.h"

int main(void) {
    FILE *f;
    FILE *g;
    unsigned char re[256];
    char r1[256];
    char r2[256];
    char *word  = malloc(1);
    char *bword = malloc(1);
    int k;

    printf("Введите режим работы w-сжатие, r-распаковка\n");
    scanf("%255s", re);
    printf("Введите название входного файла: ");
    scanf("%255s", r1);
    printf("Введите название выходного файла: ");
    scanf("%255s", r2);

    f = fopen(r1, "rb");
    g = fopen(r2, "wb");

    if (f == NULL) {
        printf("\033[1;31mОшибка открытия файла\033[0m\n");
        return 1;
    }
    if (g == NULL) {
        printf("\033[1;31mОшибка создания выходного файла\033[0m\n");
        fclose(f);
        return 1;
    }

    if (re[0] == 'w') {
        word  = words(f, word, &k);
        bword = realloc(bword, k * 8 + 1);
        toBits(word, bword, k);
        write_rle_to_file(bword, k * 8, g);

        fseek(f, 0, SEEK_END);
        long size_in = ftell(f);
        fseek(g, 0, SEEK_END);
        long size_out = ftell(g);

        printf("До сжатия: %ld bytes\n",   size_in);
        printf("После сжатия: %ld bytes\n", size_out);
        printf("Коэффициент: %.9f\n", (double)size_out / size_in);
    }

    if (re[0] == 'r') {
        read_rle_to_file(f, g);
    }

    free(word);
    free(bword);
    fclose(f);
    fclose(g);
    return 0;
}
