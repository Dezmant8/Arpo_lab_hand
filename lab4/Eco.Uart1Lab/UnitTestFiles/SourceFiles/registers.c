/* Offsets and expected flag bits come from section 13.4 of the supplied manual.
 * This host test supplies register words for states hard to force over QEMU stdio. */
#include <stdio.h>
#include "Pl011.h"

static unsigned int checks;
static unsigned int failures;

static void Expect(int condition, const char* description) {
    ++checks;
    if (!condition) {
        ++failures;
        printf("FAIL %s\n", description);
    }
}

int main(void) {
    uint32_t registers[18] = {0};
    uint8_t value = 0xa5;
    unsigned int errorBit;

    Expect(Pl011Configure(registers, 3000000, 115200) == 0, "valid configuration");
    Expect(registers[9] == 1 && registers[10] == 40, "3 MHz divisor");
    Expect(registers[11] == 0x70 && registers[12] == 0x301, "8N1, FIFO, TX and RX enabled");
    Expect(Pl011Configure(registers, 48000000, 115200) == 0 &&
        registers[9] == 26 && registers[10] == 3, "48 MHz divisor");
    Expect(Pl011Configure(registers, 3199, 100) == 0 &&
        registers[9] == 2 && registers[10] == 0, "fraction rounds up to next integer");
    Expect(Pl011Configure(registers, 16, 1) == 0 && registers[9] == 1, "minimum divisor");
    Expect(Pl011Configure(registers, 1048560, 1) == 0 &&
        registers[9] == 65535 && registers[10] == 0, "maximum divisor");
    Expect(Pl011Configure(registers, 1048561, 1) == ERR_ECO_INVALIDARG, "divisor above maximum");
    Expect(Pl011Configure(registers, 1599, 100) == ERR_ECO_INVALIDARG, "divisor below minimum");
    Expect(Pl011Configure(registers, 3000000, 0) == ERR_ECO_INVALIDARG, "zero baud");
    Expect(registers[9] == 65535 && registers[12] == 0x301, "invalid request preserves configuration");
    registers[0] = 0x8c;
    registers[6] = 0x20;
    Expect(Pl011TryWrite(registers, 0xff) == ECO_UART_AGAIN && registers[0] == 0x8c, "full TX");
    registers[6] = 0x10;
    Expect(Pl011TryRead(registers, &value) == ECO_UART_AGAIN && value == 0xa5, "empty RX");
    Expect(Pl011TryWrite(registers, 0xff) == 0 && registers[0] == 0xff, "writable TX");
    registers[6] = 0;
    Expect(Pl011TryRead(registers, &value) == 0 && value == 0xff, "read high byte");
    for (errorBit = 8; errorBit <= 11; ++errorBit) {
        registers[0] = (1u << errorBit) | 0x42u;
        registers[1] = 0xf;
        Expect(Pl011TryRead(registers, &value) == ERR_ECO_FAIL &&
            value == 0xff && registers[1] == 0, "RX error clears latch and preserves output");
    }
    printf("Register checks: %u, failures: %u\n", checks, failures);
    return failures != 0;
}
