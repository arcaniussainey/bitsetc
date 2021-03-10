#include "bitmap.h"
#include <stdio.h>

int main(){
    Bitmap* map = allocate_bitmap(65);
    if (map == NULL){return 1;}
    set_bit(map, 31, 1);
    set_bit(map, 32, 1);
    set_bit(map, 64, 1);
    set_bit(map, 32, 0);
    // want to see if this works between words as well
    for (int i=0; i<65; i++){
        printf("%d", get_bit(map, i));
        if (i%32 == 31){printf(" ");}
    }
    printf("\n");
    invert_bitmap(map);
    printf("%zu set bits\n", count_bits(map));
    free_bitmap(map);
    return 0;
}
