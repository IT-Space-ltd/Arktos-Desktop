# autotests/CMakeLists.txt — qtest unit suites, cmake-only build.
#
# Every suite links arktoslib directly — the qmake build used to
# recompile the entire application source tree per test (src.pri),
# which is why the suite was so heavy.  Generated from the .pro
# inventory during the qmake removal; keep target-per-directory.

# Unit tests require the AUTOTESTS-enabled configuration:
#   cmake -B build-tests -DARKTOS_UNITTESTS=ON ...
# That configures arktoslib itself with the AUTOTESTS define — one
# lib, no object duplication; never use it for a release binary.
find_package(Qt6 REQUIRED COMPONENTS Test)

# helper: one qtest executable linking the application library
function(arktos_autotest target)
    cmake_parse_arguments(ARG "NOQT" "" "SOURCES;QRC" ${ARGN})
    # RESOURCES in-target: qrc registration objects strip out of
    # static libs, so the suites that Q_INIT_RESOURCE(htmls/data) need
    # them compiled directly — same pattern as the executables.
    # fakeengine.h carries Q_OBJECT classes (FakeEngineBackend et
    # al.) used by the engine/tab suites — AUTOMOC only scans headers
    # in the target's own sources, so it must ride along even where
    # unused; the moc cost is trivial next to the qrc TUs.
    qt_add_executable(${target} ${ARG_SOURCES} ${ARG_QRC} ${RESOURCES}
        ${CMAKE_SOURCE_DIR}/autotests/fakeengine.h)
    if(ARG_NOQT)
        # freestanding C probes — no Qt, no arktoslib
    else()
        target_link_libraries(${target} PRIVATE arktoslib Qt6::Test)
        target_include_directories(${target} PRIVATE
            ${CMAKE_SOURCE_DIR}/autotests
            ${CMAKE_SOURCE_DIR}/autotests/modeltest)
        target_compile_definitions(${target} PRIVATE AUTOTESTS)
        # the suites predate the application's strict-ASCII regime —
        # their literals are plain const char*.  -U cancels the PUBLIC
        # defines inherited through arktoslib's usage requirements.
        target_compile_options(${target} PRIVATE
            -UQT_NO_CAST_FROM_ASCII -UQT_NO_CAST_TO_ASCII)
    endif()
    # cwd = the suite's own source dir: fixture files (myhistory.txt
    # et al.) resolve cwd-relative, exactly as the qmake era ran them.
    list(GET ARG_SOURCES 0 _first_src)
    get_filename_component(_suite_dir "${_first_src}" DIRECTORY)
    # QtWebEngine suites cannot run on the offscreen platform (the
    # chromium render process needs a real GL surface) — wrap in
    # xvfb-run when it exists, exactly how the qmake-era CI ran them.
    find_program(XVFB_RUN xvfb-run)
    if(XVFB_RUN)
        add_test(NAME ${target}
                 COMMAND ${XVFB_RUN} -a $<TARGET_FILE:${target}>
                 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/${_suite_dir})
    else()
        add_test(NAME ${target} COMMAND ${target}
                 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/${_suite_dir})
    endif()
endfunction()


arktos_autotest(tst_accessibility SOURCES autotests/accessibility/tst_accessibility.cpp)
arktos_autotest(tst_adblockmanager SOURCES autotests/adblock/adblockmanager/tst_adblockmanager.cpp)
arktos_autotest(tst_adblocknetwork SOURCES autotests/adblock/adblocknetwork/tst_adblocknetwork.cpp)
arktos_autotest(tst_adblockpage SOURCES autotests/adblock/adblockpage/tst_adblockpage.cpp)
arktos_autotest(tst_adblockrequestinterceptor SOURCES autotests/adblock/adblockrequestinterceptor/tst_adblockrequestinterceptor.cpp)
arktos_autotest(tst_adblockrule SOURCES autotests/adblock/adblockrule/tst_adblockrule.cpp)
arktos_autotest(tst_adblocksubscription SOURCES autotests/adblock/adblocksubscription/tst_adblocksubscription.cpp)
arktos_autotest(tst_addbookmarkdialog SOURCES autotests/addbookmarkdialog/tst_addbookmarkdialog.cpp)
arktos_autotest(tst_arktosicon SOURCES autotests/arktosicon/tst_arktosicon.cpp)
arktos_autotest(tst_arktosstyle SOURCES autotests/arktosstyle/tst_arktosstyle.cpp)
arktos_autotest(tst_autofill SOURCES autotests/autofill/tst_autofill.cpp)
arktos_autotest(tst_autosaver SOURCES autotests/autosaver/tst_autosaver.cpp)
arktos_autotest(tst_bookmarknode SOURCES autotests/bookmarknode/tst_bookmarknode.cpp)
arktos_autotest(tst_bookmarksmodel SOURCES autotests/bookmarksmodel/tst_bookmarksmodel.cpp)
arktos_autotest(tst_browserapp SOURCES autotests/browserapp/tst_browserapp.cpp)
arktos_autotest(tst_browsermainwindow SOURCES autotests/browsermainwindow/tst_browsermainwindow.cpp)
arktos_autotest(tst_certerror SOURCES autotests/certerror/tst_certerror.cpp)
arktos_autotest(tst_clearplan SOURCES autotests/clearplan/tst_clearplan.cpp)
arktos_autotest(tst_containermanager SOURCES autotests/containermanager/tst_containermanager.cpp)
arktos_autotest(tst_cookiejar SOURCES autotests/cookiejar/tst_cookiejar.cpp)
arktos_autotest(tst_cookiemodel SOURCES autotests/cookiemodel/tst_cookiemodel.cpp)
arktos_autotest(tst_crashreporter SOURCES autotests/crashreporter/tst_crashreporter.cpp)
arktos_autotest(tst_csp SOURCES autotests/csp/tst_csp.cpp)
arktos_autotest(tst_devtools SOURCES autotests/devtools/tst_devtools.cpp)
arktos_autotest(tst_dialogs SOURCES autotests/dialogs/tst_dialogs.cpp)
arktos_autotest(tst_domainblock SOURCES autotests/domainblock/tst_domainblock.cpp)
arktos_autotest(tst_downloadmanager SOURCES autotests/downloadmanager/tst_downloadmanager.cpp)
arktos_autotest(tst_engineadapter SOURCES autotests/engineadapter/tst_engineadapter.cpp)
arktos_autotest(tst_engineswitch SOURCES autotests/engineswitch/tst_engineswitch.cpp)
arktos_autotest(tst_extensionmanager SOURCES autotests/extensionmanager/tst_extensionmanager.cpp)
arktos_autotest(tst_extverify SOURCES autotests/extverify/tst_extverify.cpp)
arktos_autotest(tst_historyfiltermodel SOURCES autotests/historyfiltermodel/tst_historyfiltermodel.cpp)
arktos_autotest(tst_historymanager SOURCES autotests/historymanager/tst_historymanager.cpp)
arktos_autotest(tst_historyui SOURCES autotests/historyui/tst_historyui.cpp)
arktos_autotest(tst_htmlbookmarks SOURCES autotests/htmlbookmarks/tst_htmlbookmarks.cpp)
arktos_autotest(tst_httponly SOURCES autotests/httponly/tst_httponly.cpp)
arktos_autotest(tst_locationbar SOURCES autotests/locationbar/tst_locationbar.cpp)
arktos_autotest(tst_memcycle SOURCES autotests/memcycle/tst_memcycle.cpp)
arktos_autotest(tst_modelmenu SOURCES autotests/modelmenu/tst_modelmenu.cpp)
arktos_autotest(tst_modeltoolbar SOURCES autotests/modeltoolbar/tst_modeltoolbar.cpp)
arktos_autotest(tst_navigationpolicy SOURCES autotests/navigationpolicy/tst_navigationpolicy.cpp)
arktos_autotest(tst_networkaccessmanager SOURCES autotests/networkaccessmanager/tst_networkaccessmanager.cpp)
arktos_autotest(tst_networkcookiejar SOURCES autotests/networkcookiejar/tst_networkcookiejar.cpp)
arktos_autotest(tst_notesmodel SOURCES autotests/notesmodel/tst_notesmodel.cpp)
arktos_autotest(tst_omnibox SOURCES autotests/omnibox/tst_omnibox.cpp)
arktos_autotest(tst_opensearchengine SOURCES autotests/opensearchengine/tst_opensearchengine.cpp QRC autotests/opensearchengine/opensearchengine.qrc)
arktos_autotest(tst_opensearchmanager SOURCES autotests/opensearchmanager/tst_opensearchmanager.cpp)
arktos_autotest(tst_opensearchreader SOURCES autotests/opensearchreader/tst_opensearchreader.cpp QRC autotests/opensearchreader/opensearchreader.qrc)
arktos_autotest(tst_opensearchwriter SOURCES autotests/opensearchwriter/tst_opensearchwriter.cpp QRC autotests/opensearchwriter/opensearchwriter.qrc)
arktos_autotest(tst_palette SOURCES autotests/palette/tst_palette.cpp)
arktos_autotest(tst_popupblocker SOURCES autotests/popupblocker/tst_popupblocker.cpp)
arktos_autotest(tst_privacy SOURCES autotests/privacy/tst_privacy.cpp)
arktos_autotest(tst_privatebrowsing SOURCES autotests/privatebrowsing/tst_privatebrowsing.cpp)
arktos_autotest(tst_profileavatar SOURCES autotests/profileavatar/tst_profileavatar.cpp)
arktos_autotest(tst_profilecontext SOURCES autotests/profilecontext/tst_profilecontext.cpp)
arktos_autotest(tst_profilee2e SOURCES autotests/profilee2e/tst_profilee2e.cpp)
arktos_autotest(tst_profilemanager SOURCES autotests/profilemanager/tst_profilemanager.cpp)
arktos_autotest(tst_profilemanagers SOURCES autotests/profilemanagers/tst_profilemanagers.cpp)
arktos_autotest(tst_profilemenu SOURCES autotests/profilemenu/tst_profilemenu.cpp)
arktos_autotest(tst_profilesettings SOURCES autotests/profilesettings/tst_profilesettings.cpp)
arktos_autotest(tst_profilevault SOURCES autotests/profilevault/tst_profilevault.cpp)
arktos_autotest(tst_profilewindow SOURCES autotests/profilewindow/tst_profilewindow.cpp)
arktos_autotest(tst_qrcode SOURCES autotests/qrcode/tst_qrcode.cpp)
arktos_autotest(tst_readersanitizer SOURCES autotests/readersanitizer/tst_readersanitizer.cpp QRC autotests/readersanitizer/readersanitizer.qrc)
arktos_autotest(tst_rustcontainers SOURCES autotests/rustcontainers/tst_rustcontainers.cpp)
arktos_autotest(tst_rustdownload SOURCES autotests/rustdownload/tst_rustdownload.cpp)
arktos_autotest(tst_rustevents SOURCES autotests/rustevents/tst_rustevents.cpp)
arktos_autotest(tst_rustnotes SOURCES autotests/rustnotes/tst_rustnotes.cpp)
arktos_autotest(tst_rustprofiles SOURCES autotests/rustprofiles/tst_rustprofiles.cpp)
arktos_autotest(tst_safetext SOURCES autotests/safetext/tst_safetext.cpp)
arktos_autotest(tst_sandbox SOURCES autotests/sandbox/tst_sandbox.cpp)
arktos_autotest(tst_schemehandlers SOURCES autotests/schemehandlers/tst_schemehandlers.cpp)
arktos_autotest(tst_scriptcontrol SOURCES autotests/scriptcontrol/tst_scriptcontrol.cpp)
arktos_autotest(tst_searchlineedit SOURCES autotests/searchlineedit/tst_searchlineedit.cpp)
arktos_autotest(tst_securestore SOURCES autotests/securestore/tst_securestore.cpp)
arktos_autotest(tst_settingsdialog SOURCES autotests/settingsdialog/tst_settingsdialog.cpp)
arktos_autotest(tst_singleapplication SOURCES autotests/singleapplication/tst_singleapplication.cpp)
arktos_autotest(tst_sitedecisions SOURCES autotests/sitedecisions/tst_sitedecisions.cpp)
arktos_autotest(tst_sitepanel SOURCES autotests/sitepanel/tst_sitepanel.cpp)
arktos_autotest(tst_smoke SOURCES autotests/smoke/tst_smoke.cpp)
arktos_autotest(tst_tabbar SOURCES autotests/tabbar/tst_tabbar.cpp)
arktos_autotest(tst_tabwidget SOURCES autotests/tabwidget/tst_tabwidget.cpp)
arktos_autotest(tst_tlsverify SOURCES autotests/tlsverify/tst_tlsverify.cpp)
arktos_autotest(tst_toolbarsearch SOURCES autotests/toolbarsearch/tst_toolbarsearch.cpp)
arktos_autotest(tst_torinterceptor SOURCES autotests/torinterceptor/tst_torinterceptor.cpp)
arktos_autotest(tst_tormanager SOURCES autotests/tormanager/tst_tormanager.cpp)
arktos_autotest(tst_trancolist SOURCES autotests/trancolist/tst_trancolist.cpp)
arktos_autotest(tst_updatechecker SOURCES autotests/updatechecker/tst_updatechecker.cpp)
arktos_autotest(tst_urlcleaner SOURCES autotests/urlcleaner/tst_urlcleaner.cpp)
arktos_autotest(tst_useragent SOURCES autotests/useragent/tst_useragent.cpp)
arktos_autotest(tst_edittreeview SOURCES autotests/utils/edittreeview/tst_edittreeview.cpp)
arktos_autotest(tst_languagemanager SOURCES autotests/utils/languagemanager/tst_languagemanager.cpp)
arktos_autotest(tst_lineedit SOURCES autotests/utils/lineedit/tst_lineedit.cpp)
arktos_autotest(tst_vaulte2e SOURCES autotests/vaulte2e/tst_vaulte2e.cpp)
arktos_autotest(tst_vaultengine SOURCES autotests/vaultengine/tst_vaultengine.cpp)
arktos_autotest(tst_webactionmapper SOURCES autotests/webactionmapper/tst_webactionmapper.cpp)
arktos_autotest(tst_webpage SOURCES autotests/webpage/tst_webpage.cpp)
arktos_autotest(tst_webpermissions SOURCES autotests/webpermissions/tst_webpermissions.cpp)
arktos_autotest(tst_webview SOURCES autotests/webview/tst_webview.cpp)
arktos_autotest(tst_xbel SOURCES autotests/xbel/tst_xbel.cpp)

# acprobe — freestanding rustcore C-ABI probe (no Qt).  rustcore-gated:
# with the static library present the real probe builds, otherwise the
# skip stub keeps the suite green.
set(ACPROBE_SRC ${CMAKE_SOURCE_DIR}/src/rustcore/tools/acprobe.c)
if(EXISTS ${CMAKE_SOURCE_DIR}/src/rustcore/target/release/libarktos_rustcore.a)
    add_executable(tst_acprobe ${ACPROBE_SRC})
    target_link_libraries(tst_acprobe PRIVATE
        ${CMAKE_SOURCE_DIR}/src/rustcore/target/release/libarktos_rustcore.a
        dl pthread m)
    target_include_directories(tst_acprobe PRIVATE
        ${CMAKE_SOURCE_DIR}/src/rustcore/include)
else()
    add_executable(tst_acprobe autotests/acprobe/acprobe_norust.c)
endif()
add_test(NAME tst_acprobe COMMAND tst_acprobe)
