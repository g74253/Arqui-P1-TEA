#include <stdint.h>

// TEA ensamblador
extern void tea_encrypt_opt(uint32_t v0, uint32_t v1,
                            uint32_t k0, uint32_t k1, uint32_t k2, uint32_t k3);
extern void tea_decrypt_opt(uint32_t v0, uint32_t v1,
                            uint32_t k0, uint32_t k1, uint32_t k2, uint32_t k3);


// Estructuras y funciones
typedef struct {
    uint32_t v0;
    uint32_t v1;
} block_t;

void print_char(char c) {
    // imprime un char
    volatile char *uart = (volatile char*)0x10000000;
    *uart = c;
}

void print_string(const char* str) {
    // imprime el string
    while (*str) {
        print_char(*str++);
    }
}

void print_hex(uint32_t num) {
    // imprime el num hexadex
    const char hex_chars[] = "0123456789ABCDEF";
    print_string("0x");
    for (int i = 28; i >= 0; i -= 4) {
        print_char(hex_chars[(num >> i) & 0xF]);
    }
}

// Wrappers
block_t call_encrypt(uint32_t v0, uint32_t v1,
                     uint32_t k0, uint32_t k1, uint32_t k2, uint32_t k3) {
    // encargado de llamar al codigo emsamblador de el encryptado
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
    // llama al descriptador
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


// Utilidades de bloques
void print_block_ascii(uint32_t v0, uint32_t v1) {
    // se encarga de traducir de hexdex a ascii
    for (int i = 24; i >= 0; i -= 8) {
        char c = (v0 >> i) & 0xFF;
        if (c != 0) print_char(c);
    }
    for (int i = 24; i >= 0; i -= 8) {
        char c = (v1 >> i) & 0xFF;
        if (c != 0) print_char(c);
    }
}

void process_message(const char* msg, uint32_t key[4]) {
    // procesa el mensaje
    // Medir longitud
    int len = 0;
    while (msg[len] != '\0') len++;

    // Calcular número de bloques (8 bytes por bloque)
    int num_blocks = (len + 7) / 8;

    // Buffer para mensaje reconstruido
    char recovered[256];
    int rec_idx = 0;

    print_string("Original: ");
    print_string(msg);
    print_char('\n');

    for (int b = 0; b < num_blocks; b++) {
        uint32_t v0 = 0, v1 = 0;

        // Construir bloque de 8 bytes
        for (int i = 0; i < 4; i++) {
            int idx = b*8 + i;
            v0 = (v0 << 8) | (idx < len ? (uint8_t)msg[idx] : 0);
        }
        for (int i = 0; i < 4; i++) {
            int idx = b*8 + 4 + i;
            v1 = (v1 << 8) | (idx < len ? (uint8_t)msg[idx] : 0);
        }

        block_t plain = {v0, v1};
        print_string("\nBlock "); print_hex(b);
        print_string(" Plain: ");
        print_hex(v0); print_char(' '); print_hex(v1); print_char('\n');

        block_t enc = call_encrypt(plain.v0, plain.v1, key[0], key[1], key[2], key[3]);
        print_string("Block "); print_hex(b);
        print_string(" Encrypt: ");
        print_hex(enc.v0); print_char(' '); print_hex(enc.v1); print_char('\n');

        block_t dec = call_decrypt(enc.v0, enc.v1, key[0], key[1], key[2], key[3]);
        print_string("Block "); print_hex(b);
        print_string(" Decrypt: ");
        print_hex(dec.v0); print_char(' '); print_hex(dec.v1); print_char('\n');

        print_string("ASCII: ");
        print_block_ascii(dec.v0, dec.v1);
        print_char('\n');

        // Guardar en buffer (ignorando padding)
        for (int i = 24; i >= 0; i -= 8) {
            char c = (dec.v0 >> i) & 0xFF;
            if (c != 0) recovered[rec_idx++] = c;
        }
        for (int i = 24; i >= 0; i -= 8) {
            char c = (dec.v1 >> i) & 0xFF;
            if (c != 0) recovered[rec_idx++] = c;
        }
    }

    recovered[rec_idx] = '\0'; // terminar string

    print_string("\nMensaje completo recuperado: ");
    print_string(recovered);
    print_char('\n');
}

// MAIN
int main(void) {
    uint32_t k[4] = {0x12345678, 0x9ABCDEF0, 0xFEDCBA98, 0x76543210};

   
    // PRUEBA 1
    print_string("\nPrueba 1 - Bloque Unico\n");
    const char* mensaje1 = "HOLA1234";
    process_message(mensaje1, k);

    // PRUEBA 2
    print_string("\nPrueba 2 - Multiples Bloques\n");
    const char* mensaje2 = "Mensaje de prueba para TEA";
    process_message(mensaje2, k);

    while (1);
}
