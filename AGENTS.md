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
