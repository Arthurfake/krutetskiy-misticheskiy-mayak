#include "vm.h"
#include <stdio.h>
#include <stdlib.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "failure at %d: %s\n", __LINE__, #x); return 1; } } while (0)
#define RUN(code) execute(&m, code, sizeof(code), 32)

int main(void) {
    Machine m = {0};
    const uint8_t sample[] = {
        SET,0,0x34,0x12, SET,1,1,0, SET,2,255,255, ADD,2,1,0,
        JNZ,2,99,0, STORE,1,0,0, LOAD,3,1,0, HALT,0,0,0
    };
    CHECK(RUN(sample) == VM_OK);
    CHECK(m.r[0] == 0x1234 && m.r[2] == 0 && m.r[3] == 0x34);
    const uint8_t loop[] = {JMP,0,0,0}, badpc[] = {JMP,0,4,0};
    const uint8_t reg[] = {ADD,0,16,0}, bad[] = {254,0,0,0};
    const uint8_t load[] = {LOAD,0,0,0}, store[] = {STORE,0,0,0};
    const uint8_t mod[] = {MOD,0,2,0};
    CHECK(RUN(loop) == VM_LIMIT);
    CHECK(RUN(badpc) == VM_PC);
    CHECK(execute(&m, loop, 3, 10) == VM_PC);
    CHECK(RUN(reg) == VM_REG && RUN(bad) == VM_OPCODE);
    CHECK(RUN(load) == VM_ADDR && RUN(store) == VM_ADDR);
    CHECK(RUN(mod) == VM_DIV);
    puts("VM: arithmetic, endian order and traps OK");
    return 0;
}
