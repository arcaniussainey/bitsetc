#ifndef BITMAP_H
#define BITMAP_H
#include <stdint.h>
#include <stddef.h>

typedef struct {
    size_t size_bits;
    size_t size_words;
    uint32_t* words;
} Bitmap;

Bitmap* allocate_bitmap(size_t bits);
int set_bit(Bitmap* map, size_t i, int val);
int get_bit(Bitmap* map, size_t i);
void free_bitmap(Bitmap* map);
int and_bitmap(Bitmap* map, Bitmap* o);
int or_bitmap(Bitmap* map, Bitmap* o);
int invert_bitmap(Bitmap* map);
size_t count_bits(Bitmap* map);
#endif
