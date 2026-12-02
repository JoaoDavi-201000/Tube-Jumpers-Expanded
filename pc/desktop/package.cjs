const { packager } = require('@electron/packager');
const { copyFileSync, mkdirSync, rmSync, writeFileSync } = require('node:fs');
const { join, resolve } = require('node:path');
const platform = process.argv[2];
if (!['win32','linux'].includes(platform)) throw Error('Expected win32 or linux');
const stage = resolve(__dirname,'build-stage');
rmSync(stage,{force:true,recursive:true});
mkdirSync(join(stage,'game'),{recursive:true});
copyFileSync(resolve(__dirname,'../web/index.html'),join(stage,'game/index.html'));
copyFileSync(join(__dirname,'main.cjs'),join(stage,'main.cjs'));
copyFileSync(join(__dirname,'logo.png'),join(stage,'logo.png'));
writeFileSync(join(stage,'package.json'),JSON.stringify({name:'tubejumpers-expanded',author:{},version:'1.0.0',main:'main.cjs'}));
packager({
  dir: stage, name: 'TubeJumpers', executableName: 'TubeJumpers', platform, arch: 'x64',
  electronVersion: require('electron/package.json').version,
  icon: join(__dirname, platform==='win32'?'logo.ico':'logo.png'), asar: true,
  overwrite: true, out: join(__dirname,'dist'), appVersion: '1.0.0', buildVersion: '1.0.0.0',
  win32metadata: { CompanyName: ' ', ProductName: 'Tube Jumpers: Expanded', FileDescription: 'Tube Jumpers: Expanded' }
}).then(paths => console.log(paths.join('\n'))).catch(error => { console.error(error); process.exitCode=1; });
