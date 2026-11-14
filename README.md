# A bitmap with 33 bits

```text
                      word 0      word 1
empty               00000000    00000000
after inversion     ffffffff    00000001
```

Why isn't the second word full of ones?

We asked for 33 bits. The allocator gave us room for 64. If we simply
invert both words, counting the members of our set will give us 31
members we couldn't possibly have put there.

[bitmap.c](bitmap.c) clears the unused bits after inversion. That leaves
the rest of the code free to count whole words. Intersection and union
work a word at a time too, writing the result back into the first map.

## Where the word ends

For a zero-based index `i`, the word is `i / 32` and the bit within it
is `i % 32`. At a size of exactly 32, every bit belongs to the set's
storage. At 33, only bit zero of the new word is addressable.

[The test](test.c) walks every size from 1 through 97. It inverts an
empty map, intersects it with a map containing only the last bit, then
checks that writing one position past the end fails.

```sh
cc bitmap.c test.c -o test && ./test
cc bitmap.c main.c -o bitmap && ./bitmap
```
