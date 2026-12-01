# Arktos Desktop — agent notes

## Static analysis
SonarLint has no standalone CLI for local scans; the working setup is
clang-tidy from pip (`pip3 install --user --break-system-packages
clang-tidy` — bundles the LLVM binary). Run per file with the compile
database:

    clang-tidy src/<file>.cpp -p build-cmake \
      --checks='clang-analyzer-*,bugprone-*,cert-*' --quiet

(compile_commands.json in build-cmake carries the exact flags —
configure with -DCMAKE_EXPORT_COMPILE_COMMANDS=ON if missing.)

Expected noise on this codebase: ~70% of findings are
`cppcoreguidelines-owning-memory` false positives from Qt's
parent-child ownership idiom, plus `bugprone-signed-bitwise` on
Qt flag arithmetic. 2026-11 scan of the THEM04/05 chrome recipe +
smoke-split files: zero leaks, zero use-after-free, zero real issues.

## Build
cmake is the ONLY build system — qmake was removed entirely.

    cmake -B build-cmake -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_PREFIX_PATH=<qt-prefix>
    cmake --build build-cmake -j2                # everything
    cmake --build build-cmake --target arktos    # browser only

Memory cap: adapt to available memory and never exceed ~2GB of agent-
caused working set.  -j2 is the ceiling when memory is plentiful; use -j1
(and no concurrent browser/test instances) whenever available memory is
tight, because some TUs are ~1GB-class.  Targets: arktos (browser),
arktos-smoketests (smoke harness — ALL smoke modes live there, none in
the browser binary), tst_* (qtest unit suites, ~100, linking arktoslib).
Unit tests require a separate build tree — configure with
`cmake -B build-tests -DARKTOS_UNITTESTS=ON` and never ship that
AUTOTESTS-enabled library configuration.
`tst_settingsdialog` expects the languagemanager fixtures at
`<repo>/utils/languagemanager/.qm/locale`; for a direct build-tests run,
use a temporary `utils -> autotests/utils` symlink and remove it after.
Install: `cmake --install build-cmake` replicates the old qmake
INSTALLS inventory (binary, sandbox launcher, icons, desktop file,
translations, useragents.xml, bundled extensions, gzipped man page).


## main.cpp split — extraction shapes
Phase-2 extractions move inline `--*-smoke` blocks from main() into
smoke.cpp in one of two shapes:
- synchronous run-and-return: `int xSmoke()` zero-param or with
  collaborators; dispatch becomes `if (...) return xSmoke();`
- async arm-and-continue: `void xSmokeSetup(BrowserApplication &app,
  ...)`, reference-capture semantics preserved exactly.
Every move must be verified byte-identical modulo the 4-space dedent
before compiling; compile cycle is ~12 min for main.cpp+smoke.cpp.

## Windows CI pitfalls (1.4.4 release cycle)
- DATADIR/PKGDATADIR compile definitions must stay off Windows: DATADIR
  is an enum name in the SDK's objidl.h and a global string macro of the
  same name breaks every TU including windows.h (error C2059 'string').
- cargo names staticlibs <name>.lib on windows-msvc vs lib<name>.a on
  unix — cmake's artifact probe checks both spellings.
- rust staticlibs on MSVC need advapi32/bcrypt/ntdll/userenv/ws2_32
  linked explicitly; rustc's /defaultlib directives do not propagate
  out of a staticlib (ntdll!NtCreateNamedPipeFile is the canary).
- argon2id.c must stay in the cmake source list (securestore's
  non-rustcore fallback KDF) — qmake had it unconditional in src.pri.

## macOS bundle (cmake)
The bundle needs THREE pieces wired or the app ships the stock plist
and no dock icon: the icns as a target source with
MACOSX_PACKAGE_LOCATION Resources, MACOSX_BUNDLE_ICON_FILE, and
MACOSX_BUNDLE_INFO_PLIST pointing at a configure_file-substituted copy
of BuildProcess/Info_mac.plist (its @ICON@/@EXECUTABLE@ placeholders
were qmake substitutions — cmake does not know them).

## Extension lifecycle notes (1.4.6)
- Duplicate action buttons were fixed by doctoring managed/staged trees
  in place across reloads, preserving the engine-visible path and its
  path-derived extension id.  Regression test: extensionReloadIdentity.
- Startup reconciliation removes duplicate installed copies of identical
  extension trees, preferring the enabled copy or the copy with existing
  local extension data.  Regression test: extensionInstallReconciliation.
  Qt enumerates installs from manifest-bearing install-dir children at
  startup; a missing tree cannot resurrect next launch, and Qt's uninstall
  rejects missing directories, so reconciliation only unloads those rows
  for the current session.
- extensionRuntimeLifecycle is fixed: reload/re-enable refreshes a
  staged tree when the source manifest changed, so version upgrades are
  detected against the current declared manifest rather than a stale
  staged copy.
- Bitwarden fixture tests must run one test per fresh HOME with
  ARKTOS_EXTTEST_DIR pointing at the unpacked fixture.  Sharing a test
  home across Bitwarden tests installs multiple fixture ids into one
  agent world and contaminates messaging/autofill assertions.
- extensionCommands / full-suite rc=139: teardown segfault AFTER the
  test function completes — the known QtWebEngine teardown flake
  family (same as icons-smoke); assertions pass.
