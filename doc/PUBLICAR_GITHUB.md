# Publicação no GitHub

A versão 1.0.0 já está publicada. A distribuição oficial utiliza a [Release 1.0.0](https://github.com/JoaoDavi-201000/Tube-Jumpers-Expanded/releases/tag/1.0.0) para os quatro pacotes de aplicação (Windows, Linux, Android e Nintendo Switch) e os três ZIPs de código-fonte por plataforma.

## Conteúdo incorporado à branch main

- O conteúdo do arquivo original `TubeJumpers_Expanded_1.0.0_GitHub_Source.zip` está incorporado à raiz do repositório, incluindo `pc/`, `mobile/`, `switch/`, `artwork/` e `LICENSES/`.
- O conteúdo do arquivo original `TubeJumpers_Expanded_1.0.0_Documentacao.zip` está incorporado à pasta [`doc/`](./), incluindo guias de build, relatório e evidências.
- A ausência desses dois ZIPs entre os anexos da Release é intencional: seus conteúdos são disponibilizados diretamente no repositório. O README e a documentação atual podem conter revisões posteriores aos arquivos originais.
- O manifesto [`SHA256SUMS.txt`](../SHA256SUMS.txt) permanece na raiz e registra os hashes dos nove ZIPs originais, não os hashes dos arquivos extraídos ou do ZIP gerado pelo GitHub.

## Manutenção futura

Preserve a organização da branch `main`, os avisos de licenciamento e a distinção entre os pacotes de distribuição e os arquivos de fonte. Revise os direitos de código próprio separadamente dos direitos sobre arte, áudio, fontes e demais assets. A chave PKCS#12 comunitária fornecida no Mobile Source e no GitHub Source é deliberadamente compartilhável; não inclua outras credenciais. Não é necessário anexar cópias redundantes dos arquivos GitHub Source e Documentacao à Release 1.0.0.
