#ifndef BEACON_VM_H
#define BEACON_VM_H

#include <stdint.h>
#include <stddef.h>

enum { REGISTERS = 16, RAM_SIZE = 128 };
typedef struct {
    uint16_t r[REGISTERS];
    uint8_t ram[RAM_SIZE];
} Machine;

/* Each instruction is opcode, register, operand low byte, high byte.
   Labels address instructions, not bytes. No native struct serialization. */
enum Opcode {
    HALT, SET, COPY, ADD, SUB, MOD, XOR, EQ, LT, LOAD, STORE, JZ, JNZ, JMP
};

typedef enum { VM_OK, VM_LIMIT, VM_PC, VM_OPCODE, VM_REG, VM_ADDR, VM_DIV } VmResult;
VmResult execute(Machine *m, const uint8_t *code, size_t bytes, unsigned budget);

#endif
