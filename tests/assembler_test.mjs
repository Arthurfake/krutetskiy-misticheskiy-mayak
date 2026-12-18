import assert from 'node:assert/strict';
import { assemble } from '../tools/assemble.mjs';
assert.deepEqual(assemble('jmp end\nset r0 4660\nend:\nhalt'),
  [13,0,2,0,1,0,52,18,0,0,0,0]);
for(const bad of ['jmp missing','copy r20 r0','set r1 65536','bad','a:\na:','add r0'])
  assert.throws(()=>assemble(bad));
console.log('Assembler: forward label, endian order and diagnostics OK');
