typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

// BSS領域をクリアする関数
#include "rpi_bss.h"

void clearBss(void) {
    extern uint64_t __bss_start;
    extern uint64_t __bss_end;

    uint64_t *p = &__bss_start;
    uint64_t *end = &__bss_end;

    while (p < end) {
        *p++ = 0ULL;
    }
}