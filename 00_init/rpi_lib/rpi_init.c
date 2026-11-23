#include "rpi.h"

void rpi_init(void){
    // BSS領域をクリアする
    clearBss();

    // システムタイマーを初期化する
    system_timer_init();
}