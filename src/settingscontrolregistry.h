/*
 * Copyright 2026 Arktos Browser - IT-Space
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA  02110-1301  USA
 */

#ifndef SETTINGSCONTROLREGISTRY_H
#define SETTINGSCONTROLREGISTRY_H

#include "settings.h"

#include <qcoreapplication.h>
#include <qstring.h>

namespace SettingsControlRegistry {

struct Entry {
    SettingsDialog::Page page;
    const char *objectName;
    const char *label;
    const char *group;
    const char *keywords;
    bool advanced;
};

inline constexpr Entry entries[] = {
    {SettingsDialog::GeneralPage, "startupLastSessionRadio",
     QT_TR_NOOP("Start where you left off"), QT_TR_NOOP("Startup"),
     QT_TR_NOOP("restore previous session reopen tabs windows startup"), false},
    {SettingsDialog::GeneralPage, "startupPagesEdit",
     QT_TR_NOOP("Startup pages"), QT_TR_NOOP("Startup"),
     QT_TR_NOOP("specific pages urls startup open"), false},
    {SettingsDialog::GeneralPage, "homeLineEdit",
     QT_TR_NOOP("Homepage"), QT_TR_NOOP("Homepage"),
     QT_TR_NOOP("home page start url website"), false},
    {SettingsDialog::GeneralPage, "languageCombo",
     QT_TR_NOOP("Application language"), QT_TR_NOOP("Language"),
     QT_TR_NOOP("display language localization locale translate"), false},

    {SettingsDialog::SearchPage, "engineTree",
     QT_TR_NOOP("Manage search engines"), QT_TR_NOOP("Manage Search Engines"),
     QT_TR_NOOP("engine add remove edit nickname keyword default private image"), true},
    {SettingsDialog::SearchPage, "defaultEngineCombo",
     QT_TR_NOOP("Default search engine"), QT_TR_NOOP("Search Engines"),
     QT_TR_NOOP("default engine search provider"), false},
    {SettingsDialog::SearchPage, "privateEngineCombo",
     QT_TR_NOOP("Private window search engine"), QT_TR_NOOP("Search Engines"),
     QT_TR_NOOP("private incognito tor engine search provider"), false},
    {SettingsDialog::SearchPage, "imageEngineCombo",
     QT_TR_NOOP("Image search engine"), QT_TR_NOOP("Search Engines"),
     QT_TR_NOOP("image photo picture reverse search engine"), false},
    {SettingsDialog::SearchPage, "searchEngineFallback",
     QT_TR_NOOP("Search from the address bar"), QT_TR_NOOP("Search"),
     QT_TR_NOOP("fallback url invalid typed text address field search"), false},
    {SettingsDialog::SearchPage, "searchFieldRadio",
     QT_TR_NOOP("Dedicated search field"), QT_TR_NOOP("Search Field"),
     QT_TR_NOOP("address bar toolbar search box text field"), false},
    {SettingsDialog::SearchPage, "suggestInAddressFieldCheck",
     QT_TR_NOOP("Address bar suggestions"), QT_TR_NOOP("Search Suggestions"),
     QT_TR_NOOP("autocomplete suggest keyword privacy"), false},
    {SettingsDialog::SearchPage, "shortcutBookmarksCheck",
     QT_TR_NOOP("Bookmark nickname shortcut"), QT_TR_NOOP("Nickname Shortcuts"),
     QT_TR_NOOP("nickname shortcut bookmarks history tabs scoped completion"), false},

    {SettingsDialog::AppearancePage, "themePicker",
     QT_TR_NOOP("Theme"), QT_TR_NOOP("Theme & Colors"),
     QT_TR_NOOP("color scheme light dark day night"), false},
    {SettingsDialog::AppearancePage, "iconThemeCombo",
     QT_TR_NOOP("Icon set"), QT_TR_NOOP("Theme & Colors"),
     QT_TR_NOOP("icons toolbar theme tabler breeze adwaita"), false},
    {SettingsDialog::AppearancePage, "forceDarkMode",
     QT_TR_NOOP("Dark mode for web pages"), QT_TR_NOOP("Theme & Colors"),
     QT_TR_NOOP("night websites colors invert"), false},
    {SettingsDialog::AppearancePage, "standardFontButton",
     QT_TR_NOOP("Standard font"), QT_TR_NOOP("Fonts"),
     QT_TR_NOOP("font typeface text serif sans typography"), false},
    {SettingsDialog::AppearancePage, "sidebarDockArea",
     QT_TR_NOOP("Sidebar position"), QT_TR_NOOP("Sidebar"),
     QT_TR_NOOP("sidebar panel left right dock position"), false},

    {SettingsDialog::PrivacyPage, "securityLevelSlider",
     QT_TR_NOOP("Security level"), QT_TR_NOOP("Security Level"),
     QT_TR_NOOP("protection privacy safety standard safer safest tracking"), false},
    {SettingsDialog::PrivacyPage, "appLockEnabled",
     QT_TR_NOOP("Require PIN on startup"), QT_TR_NOOP("App Lock"),
     QT_TR_NOOP("app lock pin startup password authentication privacy"), false},
    {SettingsDialog::PrivacyPage, "appLockWhen",
     QT_TR_NOOP("When to lock"), QT_TR_NOOP("App Lock"),
     QT_TR_NOOP("app lock startup idle timeout authentication"), false},
    {SettingsDialog::PrivacyPage, "appLockIdleMinutes",
     QT_TR_NOOP("Lock after minutes idle"), QT_TR_NOOP("App Lock"),
     QT_TR_NOOP("app lock idle timeout minutes authentication"), false},
    {SettingsDialog::PrivacyPage, "appLockBiometric",
     QT_TR_NOOP("Unlock with Touch ID"), QT_TR_NOOP("App Lock"),
     QT_TR_NOOP("app lock touch id biometric fingerprint authentication macos"), false},
    {SettingsDialog::PrivacyPage, "adblockEngineCombo",
     QT_TR_NOOP("Content blocker engine"), QT_TR_NOOP("Advanced Content Blocking"),
     QT_TR_NOOP("ads advertising tracker filter easylist brave ublock"), true},
    {SettingsDialog::PrivacyPage, "blockPopupWindows",
     QT_TR_NOOP("Block pop-up windows"), QT_TR_NOOP("Content Blocking"),
     QT_TR_NOOP("popup pop-up windows blocked"), false},
    {SettingsDialog::PrivacyPage, "filterTrackingCookiesCheckbox",
     QT_TR_NOOP("Filter tracking cookies"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("cookies tracking third party privacy"), false},
    {SettingsDialog::PrivacyPage, "blockThirdPartyCookies",
     QT_TR_NOOP("Block third-party cookies"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("cookies embedded trackers cross-site"), false},
    {SettingsDialog::PrivacyPage, "acceptCombo",
     QT_TR_NOOP("Cookie acceptance"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("accept reject cookies policy session"), false},
    {SettingsDialog::PrivacyPage, "cookiesButton",
     QT_TR_NOOP("Manage cookies and exceptions"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("cookies exceptions site data manage stored"), false},
    {SettingsDialog::PrivacyPage, "expireHistory",
     QT_TR_NOOP("History retention"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("expire delete history retention days browsing data"), false},
    {SettingsDialog::PrivacyPage, "clearOnExit",
     QT_TR_NOOP("Clear browsing data on exit"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("delete erase history cookies cache site data quit close"), false},
    {SettingsDialog::PrivacyPage, "enableJavascript",
     QT_TR_NOOP("Enable JavaScript"), QT_TR_NOOP("Site Compatibility"),
     QT_TR_NOOP("javascript scripts compatibility breakage safest"), true},
    {SettingsDialog::PrivacyPage, "webrtcProtection",
     QT_TR_NOOP("Prevent WebRTC IP leaks"), QT_TR_NOOP("Advanced Network Hardening"),
     QT_TR_NOOP("webrtc ip address leak network privacy"), true},
    {SettingsDialog::PrivacyPage, "secureDnsMode",
     QT_TR_NOOP("Secure DNS"), QT_TR_NOOP("Advanced Network Hardening"),
     QT_TR_NOOP("dns over tls https secure resolver provider"), true},
    {SettingsDialog::PrivacyPage, "dnsPrefetch",
     QT_TR_NOOP("DNS prefetching"), QT_TR_NOOP("Advanced Network Hardening"),
     QT_TR_NOOP("dns prefetch network prediction privacy"), true},
    {SettingsDialog::PrivacyPage, "blockPings",
     QT_TR_NOOP("Block tracking pings"), QT_TR_NOOP("Advanced Network Hardening"),
     QT_TR_NOOP("ping beacon tracking upload hyperlink auditing"), true},
    {SettingsDialog::PrivacyPage, "blockRemoteFonts",
     QT_TR_NOOP("Limit remote fonts"), QT_TR_NOOP("Advanced Network Hardening"),
     QT_TR_NOOP("remote fonts download fingerprinting privacy"), true},
    {SettingsDialog::PrivacyPage, "blockThirdPartyWebSockets",
     QT_TR_NOOP("Block third-party WebSockets"), QT_TR_NOOP("Advanced Network Hardening"),
     QT_TR_NOOP("websocket websockets third party network privacy"), true},
    {SettingsDialog::PrivacyPage, "urlCleaning",
     QT_TR_NOOP("Clean tracking links"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("url tracking parameters utm cleaner links privacy"), true},
    {SettingsDialog::PrivacyPage, "gpcSignal",
     QT_TR_NOOP("Send Global Privacy Control"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("gpc sec-gpc do not sell privacy signal header"), true},
    {SettingsDialog::PrivacyPage, "reportUtcTimezone",
     QT_TR_NOOP("Report UTC timezone"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("timezone utc fingerprinting privacy"), true},
    {SettingsDialog::PrivacyPage, "normalizeAcceptLanguage",
     QT_TR_NOOP("Normalize Accept-Language"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("accept language locale fingerprinting privacy"), true},
    {SettingsDialog::PrivacyPage, "fingerprintProtection",
     QT_TR_NOOP("Spoof canvas and WebGL fingerprints"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("fingerprinting canvas webgl tracking spoofing"), true},
    {SettingsDialog::PrivacyPage, "pdfViewer",
     QT_TR_NOOP("Built-in PDF viewer"), QT_TR_NOOP("PDF Documents"),
     QT_TR_NOOP("pdf documents viewer sanitize safe"), true},
    {SettingsDialog::PrivacyPage, "pdfSanitize",
     QT_TR_NOOP("Sanitize PDFs before viewing"), QT_TR_NOOP("PDF Documents"),
     QT_TR_NOOP("pdf sanitize javascript documents safe viewer"), true},

    {SettingsDialog::TabSettingsPage, "tabHoverPreviews",
     QT_TR_NOOP("Show tab previews on hover"), QT_TR_NOOP("Tab Behavior"),
     QT_TR_NOOP("tab hover preview thumbnail tooltip"), false},
    {SettingsDialog::TabSettingsPage, "openLinksFromAppsIn",
     QT_TR_NOOP("Open links from applications"), QT_TR_NOOP("Opening links"),
     QT_TR_NOOP("external links applications new tab window target"), false},

    {SettingsDialog::ProxyPage, "proxyType",
     QT_TR_NOOP("Proxy type"), QT_TR_NOOP("Proxy server"),
     QT_TR_NOOP("network proxy socks http vpn host port"), false},
    {SettingsDialog::ProxyPage, "proxyHostName",
     QT_TR_NOOP("Proxy server address"), QT_TR_NOOP("Proxy server"),
     QT_TR_NOOP("proxy host server address port network"), false},
    {SettingsDialog::ProxyPage, "networkCache",
     QT_TR_NOOP("Network cache"), QT_TR_NOOP("Network cache"),
     QT_TR_NOOP("cache size disk network performance"), false},

    {SettingsDialog::AutoFillPage, "autoFillPasswordFormsCheckBox",
     QT_TR_NOOP("Autofill password forms"), QT_TR_NOOP("Passwords & Autofill"),
     QT_TR_NOOP("password forms autofill login"), false},
    {SettingsDialog::AutoFillPage, "credentialPassphraseButton",
     QT_TR_NOOP("Master passphrase"), QT_TR_NOOP("Saved Passwords"),
     QT_TR_NOOP("passwords passphrase lock credentials master"), false},
    {SettingsDialog::AutoFillPage, "addressesList",
     QT_TR_NOOP("Saved addresses"), QT_TR_NOOP("Addresses"),
     QT_TR_NOOP("addresses autofill forms edit remove"), false},

    {SettingsDialog::AdvancedPage, "renderEngineCombo",
     QT_TR_NOOP("Rendering engine"), QT_TR_NOOP("Rendering Engine"),
     QT_TR_NOOP("engine webengine servo compatibility backend"), true},
    {SettingsDialog::AdvancedPage, "userStyleSheet",
     QT_TR_NOOP("Custom stylesheet"), QT_TR_NOOP("Custom Stylesheet"),
     QT_TR_NOOP("css style sheet user styles advanced customize"), true},

    {SettingsDialog::ExtensionsPage, "extensionsTree",
     QT_TR_NOOP("Manage extensions"), QT_TR_NOOP("Extensions"),
     QT_TR_NOOP("extension addon add-on enable disable remove update"), false},
    {SettingsDialog::ExtensionsPage, "extensionAutoUpdateCheck",
     QT_TR_NOOP("Automatic extension updates"), QT_TR_NOOP("Extensions"),
     QT_TR_NOOP("extension updates automatic background"), false},

    {SettingsDialog::ContainersPage, "containersList",
     QT_TR_NOOP("Containers"), QT_TR_NOOP("Containers"),
     QT_TR_NOOP("container isolate identity site always open"), false},
    {SettingsDialog::ContainersPage, "containerDisplayCombo",
     QT_TR_NOOP("Container tab display"), QT_TR_NOOP("Containers"),
     QT_TR_NOOP("container tabs display chips two-level strip"), false},

    {SettingsDialog::DownloadsPage, "downloadAsk",
     QT_TR_NOOP("Ask where to save downloads"), QT_TR_NOOP("Downloads"),
     QT_TR_NOOP("download destination folder save files"), false},
    {SettingsDialog::DownloadsPage, "downloadDestination",
     QT_TR_NOOP("Download destination"), QT_TR_NOOP("Downloads"),
     QT_TR_NOOP("download folder directory save files path"), false},
    {SettingsDialog::DownloadsPage, "downloadsLocation",
     QT_TR_NOOP("Download folder"), QT_TR_NOOP("Downloads"),
     QT_TR_NOOP("download folder directory path save files"), false},
    {SettingsDialog::DownloadsPage, "downloadCleanupCombo",
     QT_TR_NOOP("Finished downloads cleanup"), QT_TR_NOOP("Downloads"),
     QT_TR_NOOP("download history list cleanup finished remove exit"), false},
    {SettingsDialog::DownloadsPage, "downloadEngineCombo",
     QT_TR_NOOP("Download engine"), QT_TR_NOOP("Advanced Download Engine"),
     QT_TR_NOOP("download engine accelerated rust connections parallel segments"), true},

    {SettingsDialog::PerformancePage, "hardwareAccel",
     QT_TR_NOOP("Hardware acceleration"), QT_TR_NOOP("Performance"),
     QT_TR_NOOP("gpu graphics acceleration rendering performance"), false},
    {SettingsDialog::PerformancePage, "disableGpuCompositing",
     QT_TR_NOOP("GPU compositing workaround"), QT_TR_NOOP("Performance"),
     QT_TR_NOOP("gpu compositing crash workaround software rendering"), true},
    {SettingsDialog::PerformancePage, "memorySaverBalanced",
     QT_TR_NOOP("Memory saver"), QT_TR_NOOP("Memory Saver"),
     QT_TR_NOOP("memory ram inactive tabs suspend balanced"), false},
    {SettingsDialog::PerformancePage, "energySaverNever",
     QT_TR_NOOP("Energy saver"), QT_TR_NOOP("Energy Saver"),
     QT_TR_NOOP("energy battery power saver laptop"), false},
    {SettingsDialog::PerformancePage, "prefetchResources",
     QT_TR_NOOP("Prefetch resources"), QT_TR_NOOP("Performance"),
     QT_TR_NOOP("prefetch network prediction performance privacy"), false},

    {SettingsDialog::SyncPage, "manageProfilesButton",
     QT_TR_NOOP("Manage profiles"), QT_TR_NOOP("Profiles"),
     QT_TR_NOOP("profiles identity separate browsing vault password manager"), false},
    {SettingsDialog::SyncPage, "vaultAutoLockCheck",
     QT_TR_NOOP("Lock profile vault automatically"), QT_TR_NOOP("Profiles"),
     QT_TR_NOOP("vault lock encrypted profile password idle close"), false},
};

inline QString label(const Entry &entry)
{
    return QCoreApplication::translate("SettingsControlRegistry", entry.label);
}

inline QString group(const Entry &entry)
{
    return QCoreApplication::translate("SettingsControlRegistry", entry.group);
}

inline QString keywords(const Entry &entry)
{
    return QCoreApplication::translate("SettingsControlRegistry",
                                       entry.keywords);
}

inline QString objectName(const Entry &entry)
{
    return QLatin1String(entry.objectName);
}

inline QString matchText(const Entry &entry)
{
    return label(entry) + QLatin1Char(' ') + group(entry)
        + QLatin1Char(' ') + keywords(entry) + QLatin1Char(' ')
        + objectName(entry);
}

} // namespace SettingsControlRegistry

#endif // SETTINGSCONTROLREGISTRY_H
