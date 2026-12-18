#include "vm.h"

VmResult execute(Machine *m, const uint8_t *code, size_t bytes, unsigned budget) {
    size_t pc = 0;
    if (bytes % 4) return VM_PC;
    while (budget--) {
        if (pc >= bytes / 4) return VM_PC;
        const uint8_t *p = code + 4 * pc++;
        unsigned op = p[0], a = p[1], b = p[2] | ((unsigned)p[3] << 8);
        if (op > JMP) return VM_OPCODE;
        if (a >= REGISTERS || (op >= COPY && op <= STORE && b >= REGISTERS))
            return VM_REG;
        uint16_t *r = m->r;
        switch (op) {
        case HALT: return VM_OK;
        case SET:  r[a] = (uint16_t)b; break;
        case COPY: r[a] = r[b]; break;
        case ADD:  r[a] = (uint16_t)(r[a] + r[b]); break;
        case SUB:  r[a] = (uint16_t)(r[a] - r[b]); break;
        case MOD:
            if (!r[b]) return VM_DIV;
            r[a] %= r[b];
            break;
        case XOR: r[a] ^= r[b]; break;
        case EQ:  r[a] = r[a] == r[b]; break;
        case LT:  r[a] = r[a] < r[b]; break;
        case LOAD:
            if (r[b] >= RAM_SIZE) return VM_ADDR;
            r[a] = m->ram[r[b]];
            break;
        case STORE:
            if (r[a] >= RAM_SIZE) return VM_ADDR;
            m->ram[r[a]] = (uint8_t)r[b];
            break;
        case JZ:  if (!r[a]) pc = b; break;
        case JNZ: if (r[a]) pc = b; break;
        case JMP: pc = b; break;
        }
    }
    return VM_LIMIT;
}
