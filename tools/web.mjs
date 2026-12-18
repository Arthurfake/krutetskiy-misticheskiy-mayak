import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { execFileSync } from 'node:child_process';
mkdirSync('build', {recursive:true});
execFileSync(process.env.ZIG || 'zig', [
  'cc','-target','wasm32-freestanding','-std=c99','-Wall','-Wextra','-Werror',
  '-Oz','-fno-builtin','-nostdlib','-Wl,--no-entry','-Wl,--export-memory',
  '-Isrc','src/vm.c','src/game.c','src/levels.c','src/draw.c','platform/wasm.c',
  '-o','build/krutetskiy-misticheskiy-mayak.wasm'
], {stdio:'inherit'});
const data = readFileSync('build/krutetskiy-misticheskiy-mayak.wasm');
const mod = new WebAssembly.Module(data);
if (WebAssembly.Module.imports(mod).length) throw new Error('Unexpected host dependency');
const html = readFileSync('web/index.html','utf8');
if (!html.includes('__CARTRIDGE__')) throw new Error('Missing ROM placeholder');
writeFileSync('build/krutetskiy-misticheskiy-mayak.html',html.replace('__CARTRIDGE__',data.toString('base64')));
console.log('Offline HTML ready. WASM bytes:',data.length);
