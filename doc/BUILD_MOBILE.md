# Mobile · Tube Jumpers: Expanded 1.0.0

Abra web/index.html no navegador ou gere-o de novo com `python web/documentacao/ferramentas/build-portable-fallback.py`. O APK usa a mesma página em origem HTTPS local atendida pelo próprio WebView.

Instale JDK 17 ou 21, Android SDK API 35 e Build Tools 35.0.0. Em android/, rode `gradlew.bat :app:assembleRelease` no Windows ou `./gradlew :app:assembleRelease` no Linux. Gradle 8.11.1 com SHA-256, Android Gradle Plugin 8.9.3. APK em app/build/outputs/apk/release/. applicationId com.tubejumpers.expanded, primeira versionCode 1, minSdk 26, targetSdk 35. A Activity solicita sensorLandscape e usa os recursos locais. Não inclui biblioteca nativa por ABI.

A assinatura comunitária para instalação lateral usa o arquivo android/signing/community/tubejumpers-community.p12, alias e senha tubejumpers-community. O certificado e SHA-256 estão ao lado. A chave é deliberadamente distribuível, exclusiva deste projeto e pode ser usada por terceiros. Ela não autentica uma autoria exclusiva. Uma futura chave exclusiva diferente pode exigir desinstalação antes de instalar atualização com o mesmo ID. Não use essas credenciais para cadastro em loja. Para chave privada forneça TJ_SIGNING_STORE, TJ_SIGNING_PASSWORD, TJ_SIGNING_ALIAS e TJ_SIGNING_KEY_PASSWORD por ambiente local.

Compare o certificado com `apksigner verify --verbose --print-certs APK`. Configurações de navegadores externos usam perfis diferentes do WebView.
