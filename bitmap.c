#include "bitmap.h"
#include <stdlib.h>

#define BITS_PW 32

/*
    What we want is an array of booleans, however we don't really need
    an entire byte to represent whether or not something is true.
    We can instead refer to each bit of an int as an element of our array.

    ie: bit 35 would be in word 1, at bit 3 (both indexed from 0).
    This also means if the size isn't a multiple of 32 we need to
    allocate another word, even if we're only using one bit of it.
*/
Bitmap* allocate_bitmap(size_t bits){
    if (bits == 0){return NULL;}
    Bitmap* map = malloc(sizeof(Bitmap));
    if (map == NULL){return NULL;}
    map->size_bits = bits;
    map->size_words = bits/BITS_PW + (bits%BITS_PW != 0);
    map->words = calloc(map->size_words, sizeof(uint32_t));
    if (map->words == NULL){
        free(map);
        return NULL;
    }
    return map;
}

int set_bit(Bitmap* map, size_t i, int val){
    if (i >= map->size_bits){return -1;}
    uint32_t mask = (uint32_t)1 << (i%BITS_PW);
    // OR to set, AND with the inverse to unset
    if (val){map->words[i/BITS_PW] |= mask;}
    else {map->words[i/BITS_PW] &= ~mask;}
    return 1;
}

int get_bit(Bitmap* map, size_t i){
    if (i >= map->size_bits){return -1;}
    return (map->words[i/BITS_PW] >> (i%BITS_PW)) & 1;
}

void free_bitmap(Bitmap* map){
    free(map->words);
    free(map);
}

// could add some set operations to this, ie AND two maps word by word

int and_bitmap(Bitmap* map, Bitmap* o){
    if (map->size_bits != o->size_bits){return -1;}
    for (size_t i=0; i<map->size_words; i++){
        map->words[i] &= o->words[i];
    }
    return 1;
}

int or_bitmap(Bitmap* map, Bitmap* o){
    if (map->size_bits != o->size_bits){return -1;}
    for (size_t i=0; i<map->size_words; i++){
        map->words[i] |= o->words[i];
    }
    return 1;
}

int invert_bitmap(Bitmap* map){
    for (size_t i=0; i<map->size_words; i++){
        map->words[i] = ~map->words[i];
    }
    // we don't actually have all 32 bits in the last word, so clear the extras
    size_t rem = map->size_bits%BITS_PW;
    if (rem != 0){map->words[map->size_words-1] &= ((uint32_t)1 << rem)-1;}
    return 1;
}

/*
    Subtracting one from an int flips the rightmost set bit and all
    bits following it. Ie: 10110000 - 1 = 10101111.
    AND the two and we're left with 10100000. So we can count the
    number of times we can do this, rather than going through every bit.
*/
size_t count_bits(Bitmap* map){
    size_t count = 0;
    for (size_t i=0; i<map->size_words; i++){
        uint32_t val = map->words[i];
        while (val){
            val &= val-1;
            count++;
        }
    }
    return count;
}
