#ifndef SYSTEM_TIMER_H
#define SYSTEM_TIMER_H

// BCM2711のシステムタイマーのベースアドレス
#define HARDWARE_SYSTEM_TIMER_BASE 0xFE003000UL
#define SYSTEM_TIMER_CS  (HARDWARE_SYSTEM_TIMER_BASE + 0x00) // Control/Status
#define SYSTEM_TIMER_CLO (HARDWARE_SYSTEM_TIMER_BASE + 0x04) //Counter Lower 32 bits
#define SYSTEM_TIMER_CHI (HARDWARE_SYSTEM_TIMER_BASE + 0x08) //Counter Higher 32 bits
#define SYSTEM_TIMER_C0  (HARDWARE_SYSTEM_TIMER_BASE + 0x0C) //Compare 0
#define SYSTEM_TIMER_C1  (HARDWARE_SYSTEM_TIMER_BASE + 0x10) //Compare 1
#define SYSTEM_TIMER_C2  (HARDWARE_SYSTEM_TIMER_BASE + 0x14) //Compare 2
#define SYSTEM_TIMER_C3  (HARDWARE_SYSTEM_TIMER_BASE + 0x18) //Compare 3

void system_timer_init(void);

unsigned long long get_system_timer(void);

void delay_microseconds(unsigned int microseconds);

void delay_milliseconds(unsigned int milliseconds);

void delay_seconds(unsigned int seconds);

#endif