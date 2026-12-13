# Changelog

## 0.8.3 - 2026-12-13

- Spotify shows a distinct playback badge beside the album cover in compact and expanded views.
- The timer ruler, armed alarm and stopwatch laps have subtle motion when the Clock panel is visible.
- The minimized edge tab has a clearer handle and smoother transitions across displays.
- Use the ZIP installer to start Floatlet with Windows. Existing installations retain their startup choice unless you pass -EnableStartup.

## 0.8.2 - 2026-11-04

- The draey.dev credit opens the creator portfolio from the island, desktop settings and website.

## 0.8.1 - 2026-11-01

- Choose Automatic, Music, Timer, Stopwatch or Calls in Settings > Island activity. The same selection controls the pill, artwork and click actions.
- Decide whether incoming calls can interrupt your preferred activity. Finished timers and alarms still alert you.
- Set exact hours, minutes and seconds inside the island, with keyboard entry, arrows, scrolling and clear start/cancel actions.
- Running timers show a remaining-time ring, finish time and pause/resume controls. Durations over an hour use hours:minutes:seconds.
- Stopwatch start stays in the panel, with precise lap splits, a moving minute subdial and clear start/stop colours.
- Clock animation only runs while visible. Hidden stopwatch timing uses elapsed time without a background frame loop.
- Website clock preview and download links updated with the desktop release.

## 0.8.0 - 2026-10-28

- Refined native Search with borderless icons, keyboard selection and bounded local indexing.
- Added a standalone settings window and custom timer controls.
- Updated the island presentation and bundled fonts.
- Rebuilt public packages without personal source-folder paths, with draey.dev credits.
- Remains a free, account-free, unsigned x64 preview. Call controls and multi-monitor behavior still depend on the device and app.

## 0.7.0 - Native Search and refreshed island

- Add the local Search experience, app-first results, customizable shortcut, file actions and optional Everything provider.
- Add a new Floatlet icon and refine the timer ruler, analog stopwatch and alert animation.
- Show the microphone app's own icon when Windows exposes its process, including supported call apps.
- Keep caller identity, answer, deafen and hang-up in the call app because a microphone session does not expose those controls.

## 0.6.3 - Clearer call controls

- Replace the duplicate microphone glyph with a headset symbol and keep one mute control.
- Rename the saved preference to Show calls. Turning it off immediately hides microphone activity and disables monitoring.
- Add Open call app for native participant, disconnect and deafen controls. Direct Discord participant names, disconnect and deafen remain unavailable without an approved integration.

## 0.6.2 - Calendar connection errors

- Show rejected calendar links explicitly instead of displaying an empty day as though sync succeeded.
- Distinguish unavailable feeds from successfully loaded calendars with no events.
- Clarify that private Google calendars require the Secret iCal address.

## 0.6.1 - App icons and multiple calendars

- Use the Windows app logo when a media session supplies no artwork, with a music-note fallback instead of the Floatlet capsule logo.
- Connect up to eight Google Calendar subscription links with individual add/remove controls and encrypted local storage.
- Merge calendar events chronologically, filter duplicate occurrences and continue syncing healthy feeds when another feed is offline.
- Preserve existing single-calendar subscriptions and five-minute reminders.

## 0.6.0 - Persistent alerts and calendar reminders

- Icon-only music is slightly wider (84 DIP), with the same small waveform.
- Alarm and timer alerts ring until Dismiss is pressed inside Clock. Opening the pill, leaving it or pressing Escape does not dismiss them. Alert icons shake briefly every few seconds and respect reduced motion.
- Camera and calendar icons distinguish notifications. Alerts expand then return to a compact active state.
- Google Calendar subscriptions refresh about once per minute. Upcoming timed events show a reminder within five minutes of their start, once per occurrence per app session. Google feed publication delays still apply; offline data does not trigger new reminders.
- Guided calendar setup and Ctrl+Shift+F12 open shortcut to avoid the previous Flow Launcher conflict.
- Main website download is now the standalone Floatlet.exe. The ZIP with installation scripts remains available.
- Explicit installer option -EnableStartup enables Windows startup for upgrades while preserving app settings.

## 0.5.0 - Clocks and quiet motion

- Running stopwatch stays visible in the compact island. Timer completion and alarms expand into a notification and play a dismissible chime.
- Compact music uses a softly smoothed audio-level waveform with a 12 DIP maximum height and muted lavender color. It does not record audio or grow the capsule.
- Larger hover playback targets, screenshot-copy notifications and a subtle settings credit.
- Published the Floatlet website with downloads, guides and an interactive sample island.
- Windows 11 x64 release for Intel and AMD PCs, also usable through Windows 11 ARM emulation. This is not restricted to Surface hardware. Hardware-specific controls remain conditional.

## 0.4.0 - Floatlet

- Renamed the app, executable, shortcuts and public project to Floatlet.
- Kept existing settings, calendar credentials, tray references and startup preferences during upgrades.
- Replaced the idle label with a minimal black pill and handled shortcut conflicts without a startup popup.
- Retained music controls, tray, timers, preferences and read-only calendar integration from 0.3.0.

## 0.3.0

Added quick timers, nearby Wi-Fi, in-island preferences, calendar subscriptions, microphone activity controls and rendering reuse.

Limits: Night light, Bluetooth pairing, projection and energy saver use Windows interfaces. Caller identity, photos, answering and ending calls are not implemented. AirPods battery and charging are not reported. Calendar recurrence support is partial. Timers require a running app. Full custom-control accessibility and verified 120 Hz frame pacing remain unfinished.
