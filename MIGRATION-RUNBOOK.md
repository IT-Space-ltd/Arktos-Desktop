

## RESOLVED milestones (this arc)

- production main.cpp: 25,918 → 306 lines; ZERO smoke code in the
  browser binary (nm-verified: no smoke symbols).
- src/smoke.cpp dissolved → autotests/smoke/smoke.cpp; arktoslib clean.
- boot modularization: src/boot/{prelaunch,cliparser,climodes} —
  prelaunch/migrations/wipe/crashreporter/tor-detect/env pins,
  parser construction, utility CLI lanes.
- qmake mirror (src.pro) and CI (smoke.yml → cmake+arktos-smoketests)
  rewired.
- clang-tidy scan of migration surface: zero real issues.

## Remaining (next sessions)

- runtime-verify the full mode matrix on the harness (icons/browser/
  cookie/httpsonly/vault freshly green; the other ~35 dispatched
  modes need a pass — see failure classes below).
- failure classes: ordering-fidelity (adblock, urlclean), fixture/
  environment (doh timeout, clientcert, find), sandbox self-wrap
  (design decision: tests production re-exec — keep as browser test
  or replicate reexec in harness).
- include hygiene: harness modules carry main.cpp's full include set;
  trim compile-driven.
- reader/otr giant blocks already extracted; the pre-scan families
  (telemetry/tls/webrtc) seeded in harness bootstrap.
