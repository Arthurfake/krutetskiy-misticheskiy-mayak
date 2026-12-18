# r0 input, r1 position, r2 tide, r3 gems left, r4 turns, r5 win, r6 report, r7 total.
# r8 destination, r9 tile, r10 predicate, r11 operand, r12 one, r13 width.
const WIDTH 11
const CELLS 77
const SEA 126
const START 83
const FLOOR 46
const GEM 42
const BLUE 65
const RED 66
const CRACK 33
const EXIT 69
const UP 1
const RIGHT 2
const DOWN 3
const LEFT 4
const WAIT 5

set r12 1
set r13 WIDTH
jnz r0 turn

# Boot: find the landing site and count all crystals.
set r8 0
scan:
    load r9 r8
    copy r10 r9
    set r11 START
    eq r10 r11
    jz r10 count
    copy r1 r8
    set r11 FLOOR
    store r8 r11
count:
    set r11 GEM
    eq r9 r11
    add r3 r9
    add r8 r12
    copy r10 r8
    set r11 CELLS
    lt r10 r11
    jnz r10 scan
    copy r7 r3
    halt

turn:
    jnz r5 done
    set r6 1
    copy r8 r1
    copy r10 r0
    set r11 WAIT
    eq r10 r11
    jnz r10 wait
    copy r10 r0
    set r11 UP
    eq r10 r11
    jnz r10 north
    copy r10 r0
    set r11 DOWN
    eq r10 r11
    jnz r10 south
    copy r10 r1
    mod r10 r13
    copy r9 r0
    set r11 LEFT
    eq r9 r11
    jnz r9 west
    add r10 r12
    eq r10 r13
    jnz r10 done
    add r8 r12
    jmp check
west:
    jz r10 done
    sub r8 r12
    jmp check
north:
    sub r8 r13
    jmp check
south:
    add r8 r13
check:
    # Underflow wraps to a high unsigned address, also rejected here.
    copy r10 r8
    set r11 CELLS
    lt r10 r11
    jz r10 done
    load r9 r8
    copy r10 r9
    set r11 SEA
    eq r10 r11
    jnz r10 done
    set r6 2
    copy r10 r9
    set r11 BLUE
    eq r10 r11
    jz r10 red_gate
    jnz r2 done
red_gate:
    copy r10 r9
    set r11 RED
    eq r10 r11
    jz r10 beacon
    jz r2 done
beacon:
    copy r10 r9
    set r11 EXIT
    eq r10 r11
    jz r10 pickup
    set r6 3
    jnz r3 done
    set r5 1
pickup:
    set r11 GEM
    eq r9 r11
    jz r9 depart
    sub r3 r12
    set r11 FLOOR
    store r8 r11
depart:
    load r9 r1
    set r11 CRACK
    eq r9 r11
    jz r9 arrive
    set r11 SEA
    store r1 r11
arrive:
    copy r1 r8
    jmp tick
wait:
    # Only a solid quay can hold the drone in place.
    load r9 r1
    set r11 FLOOR
    eq r9 r11
    set r6 4
    jz r9 done
tick:
    set r6 0
    xor r2 r12
    copy r10 r4
    set r11 65535
    eq r10 r11
    jnz r10 done
    add r4 r12
done:
    halt
