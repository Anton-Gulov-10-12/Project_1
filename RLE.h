#ifndef RLE_H
#define RLE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void write_rle_to_file(const char *bword, int len, FILE *g);

void toBits(char *word, char *bword, int k);

char *words(FILE *f, char *word, int *kol);

void read_rle_to_file(FILE *f, FILE *g);

#endif 
