Arktos 1.4.7 — static-analysis correctness and accessibility hardening.

This maintenance release applies the first project-wide SonarLint review of the desktop browser. The actionable findings are fixed; the remaining reports were manually triaged as Qt ownership false positives, deliberate compatibility behavior, or low-value style/modernization noise.

- Correctness hardening removes null-sensitive extension dispatch assumptions, side effects inside short-circuited expressions, misleading conditional control flow, narrowing integer conversions, and strict-aliasing/alignment-unsafe app-lock salt generation.
- Ownership and type safety are tightened across extension, adblock, history, download and tab code: suppression RAII guards are noncopyable, guarded object deletion is explicit, adblock subscription handles are type-safe, lazy extension state no longer abuses const_cast, and tab-group identity keys are const-correct.
- Internal error, not-found and directory-listing pages have better accessibility metadata, labels and table structure. Generated directory listings now expose translated Name/Size/Modified table headers for assistive technology.
- Outbound documentation links use HTTPS, and RPM/flatpak packaging fallback versions are aligned so future artifacts cannot inherit stale package labels.

Experimental software, provided as is.

Arktos 1.4.6 — extension identity, lifecycle and Bitwarden repairs.

This release supersedes the unpublished 1.4.5 line and includes its Bitwarden fixes as well as two additional extension-manager repairs:

- Duplicate toolbar action buttons no longer accumulate for keyless unpacked extensions such as Bitwarden. Reloading a hosted staged extension now repairs the same engine-visible tree instead of staging a second-generation copy with a different path-derived extension id; startup reconciliation removes duplicate installed copies while keeping the enabled copy or the copy with existing local extension data.
- Reloading or re-enabling a source-loaded extension now refreshes its staged tree when the source changed, so version upgrades are detected and apply to the current copy. Staging itself is built and validated in a temporary directory and swapped into place atomically with rollback rather than deleting the live tree first.
- Bitwarden's inline autofill icon and menu render on login fields, and the add-new-login flow no longer lands on chrome-extension://invalid/. Extension resources are served to web contexts through the browser-side arktos-extension:// scheme because QtWebEngine does not implement Chromium's web_accessible_resources serving.
- Bitwarden's toolbar/action icon updates again — chrome.action.setIcon accepts the absolute icon paths Bitwarden passes (/images/...).
- The extension popup keeps its intended width instead of ratcheting wider or truncating on the right, most visibly on macOS.

Experimental software, provided as is.

Arktos 1.4.5 — Bitwarden extension repairs.

Three user-reported defects in the bundled Bitwarden password manager are fixed:

- The inline autofill icon and menu now appear on login fields. Their root cause was an engine-level gap: QtWebEngine does not implement Chromium's web_accessible_resources serving, so every resource a content script tried to load (the inline menu iframe, images, overlay documents) was denied inside the renderer before ever reaching the network, and Chromium rewrites such failures to chrome-extension://invalid/ — the same rewrite behind the "add new login" flow landing on a chrome-extension://invalid/ page. The browser now serves extension files to web contexts itself through a dedicated arktos-extension:// scheme: content-script chrome.runtime.getURL() targets it transparently, overlay iframes embedded in pages load with full extension bindings and messaging, and fetches/images decode as they do in Chrome.
- Bitwarden's toolbar/action icon updates again — chrome.action.setIcon rejected the absolute icon paths Bitwarden always passes (/images/berry19.png) as invalid.
- The extension popup no longer creeps wider or truncates on the right with dead space on the left (most visible on macOS): the measurement logic read a width that circularly equaled the current viewport, ratcheting wider on every re-measure. It now measures real content overflow with hysteresis, so the popup keeps Bitwarden's intended fixed width.

Experimental software, provided as is.

Arktos 1.4.4 — settings reorganization, composed security tiers, app lock and the modern chrome recipe.

Preferences is reorganized around user tasks rather than implementation modules: General, Search & Address Bar, Appearance, Tabs & Windows, Privacy & Security, Network, Passwords & Autofill, Downloads, Containers, Extensions & Scripts, Performance, Profiles & Sync and Advanced. Misplaced controls now have canonical homes, dense pages are split into semantic groups, profile/vault controls are consolidated with Sync, and advanced or compatibility-heavy sections collapse behind disclosure rows without removing expert controls. The visible sidebar order is now explicit and independent of the persisted internal page indexes.

Settings search is control-aware. High-value settings can be found by label or keyword, and choosing a result opens the right page, expands collapsed sections, scrolls to the control and focuses it. The command palette exposes those same settings controls, so a query such as WebRTC, download segments or profile vault can jump directly to the relevant setting instead of only opening a whole preferences page.

The Privacy page now presents Standard / Safer / Safest as a single full-width security-level slider with its captions centered exactly on the tick positions. Safer raises the fingerprint-resistance floor and Safest additionally forces strict WebRTC IP protection while preserving the user's manual checkbox choices; returning to Standard restores those choices rather than overwriting them. Engines that cannot implement a protection report the limitation through the capability hint instead of pretending it is active. App lock can require a PIN before any browser window or profile content appears, either at startup only or again after a configurable idle timeout; only a salted iterated hash is stored. On macOS the lock can alternatively open with Touch ID wherever the machine reports biometric hardware with enrolled fingers — the system prompt appears before the PIN dialog, and the PIN path always remains available.

The chrome recipe is modernized across the application: the address field is a full-height pill, settings toggles use switch-style controls, buttons, menus, tooltips, selections and scrollbars share a rounded palette-derived design, macOS uses a translucent address-field fill over the unified toolbar material, and Windows dark mode now carries the browser palette into the native title bar. Linux/Wayland deb and rpm windows again resolve the correct application icon.

This is also the first release built exclusively with cmake; the qmake build system was removed. Release packaging was repaired across Linux, Windows, macOS and flatpak, including cmake-generated translations in the packaged artifacts. The bundled rustcore dependency line now uses a minimally patched rusqlite 0.40.2 with libsqlite3-sys 0.39.1/SQLite 3.54.1 to address CVE-2026-119375, and curve25519-dalek is pinned to 5.1.0. The release-candidate tree passed the static-analysis, memory-check, dead-code, supply-chain, packaging-inventory and targeted settings/privacy/Rust test gates.

Experimental software, provided as is.

Arktos 1.4.3 — dependency refresh.

Fixes the URL bar eating edits: clicking back into a populated address field and pressing Backspace wiped the whole URL instead of deleting character-wise — the one-key clear now only fires at cursor position 0, its original dead-stop design case.

Maintenance release rolling the bundled components forward: the embedded Arti client tree 0.47.0 → 0.48.0, the adblock engine 0.13.3 → 0.13.6 (the final 0.13.5 → 0.13.6 step adds $to= filter-option support newer EasyList/uBO rules use), the hayro PDF renderer 0.8.0 → 0.9.0, and safelog 0.10.0 → 0.10.1 (rusqlite stays at 0.40.2 — already the newest inside Arti's <0.41 range). The rustcore crypto line moves to aes-gcm 0.11.1, argon2 0.6.0 (output verified bit-identical against the pinned libargon2 vector), getrandom 0.4.3 and zeroize 1.9.2; readability moves to dom_smoothie 0.20.0 / dom_query 0.30.0. The experimental Servo backend moves to v0.8.0, with the embed shim ported to the new API surface — request URLs now arrive as ServoUrl, and the new LoadStatus::Stopped reports through as an unsuccessful load finish so a window.stop() can no longer wedge the progress bar; ConsoleLogLevel::Table folds into debug. Flatpak builds now take clang/libclang for mozjs-sys bindgen from the llvm22 SDK extension. The bundled tor expert bundle is no longer a fixed version — dist.torproject.org rotates old releases off their server within weeks of each new stable, so every package now resolves the newest stable at build time (16.0.3 at release time), still sha256-verified against the officially published sums.

Experimental software, provided as is.

Arktos 1.4.2 — LAN sync fast path and pastel URL-bar indicators.

Sync pairing now starts its transport with backend "auto": the desktop announces over mDNS and listens on QUIC while the pair dialog is open, so same-network devices discover and dial it in a second or two with no Tor in the loop. Tor remains the fallback for remote networks — previously the dialog was tor-only, so LAN discovery never ran at all.

The URL-bar state indicators (site padlock, trust shield, reader button) adopt the pastel-circle icon style introduced in 1.4.1, with the disc color following the security/trust state — the reader button's mark is the "Aa" typeface glyph. Toolbar and URL-bar icons are sized up so the discs stay readable, the pairing code field now fits the full code (no clipping/overflow), and the domain-highlight repaint no longer leaves a mismatched patch in the url bar. Sync scheduling lands under Preferences → Sync: a "Sync interval" choice (1/5/15/30 min) plus a "Sync Now" button. Each round dials the profile's paired members and exchanges journal ops both ways; the transport now stays published while the browser runs — serverless sync needs both ends' listeners alive at once, and the old stop-after-round model meant rounds almost never met, so every dial timed out. A background serve thread answers inbound sync frames between rounds, the scheduler lives from app start and fires a first round shortly after launch and after pairing, and rounds still skip while a pair dialog is live. Pairing can also rendezvous through a relay — set ARKTOS_RELAY=<onion> or write it to <data>/sync/relay and invites advertise relay://, so both devices only dial out and no device-side onion hosting is needed at all. On macOS the address-field suggestion dropdown now stays above the window chrome (it could render behind the tab strip). Bundled tor expert bundle: 16.0.

Experimental software, provided as is.

Arktos 1.4.1 — pastel-circle chrome icons.

The nav bar (back/forward/stop/reload/home), tab-strip buttons and the popup-blocker URL-bar button now use the same pastel-circle icon style as the preferences sidebar. The app logo, profile button and the state-painted indicators (site padlock, trust shield, reader, engine, privacy) keep their existing visuals; tor mode keeps its violet identity tint. Bundled tor expert bundle: 16.0.

Experimental software, provided as is.

Arktos 1.4 — sync pairing fixes.

The pairing code now displays in a read-only, copyable monospace field with a Copy button (previously a clipped, unselectable label under the QR). Closing the pairing dialog can no longer freeze the app — the worker thread previously blocked the GUI on destruction while a tor call was in flight — and the 800ms pair-poll no longer piles queued calls onto a hung worker. Bundled tor expert bundle: 16.0.

Experimental software, provided as is.

Arktos 1.3 — two engine flavors on every desktop package plus the
tor 16.0 expert bundle.

Each platform now ships a servo build and a NoServo (QtWebEngine-only)
sibling that installs side-by-side: flatpak
com.arktos_browser.Arktos / com.arktos_browser.ArktosNoServo, Windows
"Arktos"/"Arktos NoServo" installers + portable zips, macOS
Arktos-1.3.dmg / Arktos-NoServo-1.3.dmg. The bundled tor expert bundle
is updated to 16.0.

Arktos 1.2 — a maintained continuation of the 2009 Qt/WebKit Arora, rebuilt on Qt 6 + QtWebEngine (Chromium) around privacy hardening, per-site containers, optional Tor windows and a Vivaldi-style UI. This release lands the full CA01–CA13 code audit and ships two engine flavors on every desktop package.

## Features

- **Two engine flavors on every platform.** The default servo build and a generated NoServo (QtWebEngine-only) sibling install side-by-side:
  - **Flatpak** — `com.arktos_browser.Arktos` and `com.arktos_browser.ArktosNoServo`, distinct app-ids and launchers ("Arktos" / "Arktos (No Servo)"); the NoServo manifest + metainfo are generated from the canonical servo manifest by `flatpak/gen-flavor-manifest.py` and drift-checked in CI.
  - **Windows** — "Arktos" and "Arktos NoServo" NSIS installers (distinct product name, install directory and uninstall registry key) plus per-flavor portable zips.
  - **macOS** — `Arktos-1.2.dmg` and `Arktos-NoServo-1.2.dmg`; the NoServo bundle is renamed `ArktosNoServo.app` so both can live in /Applications.
- **Servo backend reaches the flatpak build.** `libservo_embed.so` now compiles inside the KDE 6.11 SDK as its own flatpak-builder module — ~700 crates plus the 55 libservo member crates vendored offline-exact from `flatpak/cargo-sources-servo.json` (commit-pinned servo.git, cargo-vendor-normalized manifests, nested mozjs_* cbindgen locks), with clang/libclang from the llvm21 SDK extension feeding mozjs-sys bindgen. The engine selector lists `webengine` + `Servo 0.7.0`; the backend is dlopen'd at runtime so a missing cdylib degrades honestly rather than showing a dead entry.
- **Per-flavor CI matrix.** flatpak, windows and macos jobs each build both flavors with per-flavor cache keys, artifact names and payload assertions (servo cdylib present iff servo flavor).
- **Pastel-circle settings icons** ported from Arktos-Mobile — one colored disc + monochrome glyph per settings category, including the Sync section icon fix.
- **Flatpak Wayland association** reads the app-id from `/.flatpak-info`, so engine flavors get the correct desktop-file match automatically.

## Fixes

- **Security (CA02):** extension chromeBridge confined to its own subframe; PDF worker filename pinned against path traversal; NAM session cert whitelist host+fingerprint scoped (no CA-store planting); DNR redirect re-gated with file/ftp coverage removed; native-messaging host name anchored to an absolute allow-list path; header value validation hardened.
- **Lifetime (CA03):** CookieJar mirror is now a QPointer (store can die during WebEngine teardown — real segfault), event-hub destroyed-lambda member access, removeMainWindow downcast at window-manager entry; 13-leg ASan/UBSan/LSan smoke run shows zero our-code blocks.
- **Windows (CA12 + CI):** IniFormat QSettings pinned globally, nativeMessaging registry+Filesystem discovery, profile-vault rename-with-open-handles retry, NTFS reserved-name and invalid-char screening, win32 console attach + NOMINMAX/LEAN, ASFW_ANY + self-raise, case-insensitive suffix checks, NSIS StartMenuInternet + VCREDIST warn + GPL page, longPathAware manifest, MSVC far-macro collision, smoke-helper platform guards, NSIS license path, overridable PRODUCT_NAME.
- **macOS (CA12 + CI):** App Support + homebrew tor fetch paths, arktos.entitlements, menubar/navbar-drag gates + shortcuts, locale/useragents bundle data, DPR pixmaps, 19px icon cap removed, IOKit framework link for rustcore consumers, clang vexing-parse in tst_settingsdialog.
- **Packaging:** flatpak cargo-sources regenerated (371→666 crates, arti-client 0.47.0 tree), rpm tarball name matches spec Version, generated NoServo manifest drift-check, `*.zip` + per-flavor artifacts in the release glob, `git ls-files` deleted-paths export fix.

## Improvements

- **Performance (CA04):** adblock rule rebuilds coalesced (11/13/12 → 3/5/3 rebuilds per session), DNR gram/domain candidate index (~4400x faster per eval), site whitelist folded into the matcher snapshot, AutoSaver policy memoized, process-global NetIndicator pid scan, history url-membership fast path.
- **Maintainability (CA01/CA07/CA08/CA13):** dead functions/constants/includes/lambda captures removed, ~20 cross-file duplicate families consolidated (shim FFI vocabulary, cookie record JSON, session/tab/sanitize/opensearch/bidi/statusbar helpers), clippy dead_code at zero.

## Notes

- Bundled tor expert bundle: **15.0.25** on this tag (16.0 ships in 1.3).
- Assets: debs for ubuntu-24.04 + ubuntu-26.04, an openSUSE-compatible rpm, both flatpak flavors, both Windows installers + portable zips, both macOS dmgs.

Experimental software, provided as is.

Arktos 1.0 — first release. An experimental cross-platform web browser
built on Qt 6 and QtWebEngine (Chromium), continuing the 2009 Arora
browser as a maintained fork — rebuilt around privacy hardening,
containers, Tor support and a modernized UI.

## Highlights

- **Three rendering engines** — Chromium (Qt WebEngine) default, plus
  experimental Servo and WPE WebKit backends with a per-tab engine
  switcher and honest capability reporting per engine.
- **Tor browsing windows** — managed bundled tor daemon, SOCKS5-only
  egress, dedicated off-the-record profile, .onion reachability, live
  circuit display and "new circuit for this site", fail-closed startup
  proxying.
- **Private tabs** — true off-the-record browsing (Chromium OTR
  profile), private state torn down when the last private page closes,
  excluded from history/session/recently-closed/download records.
- **Profiles, personas and containers** — isolated per-window browsing
  profiles under `profiles/<id>/`, site-bound container tabs with
  "always open this site in…" rules.
- **Privacy controls** — HTTPS-first upgrade + HTTPS-Only mode,
  Global Privacy Control (`Sec-GPC`), tracking-parameter stripping,
  domain blocklist, per-site JavaScript control with security tiers,
  site-trust panel (Tranco/Majestic rank, lookalike domains, threat
  list), second-opinion Rust TLS verification.
- **Ad blocking** — network-level blocking, `$redirect` stub serving
  and declarative cosmetic filtering, per-profile policy.
- **Extensions** — Chrome MV3 support: consent-gated install,
  integrity pinning, opt-in verified updates, per-session health
  check, and a hosted `chrome.*` runtime for APIs Qt WebEngine lacks.
  Bitwarden bundled — limited support, documented honestly.
- **Tabs** — groups with collapse, pinning, drag between windows,
  clone, recently-closed restore, idle suspend/discard and
  memory-pressure purge, command palette.
- **Downloads** — parallel-segment accelerated engine (Rust) running
  in a bubblewrap-sandboxed worker on Linux, sidebar panel with
  detail cards, external program handoff.
- **Rust core** — an engine-neutral browser core behind one stable C
  ABI (`arktos_core.h`): settings, profiles/personas, history,
  bookmarks and per-site policy stores consumed identically by every
  engine backend, plus session/omnibox stores, credential vault and
  sealed autofill store, parsers for untrusted input,
  cargo-deny/audit supply-chain gates.
- **Reader mode, Picture-in-Picture, PDF viewer** — PDFs sanitized
  before view; in-browser PDF tooling.
- **Security hardening** — extension navigation locks, verified
  message-relay senders, nonce-bound interstitials, sandbox policy
  (bwrap / Seatbelt / AppContainer / unveil+pledge), scheme-handler
  initiator gates, untrusted-input URL filtering.

## Packages

- **arktos_1.0_amd64.deb** — Debian/Ubuntu (`apt install ./arktos_1.0_amd64.deb`)
- **arktos-1.0-1.x86_64.rpm** — Fedora/openSUSE (`dnf install`/`zypper install`)
- **com.arktos_browser.Arktos.flatpak** — flatpak bundle (KDE 6.11
  runtime + QtWebEngine baseapp; Servo backend not included)
- **Arktos.dmg** — macOS, drag to Applications
- **Arktos 1.0 Installer.exe** — Windows 11 x64 installer

## Caveats

- Experimental software — expect rough edges; not yet a daily-driver
  replacement.
- Binaries are unsigned: macOS Gatekeeper and Windows SmartScreen will
  warn; verify via the source tag.
- Bundled Bitwarden is limited to tested flows (unlock, autofill) —
  see the README for the honest capability matrix.

Source: https://github.com/IT-Space-ltd/Arktos-Desktop — website: https://arktos-browser.com
