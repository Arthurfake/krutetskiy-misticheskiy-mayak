// Cross-compile the same C sources using Zig's C driver. No npm dependencies.
import { execFileSync } from 'node:child_process';
import { mkdirSync } from 'node:fs';
const zig = process.env.ZIG || 'zig';
const core = ['src/vm.c','src/game.c','src/levels.c'];
const flags = ['-std=c99','-Wall','-Wextra','-Werror','-O2','-s','-Isrc'];
const run = (tool,args) => execFileSync(tool,args,{stdio:'inherit'});
mkdirSync('build',{recursive:true});
run(process.execPath,['tools/assemble.mjs','--check']);
run(process.execPath,['tests/assembler_test.mjs']);
for (const arch of ['x86_64','x86']) {
  const target=arch+'-windows-gnu';
  run(zig,['cc','-target',target,...flags,'platform/windows.c',...core,'src/draw.c',
    '-Wl,--subsystem,windows','-lgdi32','-luser32','-o','build/krutetskiy-misticheskiy-mayak-'+arch+'.exe']);
  if (process.platform==='win32' && (process.arch==='x64' || arch==='x86')) {
    for (const test of ['vm','game']) {
      const out='build/'+test+'-'+arch+'.exe';
      run(zig,['cc','-target',target,...flags,'tests/'+test+'_test.c',
        ...(test==='vm'?['src/vm.c']:core),'-o',out]);
      run(out,[]);
    }
  }
}
for (const target of ['x86_64-linux-musl','arm-linux-musleabihf']) {
  run(zig,['cc','-target',target,'-static',...flags,'platform/terminal.c',...core,
    '-o','build/krutetskiy-misticheskiy-mayak-'+target]);
}
run(process.execPath,['tools/web.mjs']);
run(process.execPath,['tests/web_test.mjs']);
