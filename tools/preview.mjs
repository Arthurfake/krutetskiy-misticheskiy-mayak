// Save the actual framebuffer produced by the compiled WASM core.
import { readFileSync, writeFileSync } from 'node:fs';
import { deflateSync } from 'node:zlib';
const {instance} = await WebAssembly.instantiate(readFileSync('build/krutetskiy-misticheskiy-mayak.wasm'));
const api = instance.exports;
const level = Number(process.argv[2] ?? 0);
if (!api.begin(level)) throw Error('Invalid level');
const width=384, height=240, scale=3;
const p = new Uint32Array(api.memory.buffer,api.frame(6),width*height);
const u32 = n => {const b=Buffer.alloc(4);b.writeUInt32BE(n>>>0);return b;};
function chunk(type, payload) {
  const b=Buffer.concat([Buffer.from(type),payload]);
  let crc=-1;
  for (const byte of b) {
    crc ^= byte;
    for(let i=0;i<8;i++) crc=(crc>>>1)^((crc&1)?0xedb88320:0);
  }
  return Buffer.concat([u32(payload.length),b,u32(~crc)]);
}
const pixels=Buffer.alloc((width*scale*3+1)*height*scale);
let offset=0;
for (let y=0;y<height*scale;y++) {
  ++offset;
  for (let x=0;x<width*scale;x++) {
    const c=p[Math.floor(y/scale)*width+Math.floor(x/scale)];
    pixels[offset++]=c>>16; pixels[offset++]=c>>8; pixels[offset++]=c;
  }
}
writeFileSync(process.argv[3] || 'docs/board.png',Buffer.concat([
  Buffer.from('89504e470d0a1a0a','hex'),
  chunk('IHDR',Buffer.concat([u32(width*scale),u32(height*scale),Buffer.from([8,2,0,0,0])])),
  chunk('IDAT',deflateSync(pixels)),chunk('IEND',Buffer.alloc(0))
]));
