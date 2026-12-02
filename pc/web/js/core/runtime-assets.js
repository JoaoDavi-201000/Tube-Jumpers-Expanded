// The portable builder embeds the original bytes; modular web keeps relative paths.
export function assetURL(path) { return globalThis.__TJ_ASSETS?.[path] || path; }
