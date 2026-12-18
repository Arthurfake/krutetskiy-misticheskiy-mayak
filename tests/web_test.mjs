import { readFileSync } from 'node:fs';
import { strict as assert } from 'node:assert';
import { Script } from 'node:vm';
const pages=process.argv.includes('--pages');
const html=readFileSync(pages?'docs/index.html':'build/phase-beacon.html','utf8');
if (pages) {
  // Check the actual GitHub Pages entry point, even when no Zig toolchain is installed.
  const readme=readFileSync('README.md','utf8');
  const [owner,repo]=(process.env.GITHUB_REPOSITORY||'Arthurfake/krutetskiy-misticheskiy-mayak').split('/');
  const url='https://'+owner.toLowerCase()+'.github.io/'+repo+'/';
  const links=[...readme.matchAll(/\]\((https:\/\/[^/]+\.github\.io\/[^)]*)\)/g)].map(m=>m[1]);
  assert.ok(links.length>0 && links.every(link=>link===url),'README must link to '+url);
  assert.ok(readme.includes('[**Играть в браузере**]('+url+')'),'Missing play button');
}
new Script(html.match(/<script>([\s\S]+)<\/script>/)[1]);
const blob=Buffer.from(html.match(/atob\('([A-Za-z0-9+/=]+)'\)/)[1],'base64');
if (!pages) assert.deepEqual(blob,readFileSync('build/phase.wasm'));
const {instance}=await WebAssembly.instantiate(blob);
const game=instance.exports;
const routes=[...readFileSync('tests/game_test.c','utf8').matchAll(/"([URDLW]{2,})",/g)].map(m=>m[1]);
assert.equal(game.count(),routes.length);
assert.equal(game.begin(game.count()),0);
assert.equal(game.begin(0),1);
assert.equal(game.pointer(64,146),5);
assert.equal(game.pointer(96,146),2);
assert.equal(game.pointer(0,0),0);
for(const [i,path] of routes.entries()){
  assert.equal(game.begin(i),1);
  const buffer=new Uint32Array(game.memory.buffer,game.frame(i),384*240);
  assert.ok(new Set(buffer).size>100);
  const origin=game.readPort(1);
  for (const key of path) assert.equal(game.input(' URDLW'.indexOf(key)),0);
  assert.equal(game.readPort(5),1);
  assert.equal(game.readPort(4),path.length);
  assert.equal(game.depth(),path.length);
  while (game.rewindTurn()) {}
  assert.equal(game.readPort(1),origin);
  assert.equal(game.readPort(4),0);
}
console.log('Standalone HTML: valid script, embedded WASM, pointer input, pixels and ten replays OK');
