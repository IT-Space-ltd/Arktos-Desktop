# Smoke-harness migration — continuation runbook

## State of the branch (wip/smoke-harness-migration)

DONE:
- CMakeLists.txt: arktoslib static lib + arktos binary + arktos-smoketests
  harness binary wired (compiles were green at the lib level before the
  main.cpp surgery).
- autotests/smoke/harness_main.cpp: bootstrap replicating the smoke spine
  (store redirect, fingerprint env, chromium flags) + dispatch for the
  first four migrated modes.
- autotests/smoke/smoke_impl.cpp: iconsSmoke + 3x profileWipe harnesses,
  byte-identical.
- main.cpp: 19,948 -> 16,813 lines.  All 21 well-formed inline smoke
  blocks REMOVED (their transformed bodies are staged in
  /tmp/migration2.json ON THE MACHINE WHERE THE WORK HAPPENED — if lost,
  they are recoverable from master^ history verbatim).
- 14 thin dispatches into smoke.cpp functions removed.

NOT DONE / the remaining critical path:
1. The extracted block bodies are NOT YET in the harness.  The staging
   JSON has them with correct signatures (same-named parameters so
   bodies are verbatim).  Append them to autotests/smoke/smoke_impl.cpp,
   declare in harness_smoke.h, wire harness_main.cpp dispatch.
2. main.cpp still contains the smoke PRE-SCAN infrastructure (~lines
   255-360+): telemetrySmoke/tlsSmoke/webrtcSmoke/downloadSmoke flag
   detection, smokeRun gating, the store-redirect bootstrap section,
   plus other non-"-smoke"-suffixed test modes (vault-smoke-dirty-seed,
   engine-list etc).  These intertwine with settings writes that happen
   before application construction.  Each flag's consumers must move
   with it into the harness.  smoke.h include must go.
3. smoke.cpp/smoke.h themselves: ALL content moves into the harness
   (harnesses + utilities like telemetryWait/smokePollUntil/
   adblockDecisionKind/rendererProcessCount/sandboxProbe).  The
   utilities are used by the extracted inline blocks, so they must be
   co-resident in the harness.
4. The 14,606-line --reader-smoke brace artifact: the block at old
   main.cpp line ~5500 never balanced for the naive counter — almost
   certainly braces inside string literals.  Needs a string-aware
   extraction or manual cut.  It contains the giant otr/extension
   blocks nested or following.
5. Harness bootstrap must construct the full collaborator set the same
   way main() did (profile, cookieJar, networkAccessManager, QMainWindow
   stub, WebView, downloadManager) BEFORE dispatching arm-shaped modes,
   then application.exec().  Ordering constraint: modes armed in their
   original main() relative order.
6. qmake mirror + .github/workflows/smoke.yml rewiring: CI must build
   and invoke arktos-smoketests instead of ./arktos for smoke modes.
   Until then the smoke CI workflow is expected RED on this branch.
7. Compile-verify cycle (~30 min at -j2 for the lib rebuild), then
   mode-by-mode runtime verification comparing PASS lines against
   master.

## Shapes reference (in AGENTS.md)
- int xSmoke(...) synchronous return-shaped, void xSmoke(...) arm-shaped
- parameters named identically to main()'s locals so bodies stay verbatim

Generated with [Devin](https://devin.ai)


## Update — migration session 2 state

DONE beyond the first push:
- All 21 extracted blocks now live in autotests/smoke/smoke_impl.cpp in
  a UNIFORM shape: int xSmoke(BrowserApplication &application, ...)
  with application prepended everywhere; arm-shaped bodies end in
  `return application.exec()` (semantically identical — that is what
  main() eventually ran after arming); early error returns preserved.
- harness_main.cpp: full bootstrap spine (store redirect, fingerprint
  env, chromium flags, BrowserApplication, profile/cookieJar/NAM/
  downloadManager, stub QMainWindow+WebView, untrusted-url guard,
  loadUrl trigger) + dispatch for all 25 migrated modes.
- CMake: qt_wrap_ui into the shared binary dir (autogen include dirs
  are target-private — consumers could not see ui_*.h), ALL 16 .ui
  files wired (not just the 7 in src.pri FORMS).
- arktoslib builds green.  smoke.cpp stays in the lib TRANSITIONALLY
  so main.cpp keeps linking (vaultSmoke/xsLeakSmoke/browserAuditSmoke
  dispatches + the pre-scan modes still reference it).

REMAINING compile errors in smoke_impl.cpp (as of last build):
- httpOnlyProxyPort and the startHttpOnlyProxy() pre-scan machinery:
  the httpsonly smoke depends on a loopback proxy main() spins up in
  its pre-scan section plus ProfileSettings preconfiguration — this is
  the pre-scan migration proper.  startHttpOnlyProxy (static in
  main.cpp) and the settings seeding must move into the harness
  bootstrap (conditionally on the mode).
- POSSIBLY a small number of additional missing includes or
  not-in-KNOWN main() locals of the same kind — iterate compile cycles.

THEN:
- runtime-verify the 25 modes against master's PASS lines
- migrate remaining pre-scan modes (tls/webrtc/download/vault family)
- dissolve smoke.cpp/h fully into the harness, drop from lib
- the reader-smoke brace artifact + giant otr/extension blocks
- qmake mirror + CI rewiring


## Update — migration session 3 state

COMPILE GREEN: both arktos and arktos-smoketests link (cmake).
VERIFIED PASSING on the harness: --adblock-rust-smoke (rc=0) — the
first migrated mode proven end-to-end in the new architecture.

BOOTSTRAP FIDELITY GAPS FOUND (the mode-by-mode work remaining):
1. Scheme registration must precede the application object —
   SchemeAccessHandler/AdBlockSchemeAccessHandler/AdBlockResourceHandler
   registerUrlScheme() — REPLICATED in harness_main.
2. ProfileMenuActions::applyPendingProfileWipe() boot step replicated —
   but --profile-wipe-smoke still FAILs "marker consumed by the boot
   wipe": investigate whether main()'s call at old line ~557 has a
   condition or ordering subtlety (it must run after store redirect,
   before application — as injected).  Child process IS the harness
   binary via applicationFilePath — check argv propagation.
3. --icons-smoke FAILs 14: coverage checks PASS but name-count /
   nav-weight / onDark-light fail — likely icon-theme initialization
   that BrowserApplication or main() performs differently (theme
   detection?  settings defaults?).  Diff harness vs browser binary
   environment.  NOTE: icons-smoke passed in the browser binary on
   master under identical xvfb — so it IS a bootstrap fidelity issue,
   not environmental.
4. startHttpOnlyProxy pre-scan replicated for httpsonly — untested.

ALSO discovered: additional smoke modes use `args.indexOf("--x") != -1`
dispatch shape (e.g. --adblock-list-smoke ~line 1973) and share
mutable state with already-extracted blocks (adblockSmokeStage is
file-hoisted into adblockSmoke — correct because one mode per process
and the frame lives through exec()).  These indexOf modes were NOT in
the original inventory — main.cpp smoke mass is larger than mapped.


## Update — migration session 4 state

VERIFIED PASSING on arktos-smoketests (xvfb, isolated store):
icons-smoke, profile-wipe-smoke (17/17), adblock-rust-smoke,
cookie-smoke, history-smoke.

ROOT CAUSES FIXED this session:
- Qt static-library resource trap: qrc registration objects are dropped
  by the linker in a static lib — resources now compile into BOTH
  executables directly (this also affected the browser binary's icons).
- Path identity: harness argv[0] differs from production — org/app
  names must be set BEFORE any store logic, exactly as main() does,
  or pre-ctor and post-ctor paths diverge (broke profile-wipe).
- Scheme registration + applyPendingProfileWipe replicated pre-ctor.

STILL FAILING, with diagnosis shape:
- sandbox-smoke (probe-child/write-through/self-wrap FAIL): sandboxSmoke
  is a multi-process orchestrator — its child probe modes need their
  own dispatch entries in the harness (like the wipe children).  Check
  what argv the probe child expects and wire it.
- vault-smoke: investigate — possibly similar child-process or
  seed-mode argv semantics (--vault-smoke-seed/-dirty-seed are
  dispatch modifiers requiring exact original plumbing).
- lib-resident harnesses now dispatched: cookie/nam/history/vault/
  sandbox/engine/servo/startpage/anon/badssl/bidi family/pingspotter/
  browseraudit/xsleak — mostly UNVERIFIED, run the matrix.

REMAINING inventory correction: even more mode names exist in main()
pre-scan lists: sleep-smoke, palette-smoke, pip-smoke, tabstrip-smoke,
plus indexOf-dispatched ones (adblock-list-smoke family).


## Update — migration session 5 state

VERIFIED PASSING matrix (11 modes): icons, profile-wipe, adblock-rust,
cookie, history, vault (multi-invocation: seed then check sharing one
ARKTOS_SMOKE_STORE), settings, gpc, seclvl, bookmarks, search, source.

sandbox-smoke: probe-child/write-through FIXED via --sandbox-probe=
dispatch wire.  Remaining failures self-wrap/wrapped-browse/
missing-bwrap-fallback/launcher-script-wraps are PRODUCTION self-reexec
behavior — the test expects a plain binary launch to re-exec inside
bwrap.  Resolution options: harness replicates SandboxManager reexec
invocation, or those legs stay production-binary tests.  DESIGN DECISION
NEEDED.

urlclean-smoke FAIL (timeout stage 0): redirect fixture is hit but the
chain never completes — suspect interceptor/cleaner installation
ordering.  In main() the block sat at a specific point in startup;
interceptor installation on the profile may happen in main() AFTER the
harness now arms the mode.  Investigate: who installs the url-cleaning
interceptor and when, relative to original block position.

find-smoke FAIL (matches: 0 active: 0): find-in-page returns nothing —
check whether the mode needs window visibility, focus, or a
WebViewController the stub-window path wires differently in main().

vault-smoke standalone FAIL is NOT A BUG: multi-invocation by design
(seed mode first, shared store) — CI invocation patterns must carry
the same sequencing when the workflow is rewired.


## Update — migration session 6 state

VERIFIED PASSING matrix (19 modes): icons, profile-wipe, adblock-rust,
cookie, history, vault, settings, gpc, seclvl, bookmarks, search,
source, privacy, referer, ping, search-guess, app, autofill, httpsonly,
container.

NOTES:
- httpsonly passes — the pre-scan replication (proxy + settings seeding
  before application ctor) is correct.
- adblock-smoke matcher FAIL (block false): rules added + rebuildRules
  forced, yet shouldBlock misses.  Hypothesis: the original block's
  position in main() relative to AdBlockManager startup wiring —
  interceptors/handler installation continued after arming in main().
  Needs instrumentation-level debugging.
- urlclean-smoke FAIL stage 0 timeout: redirect followup never hits
  the fixture.  Same ordering-fidelity class.
- find-smoke FAIL matches 0: find-in-page surface.
- doh-smoke rc=124 timeout: possibly needs live DNS/DoH or fixture —
  check original invocation context in CI.
- clientcert-smoke rc=1.
- sandbox self-wrap family: DESIGN DECISION pending (production
  reexec behavior).

All failure classes are per-mode iteration, no architecture change
needed.  Remaining big-ticket items unchanged: pre-scan families
(telemetry/tls/webrtc/download), indexOf modes, reader/otr giants,
smoke.cpp dissolution, qmake mirror, CI rewiring.

## CRITICAL corruption note (mega-extraction session)

The backward-scan boundary detection mis-fired on `if (smokeRun)`:
the extracted `smokeRun()` in misc.cpp spans ~126k chars and contains
main()'s production bootstrap verbatim (BRAND01 migrateLegacyIdentity,
applyPendingProfileWipe, CrashReporter::install, MPROF01 layout, ...).
That bootstrap was REMOVED from src/main.cpp — the browser binary on
this branch is currently broken/incomplete.

REPAIR PATH for next session:
1. The missing bootstrap text is inside autotests/smoke/misc.cpp's
   smokeRun() — everything after the smoke-store-redirect logic proper
   (search for "// BRAND01" in misc.cpp) must be cut and re-inserted
   into src/main.cpp at the position where the smokeRun block was
   removed (immediately after the pre-scan region, before application
   construction). The git object 38d520a5:src/main.cpp is ground truth
   for exact original ordering — diff against it.
2. Delete smokeRun() entirely — harness bootstrap already replicates
   the store redirect.
3. Verify main.cpp against 38d520a5:src/main.cpp: only smoke-mode
   blocks should differ, zero bootstrap lines.
4. Several extractions ALSO dropped pre-if function-scope state
   (pattern: helpers declared between comment block and if-line).
   ext.cpp families were repaired by injection; audit the rest by
   compiling — 'not declared in this scope' errors name the missing
   pieces; their declarations live in 38d520a5:src/main.cpp just
   before each mode's if-line.
5. Orphaned pre-if state declarations (bw*/extension/update families)
   remain as dead code in src/main.cpp — remove after verification
   they aren't shared with the ~10 remaining unmigrated blocks.
6. Remaining unmigrated: sleep/extension-otr/mv3-health/sorry/
   session-save+restore/fingerprint-inject/pdf/printpreview blocks
   + pre-scan hooks (webrtc/httponly/telemetry seeding) + deep hooks
   (browseraudit/xsleak/startpage negated checks).
7. THEN: qmake mirror, CI rewiring, smoke.cpp dissolution, sonarlint.
