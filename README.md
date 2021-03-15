# Bitmaps

What we want is an array of booleans, however we don't really need
    an entire byte to represent whether or not something is true.
    We can instead refer to each bit of an int as an element of our array.

    ie: bit 35 would be in word 1, at bit 3 (both indexed from 0).
    This also means if the size isn't a multiple of 32 we need to
    allocate another word, even if we're only using one bit of it.

Notably we need to account for the unused bits when inverting a map, else the number of set bits may be greater than the size of the map. The set operations modify the first map.

````
gcc bitmap.c main.c -o bitmap
gcc bitmap.c test.c -o test
./test
````
