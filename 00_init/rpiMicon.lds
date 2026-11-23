OUTPUT_ARCH(aarch64)
ENTRY(_start)

SECTIONS
{
    /* 1. 開始アドレスの設定(Raspberry Pi 4 64-bitの標準ロード番地)*/
    . = 0x80000;
    .text : {
        *(.text*)
    }

    . =ALIGN(8);

    __rodata_start = .;
    .rodata : {
        *(.rodata)
    }
    . =ALIGN(8);
    __rodata_end = .;

    __data_start = .;
    .data : {
        *(.data)
    }
    __data_end = .;

    __bss_start = .;
    .bss : {
        *(.bss)
    }
    . =ALIGN(8);
    __bss_end = .;
}