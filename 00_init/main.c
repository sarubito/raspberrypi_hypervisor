#include "rpi_lib/rpi.h"

// volatile int dataVal = 1;
// volatile int bssVal;

#define GPFSEL1 0xFE200004
#define GPSET0  0xFE20001C
#define GPCLR0  0xFE200028


int main(void) {
	// const char * volatile rodataVal = "HogeHoge!";
    rpi_init();

    //1. GPIO16を出力モードに設定
    *(volatile unsigned int *)GPFSEL1 &= ~(0x07 << 18); // GPIO16のビットをクリア
    //2. GPIO16をHighに設定
    *(volatile unsigned int *)GPFSEL1 |= (0x01 << 18); // GPIO16を出力モードに設定

    //3. 無限ループ(最適化で消される可能性があるのでタイマー割り込みで止める)
    while(1) {
        // LED 点灯 (HIGH)
        *(volatile unsigned int *)GPSET0 = (0x01 << 16);
        delay_milliseconds(100);

        // LED 消灯 (LOW)
        *(volatile unsigned int *)GPCLR0 = (0x01 << 16);
        delay_milliseconds(100);
    }

    return 0;
}
