#include "bitmap.h"
#include <assert.h>
int main(){
    for (size_t n=1; n<=97; n++){
        Bitmap* a = allocate_bitmap(n);
        Bitmap* b = allocate_bitmap(n);
        assert(a && b);
        assert(count_bits(a) == 0);
        invert_bitmap(a);
        assert(count_bits(a) == n);
        set_bit(b, n-1, 1);
        and_bitmap(a,b);
        assert(count_bits(a) == 1);
        assert(get_bit(a,n-1) == 1);
        invert_bitmap(a);
        or_bitmap(a,b);
        assert(count_bits(a) == n);
        assert(set_bit(a,n,1) == -1);
        free_bitmap(a); free_bitmap(b);
    }
    return 0;
}
