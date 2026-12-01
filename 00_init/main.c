#include "rpi_lib/rpi.h"


int main(void) {
    rpi_init();
    // GPIO16を出力モードに設定
    DigitalOut led = digital_out_init(16);

    //3. 無限ループ(最適化で消される可能性があるのでタイマー割り込みで止める)
    while(1) {
        // LED 点灯 (HIGH)
        digital_out_write(&led, 1);
        delay_milliseconds(1000);

        // LED 消灯 (LOW)
        digital_out_write(&led, 0);
        delay_milliseconds(1000);
    }

    return 0;
}
