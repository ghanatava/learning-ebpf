#include <stdio.h>   // printf
#include <limits.h>  // CHAR_BIT, UCHAR_MAX
#include <stddef.h>  // size_t

// Same pattern as your snippet:
typedef union unsignedInspect unsignedInspect;

union unsignedInspect {
    unsigned val;                          // one unsigned integer
    unsigned char bytes[sizeof(unsigned)]; // its raw bytes
};

int main(void) {
    // Initialize the union so that the 'val' member is 0xAABBCCDD
    unsignedInspect twofold = { .val = 0xAABBCCDDu };

    printf("sizeof(unsigned) = %zu\n", sizeof(unsigned));
    printf("CHAR_BIT         = %d\n", CHAR_BIT);
    printf("UCHAR_MAX        = %u\n\n", (unsigned)UCHAR_MAX);

    // View #1: as an unsigned integer
    printf("twofold.val   = 0x%.08X\n", twofold.val);

    // View #2: as raw bytes
    for (size_t i = 0; i < sizeof twofold.bytes; ++i) {
        printf("twofold.bytes[%zu] = 0x%.02hhX\n", i, twofold.bytes[i]);
    }
    printf("\n");

    // Recompute the same value from its four "representation digits"
    // assuming sizeof(unsigned) == 4 and CHAR_BIT == 8
    unsigned recomposed =
        (0xAAu << (CHAR_BIT * 3)) |  // highest-order byte
        (0xBBu << (CHAR_BIT * 2)) |  // next
        (0xCCu << (CHAR_BIT * 1)) |  // next
        (0xDDu << (CHAR_BIT * 0));   // lowest-order byte

    printf("recomposed    = 0x%.08X\n", recomposed);

    return 0;
}
