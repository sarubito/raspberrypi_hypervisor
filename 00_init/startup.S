// start.S
// Version - 1.0.0

// Description - Coretex-A72 startup code

.global _start
.section .text

_start:
    // 1. Multi Core Control
    // Since the Cortex-A72 features a 4-core configuration, all cores except Core 0 are set to a standby state.
    mrs  x0, MPIDR_EL1
    and  x0, x0, #0x3
    cbnz x0, secondary_loop

    msr DAIFSet, #0xf

    // ------------------------------------------------------------------
    // 3. スタックポインタ (sp) の設定
    //    プログラムの配置開始番地 0x80000 をスタックの先頭 (底) とし、
    //    下位アドレスに向かってスタックが伸びるように配置します
    // ------------------------------------------------------------------
    mov     x0, #0x0000
    movk    x0, #0x0008, lsl #16    // x0 = 0x00080000 (即値で直接構築)
    mov     sp, x0

    // ------------------------------------------------------------------
    // 5. C言語の main 関数を実行
    // ------------------------------------------------------------------
    bl      main

    // ------------------------------------------------------------------
    // 6. main からリターンした場合は無限ループで安全に停止
    // ------------------------------------------------------------------
hang:
    wfe
    b       hang

secondary_loop:
1: wfe                  //// https://developer.arm.com/documentation/ka001283/latest/
    b 1b
