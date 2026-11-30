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
    {SettingsDialog::GeneralPage, "homeLineEdit",
     QT_TR_NOOP("Homepage"), QT_TR_NOOP("Homepage"),
     QT_TR_NOOP("home page start url website"), false},
    {SettingsDialog::GeneralPage, "languageCombo",
     QT_TR_NOOP("Application language"), QT_TR_NOOP("Language"),
     QT_TR_NOOP("display language localization locale translate"), false},

    {SettingsDialog::SearchPage, "engineTree",
     QT_TR_NOOP("Manage search engines"), QT_TR_NOOP("Search Engines"),
     QT_TR_NOOP("engine add remove edit nickname keyword default private image"), false},
    {SettingsDialog::SearchPage, "searchFieldRadio",
     QT_TR_NOOP("Dedicated search field"), QT_TR_NOOP("Search Field"),
     QT_TR_NOOP("address bar toolbar search box text field"), false},
    {SettingsDialog::SearchPage, "suggestInAddressFieldCheck",
     QT_TR_NOOP("Address bar suggestions"), QT_TR_NOOP("Search Suggestions"),
     QT_TR_NOOP("autocomplete suggest keyword privacy"), false},

    {SettingsDialog::AppearancePage, "themePicker",
     QT_TR_NOOP("Theme"), QT_TR_NOOP("Appearance"),
     QT_TR_NOOP("color scheme light dark day night"), false},
    {SettingsDialog::AppearancePage, "forceDarkMode",
     QT_TR_NOOP("Dark mode for web pages"), QT_TR_NOOP("Appearance"),
     QT_TR_NOOP("night websites colors invert"), false},

    {SettingsDialog::PrivacyPage, "securityLevelSlider",
     QT_TR_NOOP("Security level"), QT_TR_NOOP("Security Level"),
     QT_TR_NOOP("protection privacy safety standard safer safest tracking"), false},
    {SettingsDialog::PrivacyPage, "adblockEngineCombo",
     QT_TR_NOOP("Content blocker engine"), QT_TR_NOOP("Content Blocking"),
     QT_TR_NOOP("ads advertising tracker filter easylist brave ublock"), false},
    {SettingsDialog::PrivacyPage, "blockPopupWindows",
     QT_TR_NOOP("Block pop-up windows"), QT_TR_NOOP("Content Blocking"),
     QT_TR_NOOP("popup pop-up windows blocked"), false},
    {SettingsDialog::PrivacyPage, "filterTrackingCookiesCheckbox",
     QT_TR_NOOP("Filter tracking cookies"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("cookies tracking third party privacy"), false},
    {SettingsDialog::PrivacyPage, "blockThirdPartyCookies",
     QT_TR_NOOP("Block third-party cookies"), QT_TR_NOOP("Cookies"),
     QT_TR_NOOP("cookies embedded trackers cross-site"), false},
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
    {SettingsDialog::PrivacyPage, "urlCleaning",
     QT_TR_NOOP("Clean tracking links"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("url tracking parameters utm cleaner links privacy"), true},
    {SettingsDialog::PrivacyPage, "gpcSignal",
     QT_TR_NOOP("Send Global Privacy Control"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("gpc sec-gpc do not sell privacy signal header"), true},
    {SettingsDialog::PrivacyPage, "fingerprintProtection",
     QT_TR_NOOP("Spoof canvas and WebGL fingerprints"), QT_TR_NOOP("Fingerprint Resistance"),
     QT_TR_NOOP("fingerprinting canvas webgl tracking spoofing"), true},
    {SettingsDialog::PrivacyPage, "pdfViewer",
     QT_TR_NOOP("Built-in PDF viewer"), QT_TR_NOOP("PDF Documents"),
     QT_TR_NOOP("pdf documents viewer sanitize safe"), true},

    {SettingsDialog::ProxyPage, "proxyType",
     QT_TR_NOOP("Proxy type"), QT_TR_NOOP("Proxy server"),
     QT_TR_NOOP("network proxy socks http vpn host port"), false},
    {SettingsDialog::ProxyPage, "networkCache",
     QT_TR_NOOP("Network cache"), QT_TR_NOOP("Network cache"),
     QT_TR_NOOP("cache size disk network performance"), false},

    {SettingsDialog::AutoFillPage, "autoFillPasswordFormsCheckBox",
     QT_TR_NOOP("Autofill password forms"), QT_TR_NOOP("Passwords & Autofill"),
     QT_TR_NOOP("password forms autofill login"), false},
    {SettingsDialog::AutoFillPage, "credentialPassphraseButton",
     QT_TR_NOOP("Master passphrase"), QT_TR_NOOP("Saved Passwords"),
     QT_TR_NOOP("passwords passphrase lock credentials master"), false},

    {SettingsDialog::AdvancedPage, "renderEngineCombo",
     QT_TR_NOOP("Rendering engine"), QT_TR_NOOP("Rendering Engine"),
     QT_TR_NOOP("engine webengine servo compatibility backend"), true},

    {SettingsDialog::ContainersPage, "containersList",
     QT_TR_NOOP("Containers"), QT_TR_NOOP("Containers"),
     QT_TR_NOOP("container isolate identity site always open"), false},

    {SettingsDialog::DownloadsPage, "downloadAsk",
     QT_TR_NOOP("Ask where to save downloads"), QT_TR_NOOP("Downloads"),
     QT_TR_NOOP("download destination folder save files"), false},
    {SettingsDialog::DownloadsPage, "downloadDestination",
     QT_TR_NOOP("Download destination"), QT_TR_NOOP("Downloads"),
     QT_TR_NOOP("download folder directory save files path"), false},

    {SettingsDialog::PerformancePage, "hardwareAccel",
     QT_TR_NOOP("Hardware acceleration"), QT_TR_NOOP("Performance"),
     QT_TR_NOOP("gpu graphics acceleration rendering performance"), false},
    {SettingsDialog::PerformancePage, "memorySaverBalanced",
     QT_TR_NOOP("Memory saver"), QT_TR_NOOP("Memory Saver"),
     QT_TR_NOOP("memory ram inactive tabs suspend balanced"), false},
    {SettingsDialog::PerformancePage, "prefetchResources",
     QT_TR_NOOP("Prefetch resources"), QT_TR_NOOP("Performance"),
     QT_TR_NOOP("prefetch network prediction performance privacy"), false},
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
