#include <stdint.h>

// Prototipos de las funciones en ensamblador
extern void tea_encrypt_opt(uint32_t v0, uint32_t v1,
                            uint32_t k0, uint32_t k1, uint32_t k2, uint32_t k3);
extern void tea_decrypt_opt(uint32_t v0, uint32_t v1,
                            uint32_t k0, uint32_t k1, uint32_t k2, uint32_t k3);

// ======================
// Funciones de impresión
// ======================

void print_char(char c) {
    // UART mapeado en QEMU (SiFive UART0)
    volatile char *uart = (volatile char*)0x10000000;
    *uart = c;
}

void print_number(int num) {
    if (num == 0) {
        print_char('0');
        return;
    }

    if (num < 0) {
        print_char('-');
        num = -num;
    }

    char buffer[10];
    int i = 0;

    while (num > 0) {
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    while (i > 0) {
        print_char(buffer[--i]);
    }
}

void print_hex(uint32_t num) {
    const char hex_chars[] = "0123456789ABCDEF";
    print_string("0x");
    for (int i = 28; i >= 0; i -= 4) {
        print_char(hex_chars[(num >> i) & 0xF]);
    }
}

void print_string(const char* str) {
    while (*str) {
        print_char(*str++);
    }
}

// ======================
// Función principal
// ======================

typedef struct {
    uint32_t v0;
    uint32_t v1;
} block_t;

// Wrappers para capturar a0/a1 (ya que el ensamblador devuelve 2 valores)
block_t call_encrypt(uint32_t v0, uint32_t v1,
                     uint32_t k0, uint32_t k1, uint32_t k2, uint32_t k3) {
    block_t out;
    register uint32_t r0 asm("a0") = v0;
    register uint32_t r1 asm("a1") = v1;
    register uint32_t r2 asm("a2") = k0;
    register uint32_t r3 asm("a3") = k1;
    register uint32_t r4 asm("a4") = k2;
    register uint32_t r5 asm("a5") = k3;
    asm volatile (
        "jal ra, tea_encrypt_opt"
        : "+r"(r0), "+r"(r1)
        : "r"(r2), "r"(r3), "r"(r4), "r"(r5)
        : "ra","s0","s1","s2","t0","t1","t2","t3"
    );
    out.v0 = r0;
    out.v1 = r1;
    return out;
}

block_t call_decrypt(uint32_t v0, uint32_t v1,
                     uint32_t k0, uint32_t k1, uint32_t k2, uint32_t k3) {
    block_t out;
    register uint32_t r0 asm("a0") = v0;
    register uint32_t r1 asm("a1") = v1;
    register uint32_t r2 asm("a2") = k0;
    register uint32_t r3 asm("a3") = k1;
    register uint32_t r4 asm("a4") = k2;
    register uint32_t r5 asm("a5") = k3;
    asm volatile (
        "jal ra, tea_decrypt_opt"
        : "+r"(r0), "+r"(r1)
        : "r"(r2), "r"(r3), "r"(r4), "r"(r5)
        : "ra","s0","s1","s2","t0","t1","t2","t3"
    );
    out.v0 = r0;
    out.v1 = r1;
    return out;
}

int main(void) {
    uint32_t k[4] = {0x12345678, 0x9ABCDEF0, 0xFEDCBA98, 0x76543210};
    block_t plain = {0x486F6C61, 0x31323334};

    print_string("Plain : ");
    print_hex(plain.v0); print_char(' ');
    print_hex(plain.v1); print_char('\n');

    block_t enc = call_encrypt(plain.v0, plain.v1, k[0], k[1], k[2], k[3]);
    print_string("Encrypt: ");
    print_hex(enc.v0); print_char(' ');
    print_hex(enc.v1); print_char('\n');

    block_t dec = call_decrypt(enc.v0, enc.v1, k[0], k[1], k[2], k[3]);
    print_string("Decrypt: ");
    print_hex(dec.v0); print_char(' ');
    print_hex(dec.v1); print_char('\n');

    while (1);
}

