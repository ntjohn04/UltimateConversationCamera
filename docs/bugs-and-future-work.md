# Bugs and future work

## Load order: UCC must load before other SKSE plugins

**Problem.** UCC keeps ACC's setup code. That code finds its hook points by reading game code and
`call` targets from live memory when the game starts. If another plugin has already patched one of
those spots, UCC reads the other plugin's patch instead of the game's code. Then it either fails to
start ("unknown pattern") or jumps to a wrong address and crashes in dialogue. Separately, ACC
decodes `call` offsets as unsigned, so any target below SkyrimSE.exe (such as SKSE's trampoline
pool) comes out wrong.

SKSE loads plugins alphabetically, and ACC was named `AlternateConversationCamera.dll`, so it
loaded early. When we renamed it to `UltimateConversationCamera.dll`, UCC started loading after
44 other plugins and broke. **Current workaround:** the DLL is named
`000_UltimateConversationCamera.dll`, so it loads first.

**Possible true fixes (pick one):**

1. **Do the setup in SKSE's preload stage.** Scan and hook in `SKSEPlugin_Preload`,
   which runs before any normal plugin loads (SKSE notes that game and SKSE features are limited
   there, so this needs checking). The code stays the same, only when it runs changes, and the
   DLL can drop the `000_` prefix.
2. **Make UCC safe to load in any order.** Read patterns and `call` targets from the unmodified
   SkyrimSE.exe image on disk instead of live memory. Check each hook site before writing, and
   never overwrite another plugin's hook. Fix the rel32 decode to be signed.
