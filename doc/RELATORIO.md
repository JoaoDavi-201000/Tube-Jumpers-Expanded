# Tube Jumpers: Expanded 1.0.0

Os três originais conservaram seus hashes e passaram no teste de CRC. A versão Switch parte do pacote Beta informado, PC e Mobile partem de seus próprios ZIPs. A sessão de nuvem não conseguiu abrir diretamente os anexos, então as três cópias dos ZIPs foram recuperadas dos Downloads do proprietário e comparadas com os hashes das entregas anteriores. O PNG RGBA oficial de 1254 × 1254 e o ICO de 256 × 256 foram recuperados do diretório de arte do pacote PC. O PNG é byte a byte igual ao PNG já presente no Switch.

## Identidade e distribuição

A grafia Tube Jumpers: Expanded foi preservada nos campos de exibição. Nomes técnicos do sistema de arquivos usam TubeJumpers. Versão pública 1.0.0. Os HTMLs PC e Mobile foram regenerados pela ferramenta Python original em cada árvore e mantêm fonte modular, templates e ferramentas. A remoção de LunarX incluiu botão, callbacks, link, foco, estado e os estilos exclusivos. Modos, regras, física, saves, perfis e licenças originais foram preservados. No Switch a textura e o desenho da marca de beta foram retirados. O novo NACP contém o nome, a versão e autor vazio.

## Validação

| Alvo | Resultado |
|---|---|
| HTML PC e Mobile | PASS em Microsoft Edge no Windows via file:// com rede bloqueada no contexto de teste, incluindo título, versão e configuração sem botão de estúdio. Node 22.22.0 executou 67 testes locais por edição, sem falhas. As páginas entregues são autossuficientes. |
| Windows | PASS em Windows real com Electron 42.11.18 e @electron/packager 19.0.2. PE x64, ícone de recurso, propriedades e barra nativa sem menu genérico conferidos. Executado de cópia com espaços e caracteres Unicode. Menu, modos locais, partida por teclado, configuração em pausa e volume após fechar e reabrir passaram. Artefato da release comparado à cópia testada. Sem Authenticode. |
| Android | PASS em emulador Android 15 API 35 x86_64/WHPX, iniciado em paisagem e em modo avião. Testados menus, volume após forçar encerramento e reabrir, partida por toque e retorno de segundo plano. APK foi instalado e atualizado com a mesma chave. apksigner v2 passou e corresponde ao certificado público entregue. Manifesto verificado com aapt2, categoria game, paisagem sensorLandscape, sem INTERNET e sem debuggable. O telefone físico, o áudio audível e os múltiplos toques simultâneos não foram avaliados na sessão original de build. Posteriormente, o proprietário testou a versão 1.0.0 em um dispositivo Android físico, relatou funcionamento satisfatório e aprovou a plataforma. |
| Switch | PASS build Release AArch64 e verificações NRO/NACP/ASET. JPEG baseline RGB 256 × 256 incorporado, 76 recursos RomFS iguais à fonte. A sessão original de build não incluiu testes no console físico. Posteriormente, o proprietário testou a versão 1.0.0 em um Nintendo Switch físico, relatou funcionamento satisfatório e aprovou a plataforma. |
| Linux | PASS Ubuntu 26.04 x86-64 sob WSLg com renderização gráfica. Os mesmos fluxos do teste Windows, incluindo início de partida e persistência, passaram na execução Linux. Pacote com launcher e bibliotecas NSS/NSPR/ALSA da distribuição de referência. Compatibilidade em outras distribuições não medida. |
| Fonte GitHub | PASS árvore com três fontes, wrappers, arquivos necessários e maior arquivo descompactado abaixo de 25 MiB. Gradle wrapper, certificado e chave comunitária são insumos deliberados. NACP regenerável incluído como fixture. Nenhum EXE, APK, NRO, ZIP, segredo do proprietário ou cache de compilação. |

Verificação de dependências na prática: Windows usa Electron incluindo seu runtime e executa sem Node instalado. O Android usa Android System WebView do dispositivo. O Switch usa SDL2, SDL2_ttf, libnx, Box2D e ICU conforme os comandos de build. Todos os recursos necessários ao jogo são locais.

### Validação complementar em hardware físico

| Teste | Resultado atual | Evidência |
|---|---|---|
| Teste final em Switch físico | **APROVADO** | Teste realizado e aprovado pelo proprietário na versão 1.0.0. |
| Teste em Android físico | **APROVADO** | Teste realizado e aprovado pelo proprietário na versão 1.0.0. |

Os resultados acima registram a confirmação posterior do proprietário, sem alterar os resultados automatizados da sessão de build. Não foram fornecidos modelos dos aparelhos, medições de FPS nem uma lista individual de casos testados; a aprovação refere-se ao funcionamento relatado nos dois ambientes físicos.

## Assinatura e direitos

A chave Android comunitária é compartilhável, exclusiva deste projeto e reproduzível em ambos os ZIPs de fonte que a incluem. Ela autentica a compatibilidade de assinatura do pacote, mas qualquer pessoa com o arquivo pode assinar atualizações. Quem pretender usar assinatura exclusiva ou cadastrar o jogo em uma loja deve decidir a estratégia de atualização antes de distribuir amplamente este APK. O certificado e sua impressão SHA-256 encontram-se em signing/community. No Windows a assinatura Authenticode não foi aplicada.

Os avisos de New Eich Games e das bibliotecas foram preservados. Os pacotes não estabelecem permissão nova para redistribuir assets de terceiros. A publicação pública e a revisão dos direitos pertencem ao proprietário.

No host Ubuntu, Switch CTest 6/6, 24/24 cenários físicos exatos, 79 verificações de interface e 31 conquistas iguais à referência. Foram executados nesta rodada. Os resultados do host não simulam o hardware do Switch.
