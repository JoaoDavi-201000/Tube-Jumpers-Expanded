# Source and asset licenses

The game assets, audio, font and original game identity are supplied project material; the reconstruction retains original New Eich Games attribution. The input bundle does not establish a new license transfer for those assets, so this release does not assert an additional open-source license for them.

Planck0.3.31 is locally vendored from its npm distribution. Its unmodified unminified JavaScript and MIT license are under `vendor/planck.js` and `vendor/PLANCK_LICENSE.txt`. Official upstream: https://github.com/piqnt/planck.js . First-party game logic is separate from that solver. No CDN library, AI artwork or stock media is included.

## Expanded additions

Supabase SDK and all bundled dependency license texts: `vendor/SUPABASE_THIRD_PARTY_NOTICES.txt`. Optional build/test tools are pinned in `devtools/`; their source licenses remain in the corresponding npm packages. No original asset ownership or license is changed by this release.

## Persistent authority

The added server dependency ws 8.22.0 is distributed under MIT; its notice is preserved in `authority/LICENSE_WS.txt`. The server package is private and makes no new license grant for the game or supplied assets.
