# ----------------------------------------------------------------------
# 1. ツールチェーンの設定 (64bit AArch64用)
# ----------------------------------------------------------------------
CROSS   ?= aarch64-none-elf-

CC      = $(CROSS)gcc
AS      = $(CROSS)as
LD      = $(CROSS)ld
OBJCOPY = $(CROSS)objcopy
OBJDUMP = $(CROSS)objdump
RM      = rm -f

# ----------------------------------------------------------------------
# 2. ソースファイルおよびオブジェクトファイルの設定
# ----------------------------------------------------------------------
# エントリアセンブラ
STARTUP = startup.o

# C言語ソースファイル
CSRCS   = main.c \
		  rpi_lib/rpi_init.c \
          rpi_lib/bss/clearbss.c \
          rpi_lib/timer/system_timer.c \
		  rpi_lib/gpio/gpio.c \
		  rpi_lib/base/custom_types.c

# オブジェクトファイルリスト
COBJS   = $(CSRCS:.c=.o)

# ----------------------------------------------------------------------
# 3. リンカスクリプトと出力ターゲット名
# ----------------------------------------------------------------------
LDS     = rpiMicon.lds
ELF     = kernel8.elf
TARGET  = kernel8.img
MAP     = kernel8.map
DISASM  = kernel8.disasm

# ----------------------------------------------------------------------
# 4. コンパイル / アセンブルオプション (Cortex-A72用)
# ----------------------------------------------------------------------
# インクルード検索パス:
# -I.         : main.c やカレントのヘッダ
# -Irpi_lib   : rpi_lib/rpi.h (main.c 内で #include "rpi.h" または #include "rpi_lib/rpi.h" の両方に対応)
# サブディレクトリ内のヘッダも検索対象に追加
INCLUDES = -I. -Irpi_lib -Irpi_lib/bss -Irpi_lib/timer

CFLAGS  = -mcpu=cortex-a72 -O2 -Wall -Wextra
CFLAGS += -ffreestanding -nostdinc -fno-builtin -fno-stack-protector
CFLAGS += $(INCLUDES)

ASFLAGS = -mcpu=cortex-a72 -O2 -Wall
ASFLAGS += -ffreestanding -nostdinc -fno-builtin

# ----------------------------------------------------------------------
# 5. ビルド規則
# ----------------------------------------------------------------------
all: $(TARGET) $(DISASM)

# ELF のリンク: $(STARTUP) を先頭に渡して 0x80000 番地に _start を配置
$(ELF): $(STARTUP) $(COBJS) $(LDS)
	$(LD) -static -nostdlib -T $(LDS) $(STARTUP) $(COBJS) -Map=$(MAP) `$(CC) -print-libgcc-file-name` -o $@

# 生バイナリ (kernel8.img) の生成
$(TARGET): $(ELF)
	$(OBJCOPY) -O binary $< $@

# 逆アセンブル出力 (確認用)
$(DISASM): $(ELF)
	$(OBJDUMP) -d $< > $@

# アセンブラのビルドルール
startup.o: startup.S
	$(CC) $(ASFLAGS) -c $< -o $@

# 各C言語ファイルの個別ビルドルール
main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

rpi_lib/bss/clearbss.o: rpi_lib/bss/clearbss.c
	$(CC) $(CFLAGS) -c $< -o $@

rpi_lib/timer/system_timer.o: rpi_lib/timer/system_timer.c
	$(CC) $(CFLAGS) -c $< -o $@

rpi_lib/gpio/gpio.o: rpi_lib/gpio/gpio.c
	$(CC) $(CFLAGS) -c $< -o $@

rpi_lib/base/custom_types.o: rpi_lib/base/custom_types.c
	$(CC) $(CFLAGS) -c $< -o $@

# クリーンアップ
clean:
	$(RM) $(STARTUP) $(COBJS) $(ELF) $(TARGET) $(MAP) $(DISASM)

.PHONY: all clean