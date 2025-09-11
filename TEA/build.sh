#!/usr/bin/env bash
set -euo pipefail

echo "=== Building bare-metal RISC-V ELF ==="

TOOLCHAIN=${TOOLCHAIN:-riscv64-unknown-elf-gcc}
OBJDUMP=${OBJDUMP:-riscv64-unknown-elf-objdump}
OBJCOPY=${OBJCOPY:-riscv64-unknown-elf-objcopy}

CFLAGS="-march=rv32im -mabi=ilp32 -nostdlib -ffreestanding -g3 -O2"
LDFLAGS="-T linker.ld -nostdlib -ffreestanding -Wl,--gc-sections"

SRC_C="main.c"
SRC_ASM="startup.s tea.s"
OUT_ELF="tea.elf"
OUT_BIN="tea.bin"

# Compilar fuentes
$TOOLCHAIN $CFLAGS -c $SRC_C -o main.o
for s in $SRC_ASM; do
    $TOOLCHAIN $CFLAGS -c $s -o ${s%.s}.o
done

# Linkear todo
$TOOLCHAIN $CFLAGS main.o startup.o tea.o -o $OUT_ELF $LDFLAGS

# Generar binario plano (opcional)
$OBJCOPY -O binary $OUT_ELF $OUT_BIN

echo "Build success!"
echo "Generated: $OUT_ELF (ELF) and $OUT_BIN (raw binary)"
echo
$OBJDUMP -d $OUT_ELF | head -n 40

