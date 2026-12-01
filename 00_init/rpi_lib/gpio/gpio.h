#ifndef GPIO_H
#define GPIO_H

#include "../base/custom_types.h"

// ULLは64bit L=32bit
#define GPIO_REGISTER_BASE 0xFE200000ULL

// GPIOのレジスタのアドレスを定義

#define GPFSEL0 (GPIO_REGISTER_BASE + 0x00)
#define GPFSEL1 (GPIO_REGISTER_BASE + 0x04)
#define GPFSEL2 (GPIO_REGISTER_BASE + 0x08)
#define GPFSEL3 (GPIO_REGISTER_BASE + 0x0C)
#define GPFSEL4 (GPIO_REGISTER_BASE + 0x10)
#define GPFSEL5 (GPIO_REGISTER_BASE + 0x14)

#define GPSET0  (GPIO_REGISTER_BASE + 0x1C)
#define GPSET1  (GPIO_REGISTER_BASE + 0x20)

#define GPCLR0  (GPIO_REGISTER_BASE + 0x28)
#define GPCLR1  (GPIO_REGISTER_BASE + 0x2C)

#define GPLEV0  (GPIO_REGISTER_BASE + 0x34)
#define GPLEV1  (GPIO_REGISTER_BASE + 0x38)

#define GPEDS0  (GPIO_REGISTER_BASE + 0x40)
#define GPEDS1  (GPIO_REGISTER_BASE + 0x44)

#define GPREN0  (GPIO_REGISTER_BASE + 0x4C)
#define GPREN1  (GPIO_REGISTER_BASE + 0x50)

#define GPFEN0  (GPIO_REGISTER_BASE + 0x58)
#define GPFEN1  (GPIO_REGISTER_BASE + 0x5C)

#define GPHEN0  (GPIO_REGISTER_BASE + 0x64)
#define GPHEN1  (GPIO_REGISTER_BASE + 0x68)

#define GPLEN0  (GPIO_REGISTER_BASE + 0x70)
#define GPLEN1  (GPIO_REGISTER_BASE + 0x74)

#define GPAREN0 (GPIO_REGISTER_BASE + 0x7C)
#define GPAREN1 (GPIO_REGISTER_BASE + 0x80)

#define GPAFEN0 (GPIO_REGISTER_BASE + 0x88)
#define GPAFEN1 (GPIO_REGISTER_BASE + 0x8C)

#define GPIO_PUP_PDN_CNTRL_REG0 (GPIO_REGISTER_BASE + 0xE4)
#define GPIO_PUP_PDN_CNTRL_REG1 (GPIO_REGISTER_BASE + 0xE8)
#define GPIO_PUP_PDN_CNTRL_REG2 (GPIO_REGISTER_BASE + 0xEC)
#define GPIO_PUP_PDN_CNTRL_REG3 (GPIO_REGISTER_BASE + 0xF0)

typedef enum {
    GPIO_MODE_INPUT = 0x00,
    GPIO_MODE_OUTPUT = 0x01,
    GPIO_MODE_ALT0 = 0x04,
    GPIO_MODE_ALT1 = 0x05,
    GPIO_MODE_ALT2 = 0x06,
    GPIO_MODE_ALT3 = 0x07,
    GPIO_MODE_ALT4 = 0x03,
    GPIO_MODE_ALT5 = 0x02,
} GpioMode;


typedef struct
{
    uint8_t pin;
} DigitalOut;

typedef struct {
    uint8_t pin;
} DigitalIn;

void gpio_set_mode(uint8_t pin, GpioMode mode);
void gpio_write(uint8_t pin, int value);
int gpio_read(uint8_t pin);

DigitalOut digital_out_init(uint8_t pin);
void digital_out_write(DigitalOut *out, int value);

DigitalIn digital_in_init(uint8_t pin);
int digital_in_read(DigitalIn *in);


#endif // GPIO_H