// Appended after betterfox.js (vendored verbatim). Update it with:
//   curl -sL https://raw.githubusercontent.com/yokoffing/Betterfox/main/user.js -o ~/dots/mac/home/dot_config/firefox/betterfox.js
user_pref("browser.startup.page", 3);
user_pref("browser.sessionstore.restore_pinned_tabs_on_demand", true);

// prefs.js holds explicit "available" values, which beat Betterfox's "blocked" default
user_pref("browser.ai.control.sidebarChatbot", "blocked");
user_pref("browser.ai.control.linkPreviewKeyPoints", "blocked");

// Betterfox disables the disk cache for privacy; keep it for faster repeat loads
user_pref("browser.cache.disk.enable", true);

// Use overlay scrollbars that disappear when scrolling stops.
user_pref("ui.useOverlayScrollbars", 1);

// 2 = follow macOS appearance live; the default (3) follows the Firefox theme, which can pin sites to one mode
user_pref("layout.css.prefers-color-scheme.content-override", 2);
