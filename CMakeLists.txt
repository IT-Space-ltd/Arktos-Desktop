# CMakeLists.txt — parallel CMake build for Arktos Desktop.
#
# MIGRATION STATUS (step 1+2 of the migration plan): Linux-leg proof.
# cmake is the ONLY build system — qmake files have been removed.
# against it but is NOT yet wired into any packaging leg.  Do not
# delete the qmake files until all four legs (linux, flatpak, windows
# cross, macos) run green on CMake for a while.
#
# What this covers: the full application compile + link on Linux,
# including the rust ffi archives (auto-detected exactly like qmake
# does — default-on when the built artifacts exist).
# What it does NOT cover yet: install rules, translations (.qm
# generation), macOS bundle data, the windows manifest, servo.
#
# Build:  cmake -B build-cmake -S . && cmake --build build-cmake -j2
# (memory cap: -j2 — main.cpp + smoke.cpp are ~1GB-class TUs)

cmake_minimum_required(VERSION 3.24)
project(arktos VERSION 1.4.6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core Gui Widgets Network PrintSupport WebEngineWidgets
    QuickWidgets WebChannel UiTools Core5Compat Svg DBus OpenGLWidgets
    Qml Positioning LinguistTools)

# ---- sources: ground truth mirrored from the qmake compile set ----
set(SRCDIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(SOURCES
    src/aboutdialog.cpp
    src/acceptlanguagedialog.cpp
    src/aceventnotifier.cpp
    src/adblock/adblockdialog.cpp
    src/adblock/adblockmanager.cpp
    src/adblock/adblocknetwork.cpp
    src/adblock/adblockpage.cpp
    src/adblock/adblockpresets.cpp
    src/adblock/adblockpresetsdialog.cpp
    src/adblock/adblockrequestinterceptor.cpp
    src/adblock/adblockresourcehandler.cpp
    src/adblock/adblockrule.cpp
    src/adblock/adblockrustengine.cpp
    src/adblock/adblockschemeaccesshandler.cpp
    src/adblock/adblocksubscription.cpp
    src/addressdialog.cpp
    src/arktosstyle.cpp
    src/autofilldialog.cpp
    src/autofillmanager.cpp
    src/autosaver.cpp
    src/bidiclient.cpp
    src/bidipanel.cpp
    src/bookmarks/addbookmarkdialog.cpp
    src/bookmarks/bookmarknode.cpp
    src/bookmarks/bookmarksdialog.cpp
    src/bookmarks/bookmarksmanager.cpp
    src/bookmarks/bookmarksmenu.cpp
    src/bookmarks/bookmarksmodel.cpp
    src/bookmarks/bookmarkstoolbar.cpp
    src/bookmarks/htmlbookmarkswriter.cpp
    src/bookmarks/xbel/xbelreader.cpp
    src/bookmarks/xbel/xbelwriter.cpp
    src/browserapplication.cpp
    src/browsermainwindow.cpp
    src/browserpaths.cpp
    src/browserprofile.cpp
    src/browsertheme.cpp
    src/clearbutton.cpp
    src/clearprivatedata.cpp
    src/commandpalette.cpp
    src/containermanager.cpp
    src/devtoolswindow.cpp
    src/downloadgraph.cpp
    src/downloadmanager.cpp
    src/downloadworker.cpp
    src/energysaver.cpp
    src/engine/engineinterface.cpp
    src/engine/engineregistry.cpp
    src/engine/enginetab.cpp
    src/engine/navigationpolicy.cpp
    src/engine/webenginebackend.cpp
    src/enginecaps.cpp
    src/extensions/declarativenetrequest.cpp
    src/extensions/extensionactionbar.cpp
    src/extensions/extensionbackgroundhost.cpp
    src/extensions/extensioncommands.cpp
    src/extensions/extensioneventhub.cpp
    src/extensions/extensionidlewatcher.cpp
    src/extensions/extensionmanager.cpp
    src/extensions/extensionresourcehandler.cpp
    src/extensions/extensionnotificationcenter.cpp
    src/extensions/extensionpagebridge.cpp
    src/extensions/extensionrequestwatcher.cpp
    src/extensions/extensionreviewdialog.cpp
    src/extensions/extensionshimbackend.cpp
    src/fingerprintprotector.cpp
    src/history/history.cpp
    src/history/historycompleter.cpp
    src/history/historymanager.cpp
    src/history/historyparser.cpp
    src/locationbar/engineindicator.cpp
    src/locationbar/locationbar.cpp
    src/locationbar/locationbarsiteicon.cpp
    src/locationbar/omniboxsuggestions.cpp
    src/locationbar/popupblockerbutton.cpp
    src/locationbar/privacyindicator.cpp
    src/locationbar/readerbutton.cpp
    src/locationbar/sitepadlock.cpp
    src/locationbar/sitepanel.cpp
    src/locationbar/siteshield.cpp
    src/modelmenu.cpp
    src/modeltoolbar.cpp
    src/network/cookiejar/cookiedialog.cpp
    src/network/cookiejar/cookieexceptionsdialog.cpp
    src/network/cookiejar/cookieexceptionsmodel.cpp
    src/network/cookiejar/cookiejar.cpp
    src/network/cookiejar/cookiemodel.cpp
    src/network/cookiejar/networkcookiejar/networkcookiejar.cpp
    src/network/domainblocklist.cpp
    src/network/fileaccesshandler.cpp
    src/network/networkaccessmanager.cpp
    src/network/networkdiskcache.cpp
    src/network/networkproxyfactory.cpp
    src/network/privacyrequestinterceptor.cpp
    src/network/schemeaccesshandler.cpp
    src/network/tlsverifier.cpp
    src/network/trancolist.cpp
    src/notesmodel.cpp
    src/opensearch/opensearchdialog.cpp
    src/opensearch/opensearchengine.cpp
    src/opensearch/opensearchengineaction.cpp
    src/opensearch/opensearchenginedelegate.cpp
    src/opensearch/opensearchenginemodel.cpp
    src/opensearch/opensearchmanager.cpp
    src/opensearch/opensearchreader.cpp
    src/opensearch/opensearchwriter.cpp
    src/pdfsupport.cpp
    src/pdfview.cpp
    src/pdfworker.cpp
    src/pictureinpicture.cpp
    src/pipwindow.cpp
    src/plaintexteditsearch.cpp
    src/popupblocker.cpp
    src/positionpicker.cpp
    src/printpreviewdialog.cpp
    src/profileavataractions.cpp
    src/profileavatardialog.cpp
    src/profilebutton.cpp
    src/profileidentity.cpp
    src/profilemanagerdialog.cpp
    src/profilemenuactions.cpp
    src/profileregistry.cpp
    src/profilesettings.cpp
    src/profilestore.cpp
    src/profilevault.cpp
    src/qrcodedialog.cpp
    src/qrcodegen.cpp
    src/readermode.cpp
    src/readersanitizer.cpp
    src/argon2id.c
    src/rustcorebridge.cpp
    src/rustdownloadengine.cpp
    src/sandbox/bwrapgenerator.cpp
    src/sandbox/platformgenerators.cpp
    src/sandbox/sandboxmanager.cpp
    src/sandbox/sandboxpolicy.cpp
    src/scriptblockinfobar.cpp
    src/scriptcontrolmanager.cpp
    src/searchbar.cpp
    src/searchbutton.cpp
    src/searchlineedit.cpp
    src/securestore.cpp
    src/settings.cpp
    src/sidebargrip.cpp
    src/sidebarpanel.cpp
    src/sidebarpositionpicker.cpp
    src/sitedecisionstore.cpp
    src/sourcehighlighter.cpp
    src/sourceviewer.cpp
    src/statusbarwidgets.cpp
    src/syncpairdialog.cpp
    src/syncscheduler.cpp
    src/synctabpresence.cpp
    src/tabbar.cpp
    src/tabbarcontroller.cpp
    src/tabpositionpicker.cpp
    src/tabpreview.cpp
    src/tabwidget.cpp
    src/themepicker.cpp
    src/toolbarsearch.cpp
    src/tor/torcircuitbutton.cpp
    src/tor/torcircuitpanel.cpp
    src/tor/torcontrol.cpp
    src/tor/tormanager.cpp
    src/tor/torrequestinterceptor.cpp
    src/tor/torsocks5.cpp
    src/tor/torstatusbanner.cpp
    src/tor/tortitlebar.cpp
    src/updatechecker.cpp
    src/updatedialog.cpp
    src/urlcleaner.cpp
    src/useragent/useragentmenu.cpp
    src/utils/arktosicon.cpp
    src/utils/crashreporter.cpp
    src/utils/edittableview.cpp
    src/utils/edittreeview.cpp
    src/utils/flowlayout.cpp
    src/utils/languagemanager.cpp
    src/utils/lineedit.cpp
    src/utils/safetext.cpp
    src/utils/scopeshortcuts.cpp
    src/utils/singleapplication.cpp
    src/utils/squeezelabel.cpp
    src/utils/terminationsignalhandler.cpp
    src/utils/treesortfilterproxymodel.cpp
    src/vaultdialogs.cpp
    src/webactionmapper.cpp
    src/webpage.cpp
    src/webpermissionmanager.cpp
    src/webview.cpp
    src/webviewcontroller.cpp
    src/webviewsearch.cpp
    tools/htmlToXBel/converter.cpp
)

set(RESOURCES
    src/data/data.qrc
    src/data/graphics/graphics.qrc
    src/htmls/htmls.qrc
    src/icons/icons.qrc
    src/data/searchengines/searchengines.qrc
    src/useragent/useragents.qrc
)

# arktoslib: the whole application as a static library — the browser
# binary and the autotests harness link it, so no test code ever
# reaches the shipped executable.
set(UI_FILES
    src/aboutdialog.ui
    src/acceptlanguagedialog.ui
    src/adblock/adblockdialog.ui
    src/addressdialog.ui
    src/autofilldialog.ui
    src/bookmarks/addbookmarkdialog.ui
    src/bookmarks/bookmarksdialog.ui
    src/downloaditem.ui
    src/history/history.ui
    src/network/cookiejar/cookies.ui
    src/network/cookiejar/cookiesexceptions.ui
    src/network/passworddialog.ui
    src/network/proxy.ui
    src/opensearch/opensearchdialog.ui
    src/searchbanner.ui
    src/settings.ui
)

# uic output must be visible to CONSUMERS too — headers like
# downloadmanager.h include ui_*.h, and the per-target autogen include
# dir is private, so generate explicitly into the shared binary dir.
qt_wrap_ui(UI_HEADERS ${UI_FILES})
add_library(arktoslib STATIC ${SOURCES} ${UI_FILES} ${UI_HEADERS})
# bootstrap modules shared by both executables — prelaunch/migrations,
# the production command line, and the non-browsing utility lanes.
target_sources(arktoslib PRIVATE
    src/applock.cpp
    src/boot/prelaunch.cpp
    src/boot/cliparser.cpp
    src/boot/climodes.cpp)
if(APPLE)
    # Touch ID for the app lock lives in Objective-C++ (LocalAuthentication
    # is an ObjC framework).  ARC is set per-file: the rest of the tree
    # is plain C++ and must not inherit ObjC flags.
    enable_language(OBJCXX)
    target_sources(arktoslib PRIVATE src/applock_mac.mm)
    set_source_files_properties(src/applock_mac.mm
        PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
endif()
target_include_directories(arktoslib PUBLIC ${CMAKE_CURRENT_BINARY_DIR})

qt_add_executable(arktos src/main.cpp ${RESOURCES})

# qmake capitalized the mac bundle (Arktos.app — the workflow packaging
# and users both expect that spelling); the cmake target stays lowercase
# for the linux binary/install rules.
if(APPLE)
    # qmake wired ICON = BuildProcess/browser.icns and a custom
    # QMAKE_INFO_PLIST whose @ICON@/@EXECUTABLE@ placeholders it
    # substituted — the cmake translation must do both or the bundle
    # ships the stock cmake plist and no icns (the 1.4.4 "no dock icon"
    # defect).  configure_file resolves the placeholders once here; the
    # plist carries no cmake-style ${} sequences (verified), so @ONLY is
    # safe and the MACOSX_BUNDLE_INFO_PLIST pass finds nothing left to do.
    set(ICON browser.icns)
    set(EXECUTABLE Arktos)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/BuildProcess/Info_mac.plist
        ${CMAKE_CURRENT_BINARY_DIR}/Info_mac.plist @ONLY)
    target_sources(arktos PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/BuildProcess/browser.icns)
    set_source_files_properties(
        ${CMAKE_CURRENT_SOURCE_DIR}/BuildProcess/browser.icns
        PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(arktos PROPERTIES
        OUTPUT_NAME Arktos
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_ICON_FILE browser.icns
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_BINARY_DIR}/Info_mac.plist)
endif()

target_compile_definitions(arktoslib PUBLIC
    QT_NO_CAST_FROM_ASCII
    QT_NO_CAST_TO_ASCII
    QT_STRICT_ITERATORS
)

# The data paths are only consumed on unix (PKGDATADIR is Q_OS_UNIX-gated
# at its use sites, DATADIR is legacy qmake parity).  They must stay off
# Windows: DATADIR is an enum name in the SDK's objidl.h and a global
# string macro of the same name breaks every TU that includes windows.h.
if(UNIX)
    target_compile_definitions(arktoslib PUBLIC
        DATADIR="/usr/local/share"
        PKGDATADIR="/usr/local/share/arktos"
    )
endif()

# git version embedding (mirrors src.pri)
find_package(Git QUIET)
if(GIT_FOUND AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/.git/HEAD)
    execute_process(COMMAND ${GIT_EXECUTABLE} log -n1 --pretty=format:%h
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE GITVERSION OUTPUT_STRIP_TRAILING_WHITESPACE)
    execute_process(COMMAND ${GIT_EXECUTABLE} log --pretty=format:%h
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE GITLOGS)
    string(REPLACE "\n" ";" GITLOGLIST "${GITLOGS}")
    list(LENGTH GITLOGLIST GITCHANGENUMBER)
    if(GITVERSION)
        target_compile_definitions(arktoslib PUBLIC
            GITVERSION=\"${GITVERSION}\"
            GITCHANGENUMBER=\"${GITCHANGENUMBER}\")
    endif()
endif()

target_include_directories(arktoslib PUBLIC
    src src/utils src/adblock src/bookmarks src/bookmarks/xbel
    src/engine src/extensions src/history src/locale src/locationbar
    src/network src/network/cookiejar src/network/cookiejar/networkcookiejar
    src/opensearch src/rustcore/include src/rustdl/include src/sandbox
    src/tor src/useragent tools/htmlToXBel)

if(MSVC)
    target_compile_options(arktoslib PRIVATE /W3)
    # windows.h is included before any Qt header in its TUs (SDK ordering
    # discipline) — so Qt never gets the chance to raise _WIN32_WINNT
    # first. Define it globally or version-gated winuser APIs
    # (AllowSetForegroundWindow & co.) disappear from the headers.
    target_compile_definitions(arktoslib PRIVATE
        _WIN32_WINNT=0x0A00 WINVER=0x0A00)
else()
    target_compile_options(arktoslib PRIVATE -Wall -Wextra -Wdeprecated
        -Wdeprecated-declarations)
endif()

# ---- servo backend: mirrors engine.pri — compiled only when a ----
# servo-embed cdylib artifact exists on disk (or ARKTOS_SERVO=ON).
option(ARKTOS_SERVO_FORCE "Compile the servo backend even without artifacts" OFF)
set(SERVO_EMBED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/spikes/servo/servo-embed)
set(SERVO_ARTIFACT_FOUND FALSE)
foreach(profile debug release)
    foreach(libname libservo_embed.so libservo_embed.dylib servo_embed.dll)
        if(EXISTS ${SERVO_EMBED_DIR}/target/${profile}/${libname})
            set(SERVO_ARTIFACT_FOUND TRUE)
        endif()
    endforeach()
endforeach()
if(SERVO_ARTIFACT_FOUND OR ARKTOS_SERVO_FORCE)
    target_sources(arktoslib PRIVATE src/engine/servobackend.cpp)
    target_compile_definitions(arktoslib PUBLIC ARKTOS_SERVO)
    target_include_directories(arktoslib PUBLIC ${SERVO_EMBED_DIR}/include)
else()
    # AUTOMOC text-scans includes regardless of the ifdefs guarding
    # them, so without this it mocs servobackend.h and the link dies
    # on the missing vtable — qmake never sees the header at all.
    set_source_files_properties(src/engine/servobackend.h
        PROPERTIES SKIP_AUTOMOC ON)
endif()

# ---- rust ffi archives: auto-detected on-disk exactly like qmake ----
set(RUST_LIBS "")
set(RUST_DEFS "")
# cargo names the staticlib per-platform: lib<name>.a on unix,
# <name>.lib on windows-msvc — probe both or the windows build silently
# drops the rust config and links nothing.
foreach(spec
        "adblock/rust:arktos_adblock_ffi"
        "rustcore:arktos_rustcore"
        "rustdl:arktos_rustdl")
    string(REPLACE ":" ";" parts ${spec})
    list(GET parts 0 reldir)
    list(GET parts 1 base)
    string(TOUPPER "${base}" upper)
    set(${upper}_LIB "")
    foreach(candidate
            ${CMAKE_CURRENT_SOURCE_DIR}/src/${reldir}/target/release/lib${base}.a
            ${CMAKE_CURRENT_SOURCE_DIR}/src/${reldir}/target/release/${base}.lib)
        if(EXISTS ${candidate})
            set(${upper}_LIB ${candidate})
        endif()
    endforeach()
endforeach()
set(ADBLOCK_RUST_LIB ${ARKTOS_ADBLOCK_FFI_LIB})
set(RUSTCORE_LIB ${ARKTOS_RUSTCORE_LIB})
set(RUSTDL_LIB ${ARKTOS_RUSTDL_LIB})
if(EXISTS ${ADBLOCK_RUST_LIB})
    list(APPEND RUST_LIBS ${ADBLOCK_RUST_LIB})
    list(APPEND RUST_DEFS ARKTOS_ADBLOCK_RUST)
endif()
if(EXISTS ${RUSTCORE_LIB})
    list(APPEND RUST_LIBS ${RUSTCORE_LIB})
    list(APPEND RUST_DEFS ARKTOS_RUSTCORE)
endif()
if(EXISTS ${RUSTDL_LIB})
    list(APPEND RUST_LIBS ${RUSTDL_LIB})
    list(APPEND RUST_DEFS ARKTOS_RUSTDL)
endif()
target_compile_definitions(arktoslib PUBLIC ${RUST_DEFS})

if(UNIX)
    set(PLATFORM_LIBS dl m)
endif()
if(WIN32)
    # qmake parity (rustcore.pri/rustdl.pri): the rust staticlibs need
    # these system libs — rustc's /defaultlib directives do not
    # propagate out of a staticlib reliably (ntdll!NtCreateNamedPipeFile
    # in std's child_pipe being the observed casualty).
    list(APPEND PLATFORM_LIBS advapi32 bcrypt ntdll userenv ws2_32)
endif()
if(APPLE)
    # rust security-framework crate (keychain/authorization surface in
    # rustcore+rustdl) — qmake linked these via the .pri files.
    # LocalAuthentication+Foundation back the app lock's Touch ID gate
    # (applock_mac.mm — ARC is enabled per-file below).
    list(APPEND PLATFORM_LIBS "-framework Security" "-framework CoreFoundation"
        "-framework LocalAuthentication" "-framework Foundation")
endif()
target_link_libraries(arktoslib PUBLIC
    ${RUST_LIBS} ${PLATFORM_LIBS}
    Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::PrintSupport
    Qt6::WebEngineWidgets Qt6::QuickWidgets Qt6::WebChannel
    Qt6::UiTools Qt6::Core5Compat Qt6::Svg Qt6::DBus
    Qt6::OpenGLWidgets Qt6::Qml Qt6::Positioning)

target_link_libraries(arktos PRIVATE arktoslib)

# ---- autotests harness: all smoke modes live here, never in the ----
# shipped binary.  harness_main.cpp is the dispatcher; smoke.cpp the
# harness implementations (migrating out of the app tree per mode).
qt_add_executable(arktos-smoketests
    autotests/smoke/harness_main.cpp
    autotests/smoke/smoke.cpp
    autotests/smoke/icons.cpp
    autotests/smoke/profilewipe.cpp
    autotests/smoke/privacy.cpp
    autotests/smoke/nav.cpp
    autotests/smoke/content.cpp
    autotests/smoke/app.cpp
    autotests/smoke/ext.cpp
    autotests/smoke/fingerprint.cpp
    autotests/smoke/misc.cpp
    autotests/smoke/net.cpp
    autotests/smoke/pdf.cpp
    autotests/smoke/reader.cpp
    autotests/smoke/tor.cpp
    ${RESOURCES})
target_link_libraries(arktos-smoketests PRIVATE arktoslib)

# ---- qtest unit suites (migrated from qmake .pro files) ----
# Opt-in configuration: AUTOTESTS unlocks test hooks in library code,
# so it must NEVER be used for release builds.  The default build —
# including all CI packaging — leaves it off and skips the suites.
option(ARKTOS_UNITTESTS "Build qtest suites with AUTOTESTS-enabled library" OFF)
if(ARKTOS_UNITTESTS)
    target_compile_definitions(arktoslib PUBLIC AUTOTESTS)
    include(CTest)
    include(${CMAKE_CURRENT_SOURCE_DIR}/autotests.cmake)
endif()

# ---- translations: qmake ran lrelease into src/.qm/locale; nothing ----
# generates those files now.  Compile the .ts set in the build tree and
# install from there — same basename.qm naming LanguageManager probes.
file(GLOB TS_FILES CONFIGURE_DEPENDS src/locale/*.ts)
set(QM_FILES "")
if(TS_FILES)
    qt_add_lrelease(arktos TS_FILES ${TS_FILES}
        QM_FILES_OUTPUT_VARIABLE QM_FILES
        OUTPUT_LOCATION ${CMAKE_CURRENT_BINARY_DIR}/locale)
endif()

# ---- install rules (replicating the qmake INSTALLS inventory) ----
include(GNUInstallDirs)
if(UNIX AND NOT APPLE)
    install(TARGETS arktos RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(PROGRAMS src/sandbox/arktos-sandbox
            DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(FILES ${QM_FILES} DESTINATION share/arktos/locale)
    install(FILES BuildProcess/arktos.desktop
            DESTINATION share/applications)
    install(FILES src/data/arktos.xpm DESTINATION share/pixmaps)
    install(FILES src/data/arktos.svg
            DESTINATION share/icons/hicolor/scalable/apps)
    install(FILES src/data/16x16/arktos.png
            DESTINATION share/icons/hicolor/16x16/apps)
    install(FILES src/data/32x32/arktos.png
            DESTINATION share/icons/hicolor/32x32/apps)
    install(FILES src/data/128x128/arktos.png
            DESTINATION share/icons/hicolor/128x128/apps)
    install(FILES src/data/512x512/arktos.png
            DESTINATION share/icons/hicolor/512x512/apps)
    install(FILES src/useragent/useragents.xml DESTINATION share/arktos)
    file(GLOB BUNDLED_EXTENSIONS
         src/data/extensions/bitwarden-*.zip
         src/data/extensions/bitwarden-LICENSE*.txt)
    install(FILES ${BUNDLED_EXTENSIONS} src/data/extensions/PROVENANCE.txt
            DESTINATION share/arktos/extensions)
    install(FILES src/data/arktos.1 DESTINATION share/man/man1)
    install(CODE "execute_process(COMMAND gzip -9 -f
        \${CMAKE_INSTALL_PREFIX}/share/man/man1/arktos.1
        ERROR_QUIET)")
endif()
