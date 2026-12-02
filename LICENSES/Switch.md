# Licenses and provenance

The game identity and supplied assets retain the original New Eich Games attribution and any existing owner/distributor rights. The attachments do not establish a new open-source license for the game's assets, audio, font or branding. This package makes no blanket license grant for them. The supplied asset notice is preserved under licenses/Original-asset-notices.md; its historical Planck version claim is superseded by the actual 0.3.29 vendor header.

- Box2D 2.3.1: zlib license; original notice retained. This is a modified double-precision build; see external/BOX2D_COMPATIBILITY.md.
- nlohmann/json 3.11.3: MIT; full license notice remains in external/nlohmann/json.hpp.
- Planck.js 0.3.29: MIT, reference tests only; full vendor header and license retained.
- SDL2 2.30.0: zlib; SDL2_ttf 2.22.0: zlib; ICU 74.2: Unicode/ICU terms; libcurl 8.5.0: curl license. These are system-linked dependencies, not vendored toolchains. Retain their distribution notices when redistributing their binaries.
- Test tools Node.js, Python, Pillow, NumPy, Playwright and Chromium are external tooling and are not included.

Original PNG/WAV/TTF/ICO bytes are preserved. Additional .rgba files are lossless decoded RGBA pixels with two little-endian uint32 dimensions, prepared only to avoid a production PNG decoder dependency. No replacement artwork or generated image is used. Their pixel equality is verified in ASSET_VALIDATION.json.

This is an owner-directed engineering work product. Unresolved original asset redistribution rights remain unresolved; no new transfer of those rights is asserted.

## Standalone numeric compatibility code

`external/jsmath` is modified from V8 13.6.233 numeric functions, originally derived from Sun fdlibm. It is not a JavaScript engine. Retained source copyright/permission notices and `licenses/V8-math-LICENSE.txt` apply. OpenSSL/libcurl are dynamically linked system dependencies, under their respective installed licenses. Original achievement rectangle compositions are source-derived from the supplied owner game.
