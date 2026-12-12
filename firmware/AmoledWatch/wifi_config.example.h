// ============================================================================
// wifi_config.example.h  -  TEMPLATE, safe to commit
// ----------------------------------------------------------------------------
// 1. Copy this file to "wifi_config.h" in the same folder.
// 2. Fill in your own network name and password below.
// 3. wifi_config.h is listed in .gitignore, so your credentials never
//    end up on GitHub.
//
// WiFi is used only for a short moment to sync the clock over NTP,
// then it is switched off again to save battery.
// ============================================================================
#pragma once

const char *WIFI_SSID     = "YOUR_WIFI_SSID";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// NTP server used for time sync
const char *NTP_SERVER    = "pool.ntp.org";

// POSIX time zone string (default: Central European Time with DST).
// Find yours here: https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
const char *TZ_INFO       = "CET-1CEST,M3.5.0,M10.5.0/3";
