#ifndef CUSTOM_TYPES_H
#define CUSTOM_TYPES_H

typedef signed char int8_t;
typedef unsigned char uint8_t;

typedef signed short int16_t;
typedef unsigned short uint16_t;

/* 32ビット整数 (16ビットマイコンか32/64ビット環境かで分岐) */
#if defined(__AVR__) || defined(__MSP430__) || (defined(__SIZEOF_INT__) && __SIZEOF_INT__ == 2)
    /* 16ビット環境では int が 16bit のため long を使う */
    typedef signed long        int32_t;
    typedef unsigned long      uint32_t;
#else
    /* 32ビット・64ビット環境では通常 int が 32bit */
    typedef signed int         int32_t;
    typedef unsigned int       uint32_t;
#endif

// 64ビット整数 (64ビット環境かどうかで分岐)
#if defined(__SIZEOF_LONG_LONG__) && __SIZEOF_LONG_LONG__ == 8
    typedef signed long long   int64_t;
    typedef unsigned long long uint64_t;
#else
    typedef signed long        int64_t;
    typedef unsigned long      uint64_t;
#endif

/* サイズチェック（コンパイル時にビット幅のズレを検知する安全策） */
typedef char check_int8_size[(sizeof(int8_t) == 1) ? 1 : -1];
typedef char check_int16_size[(sizeof(int16_t) == 2) ? 1 : -1];
typedef char check_int32_size[(sizeof(int32_t) == 4) ? 1 : -1];
typedef char check_int64_size[(sizeof(int64_t) == 8) ? 1 : -1];

#endif // CUSTOM_TYPES_H