# Switch · Tube Jumpers: Expanded 1.0.0

Toolchain de referência: devkitA64 GCC 16.1.0, libnx 4.12.0, ambos oficiais do devkitPro. Bibliotecas Switch: SDL2 2.28.5, SDL2_ttf 2.22.0, freetype, harfbuzz, libpng, zlib, bzip2, mesa/drm. Instale os pacotes oficiais switch-dev, switch-sdl2 e switch-sdl2_ttf com as dependências. Configure DEVKITPRO. Box2D e os dados do jogo estão incluídos.

Baixe icu4c-76_1-src.tgz da release release-76-1 em https://github.com/unicode-org/icu/releases/tag/release-76-1, verifique o SHA-256 fornecido em ICU_SHA256.txt e execute, a partir da raiz deste projeto, `sh platform/switch/build_icu.sh /caminho/icu4c-76_1-src.tgz /caminho/icu-switch`. Configure TJ_SWITCH_ICU para /caminho/icu-switch/install. Execute `sh platform/switch/build_game.sh build-switch`. CMake usa compilação Release e ferramentas oficiais nacptool e elf2nro. O arquivo final é build-switch/TubeJumpers.nro. Use `python3 tools/verify_switch_romfs.py build-switch/TubeJumpers.nro` para conferir os recursos.

Para jogar, copie TubeJumpers.nro para /switch/ do cartão SD e abra no Homebrew Menu. Preserve o diretório de saves do jogo. A versão 1.0.0 incorpora o JPEG de 256 × 256 derivado do PNG oficial no ASET. O nome preserva os dois-pontos e a autoria NACP é vazia.
