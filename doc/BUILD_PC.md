# PC · Tube Jumpers: Expanded 1.0.0

Abra web/index.html diretamente para uso no navegador. A fonte modular está em web/js e web/css. Reconstrua a página com Python 3 e `python web/documentacao/ferramentas/build-portable-fallback.py`. O script também regenera a cópia para publicação web. A build com esbuild continua disponível no package.json de web/documentacao/ferramentas.

Com Node.js 22 ou superior, em desktop/ execute `npm ci` e `npm run build:windows` no Windows. Para Linux, `npm run build:linux`. Electron 42.11.18 e @electron/packager 19.0.2 estão fixados. O jogo usa origem local estável tj://game e guarda dados no perfil TubeJumpersExpanded. O HTML aberto em outro navegador pode ter um perfil diferente. O EXE inclui o ícone em recurso PE, e a janela usa a arte oficial e a barra nativa do sistema. Windows usa a pasta portátil completa.
