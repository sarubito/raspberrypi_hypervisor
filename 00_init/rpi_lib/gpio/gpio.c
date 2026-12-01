#include "gpio.h"

void gpio_set_mode(uint8_t pin, GpioMode mode) {
    if(pin > 57) {
        // 無効なピン番号の場合は何もしない
        // return; は、関数の実行を終了し、呼び出し元に制御を戻すためのキーワード
        return;
    }
    
    /*GPFSELレジスタのアドレスを計算
    例：GPIO16の場合、
    reg_index = 16 / 10 = 1
    bit_index = (16 % 10) * 3 = 18
    GPFSEL1のアドレス = GPIO_REGISTER_BASE + (1 * 4) = GPIO_REGISTER_BASE + 0x04
    gpfsel_regはvolatile uint32_t *型で、GPFSEL1のGPIO16に対応するビットを操作するために使用される
    16を指定した場合、gpfsel_regはFE200004を指すことになる
    */
    uint32_t reg_index = pin / 10; // 各GPIOピンは10個ごとに1つのレジスタに対応
    uint32_t bit_index = (pin % 10) * 3; // 各ピンは3ビットで表される
    volatile uint32_t *gpfsel_reg 
        = (volatile uint32_t *)(GPIO_REGISTER_BASE + (reg_index * 4)); // GPFSELレジスタのアドレス
    /* GPFSELレジスタの指定されたビットを設定 */
    unsigned int mask = 0x07 << bit_index; // 3ビットのマスクを作成
    mask = ~mask; // マスクを反転して、指定されたビットをクリアするために使用
    *gpfsel_reg = *gpfsel_reg & mask; // 指定されたビットをクリア
    unsigned int mode_bits = (unsigned int)mode << bit_index; // モードを指定されたビット位置にシフト
    *gpfsel_reg = *gpfsel_reg | mode_bits; // 指定されたビットにモードを設定
}

void gpio_write(uint8_t pin, int value) {
    uint32_t reg_index = pin / 32; // 各GPIOピンは32個ごとに1つのレジスタに対応
    uint32_t bit_index = pin % 32; // 各ピンは1ビットで表される
    volatile uint32_t *gpset_reg 
        = (volatile uint32_t *)(GPIO_REGISTER_BASE + 0x1C + (reg_index * 4)); // GPSETレジスタのアドレス
    volatile uint32_t *gpclr_reg 
        = (volatile uint32_t *)(GPIO_REGISTER_BASE + 0x28 + (reg_index * 4)); // GPCLRレジスタのアドレス
    if (value) {
        *gpset_reg = (1 << bit_index); // 指定されたビットをセット（HIGH）
    } else {
        *gpclr_reg = (1 << bit_index); // 指定されたビットをクリア（LOW）
    }
}

int gpio_read(uint8_t pin) {
    uint32_t reg_index = pin / 32; // 各GPIOピンは32個ごとに1つのレジスタに対応
    uint32_t bit_index = pin % 32; // 各ピンは1ビットで表される
    volatile uint32_t *gplev_reg 
        = (volatile uint32_t *)(GPIO_REGISTER_BASE + 0x34 + (reg_index * 4)); // GPLEVレジスタのアドレス
    return (*gplev_reg & (1 << bit_index)) ? 1 : 0; // 指定されたビットの状態を返す
}

DigitalOut digital_out_init(uint8_t pin) {
    DigitalOut output;
    output.pin = pin;
    gpio_set_mode(pin, GPIO_MODE_OUTPUT); // GPIOピンを出力モードに設定
    return output;
}

void digital_out_write(DigitalOut *out, int value) {
    gpio_write(out->pin, value); // DigitalOut構造体のピンに対して値を書き込む
}

DigitalIn digital_in_init(uint8_t pin) {
    DigitalIn input;
    input.pin = pin;
    gpio_set_mode(pin, GPIO_MODE_INPUT); // GPIOピンを入力モードに設定
    return input;
}

int digital_in_read(DigitalIn *in) {
    return gpio_read(in->pin); // DigitalIn構造体のピンの状態を返す
}