#include "system_timer.h"

void system_timer_init(void) {
    // タイマーの初期化処理をここに記述する
    /*
    // ① 「0x7E003000番地」を指すポインタ（住所録）を作る
        0x7E003000だけでは、ただの数字なので、コンピュータはそれが何を意味するのか分からない。
        そこで、0x7E003000という数字を「この数字はメモリの住所を表している」という意味に変換するために、ポインタという仕組みを使う。
        volatime unsigned int*をつけることで、コンピュータに「この数字はメモリの住所を表している」と教えることができる。
        volatile unsigned int *ptr = (volatile unsigned int *)0x7E003000;

        // ② その住所にある箱の中身に 0x0000000F を書き込む
        *ptr = 0x0000000F;
        下の宣言は上記の2行を1行にまとめたもの。コンピュータは上記の2行と同じ意味として解釈する。
    */
    // ③ 0x7E003000番地にある箱の中身に 0x0000000F を書き込むことで、タイマーをクリアすることができる。
    *(volatile unsigned int *)SYSTEM_TIMER_CS = 0x0000000F;

    // Compareをクリアする。前回の値が残っていると、タイマー割り込みがすぐに発生してしまうため。
    // *(volatile unsigned int *)SYSTEM_TIMER_C0 = 0xFFFFFFFF; // Compare 0のフラグをすべてをクリア
    // *(volatile unsigned int *)SYSTEM_TIMER_C1 = 0xFFFFFFFF; // Compare 1のフラグをすべてをクリア
    // *(volatile unsigned int *)SYSTEM_TIMER_C2 = 0xFFFFFFFF; // Compare 2のフラグをすべてをクリア
    // *(volatile unsigned int *)SYSTEM_TIMER_C3 = 0xFFFFFFFF; // Compare 3のフラグをすべてをクリア
}

// raspberry pi は1MHzクロックのためマイクロ秒が基準となる
unsigned long long get_system_timer(void) {
    // 指定された時間だけ遅延させる処理をここに記述する
    unsigned int chi, clo;

    // カウンタを取得
    chi = *(volatile unsigned int *)SYSTEM_TIMER_CHI;
    clo = *(volatile unsigned int *)SYSTEM_TIMER_CLO;

    //読み出し中の桁溢れ(オーバーフロー)をチェック
    if(chi != *(volatile unsigned int *)SYSTEM_TIMER_CHI) {
        // chiが変化していた場合、再度読み出す
        chi = *(volatile unsigned int *)SYSTEM_TIMER_CHI;
        clo = *(volatile unsigned int *)SYSTEM_TIMER_CLO;
    }

    // 64ビット値に結合する
    // 0x0000000000000000ULLは左シフトのためのプレースホルダーで、64ビットの値を作るために使用する
    unsigned long long hard_system_timer_value = ((unsigned long long)chi << 32 | 0x0000000000000000ULL) | clo;

    return hard_system_timer_value;
}

void delay_microseconds(unsigned int microseconds) {
    unsigned long long start_time = get_system_timer();
    unsigned long long end_time = start_time + microseconds;

    while (get_system_timer() < end_time) {
        // 何もしないで待つ
    }
}

void delay_milliseconds(unsigned int milliseconds) {
    // ミリ秒をマイクロ秒に変換して遅延させる
    unsigned long long start_time = get_system_timer();
    unsigned long long end_time = start_time + (milliseconds * 1000ULL);

    while (get_system_timer() < end_time) {
        // 何もしないで待つ
    }
}

void delay_seconds(unsigned int seconds) {
    // 秒をマイクロ秒に変換して遅延させる
    unsigned long long start_time = get_system_timer();
    unsigned long long end_time = start_time + (seconds * 1000000ULL);

    while (get_system_timer() < end_time) {
        // 何もしないで待つ
    }
}