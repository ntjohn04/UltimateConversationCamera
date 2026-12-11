# Ultimate Conversation Camera

An SKSE plugin for Skyrim Special Edition 1.7.104 that films conversations: cinematic third-person
shots that cut with the dialogue and move gently within each shot, and a zoom with lock-on toward
the NPC in first person. Settings are in `SKSE\Plugins\UltimateConversationCamera.ini`.

## Credits

- **Alternate Conversation Camera (ACC)** by NasGorTelorCeplok: the original mod this is built
  on (opening turn, lock-on, zoom, letterbox, head tracking, topic hiding).
- Fixes ported from the ACC community: ciathyza (ACC Plus, HUD flag), mwilsnd (crash fix when the
  target is removed mid-conversation), derickso (topics not showing with bHideDialogueMenu).
- Improved ACC by MaskedRPGFan: the per-view disable and default FOV ideas.
- The variety of shots, cutting and in-shot motion were inspired by the behavior of Cinematic
  Conversation Camera; UCC's implementation is its own.

## Building

Requirements: Visual Studio 2022 or newer (C++ desktop workload, v145 toolset or edit `build.ps1`),
Windows 10 SDK, and the SKSE64 2.3.1 source (`common`, `skse64`, `skse64_common` folders next to
the solution; xbyak is included with SKSE).

```powershell
.\build.ps1                      # Release x64 -> x64\Release\000_UltimateConversationCamera.dll
.\package.ps1 -Name UCC-1.0.0    # MO2-installable archive in ..\dist
```

`build.ps1` turns SKSE's post-build copy off, so nothing is written outside this folder.
`tools\check-patterns.ps1 -Exe <SkyrimSE.exe>` checks every byte pattern offline against a game
executable (useful after a game update).
