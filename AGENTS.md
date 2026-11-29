# Arktos Desktop — agent notes

## Static analysis
SonarLint has no standalone CLI for local scans; the working setup is
clang-tidy from pip (`pip3 install --user --break-system-packages
clang-tidy` — bundles the LLVM binary). Run per file with the exact
qmake compile flags (copy them from a verbose build log):

    clang-tidy src/<file>.cpp \
      --checks='clang-analyzer-*,bugprone-*,cert-*' --quiet -- <flags>

Expected noise on this codebase: ~70% of findings are
`cppcoreguidelines-owning-memory` false positives from Qt's
parent-child ownership idiom, plus `bugprone-signed-bitwise` on
Qt flag arithmetic. 2026-11 scan of the THEM04/05 chrome recipe +
smoke-split files: zero leaks, zero use-after-free, zero real issues.

## Build
qmake-based. `cd src && make -j$(nproc)`. main.cpp is ~20k lines —
full-TU recompiles are slow; smoke harnesses live in smoke.cpp
(split phase 1) precisely to isolate that cost.

## CMake (parallel build system — migration in progress)
qmake is canonical; CMakeLists.txt is the Linux-leg proof (step 1+2).
Build: `~/.local/bin/cmake -B build-cmake -S .
-DCMAKE_PREFIX_PATH=/home/szefi/Qt/6.12.0/gcc_64 -DCMAKE_BUILD_TYPE=Release`
then `~/.local/bin/cmake --build build-cmake -j2`.  Memory cap: -j2
(main.cpp/smoke.cpp are ~1GB-class TUs).  Not yet ported: install
rules, translations, mac bundle data, windows manifest, servo.

## main.cpp split — extraction shapes
Phase-2 extractions move inline `--*-smoke` blocks from main() into
smoke.cpp in one of two shapes:
- synchronous run-and-return: `int xSmoke()` zero-param or with
  collaborators; dispatch becomes `if (...) return xSmoke();`
- async arm-and-continue: `void xSmokeSetup(BrowserApplication &app,
  ...)`, reference-capture semantics preserved exactly.
Every move must be verified byte-identical modulo the 4-space dedent
before compiling; compile cycle is ~12 min for main.cpp+smoke.cpp.
