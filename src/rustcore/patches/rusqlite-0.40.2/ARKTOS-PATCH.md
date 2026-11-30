# Arktos patch provenance

This is the upstream `rusqlite` 0.40.2 crate with two packaging
changes: both `libsqlite3-sys` requirements in `Cargo.toml` are widened
from the 0.38 line to `0.39.1`, so the bundled SQLite build is 3.54.1
and carries the CVE-2026-119375 fix; and the unused SQLCipher feature
passthroughs are removed so the vulnerable optional `sqlcipher-src`
package is not even present in the patched crate's standalone lockfile.

The override exists because Arti 0.48 still requires rusqlite 0.40.x,
while upstream pairs libsqlite3-sys 0.39.x with rusqlite 0.41. Remove
this patch once the Arti tree can move to rusqlite 0.41 or newer.

Upstream license: MIT (see `LICENSE`).
