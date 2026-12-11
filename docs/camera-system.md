# Ultimate Conversation Camera

Version 1.0.0.

## 1. Shot types

Each type has a right (R) and a left (L) version, picked separately.

| Shot | What it shows | Category | Weight (R/L) |
|---|---|---|---|
| OverShoulder | speaker past the listener's shoulder | Standard | 3 / 3 |
| ThreeQuarter | clean single, between over-the-shoulder and profile | Standard | 1 / 1 |
| Profile | speaker chest-up, side-on | Standard | 1 / 1 |
| WideOverShoulder | looser over-the-shoulder, both upper bodies | Standard | 1 / 1 |
| Long | full speaker figure from beyond the listener | Standard | 1 / 1 |
| CloseUp | speaker shoulders-up, near the eyeline | Accent | 1 / 1 |
| LowAngle | speaker chest-up, from below | Accent | 1 / 1 |
| HighAngle | speaker from above | Accent, rare | 1 / 1 |
| TwoShot | both people side-on | Pair | 1 / 1 |
| GroundLevel | both people from near the ground, looking up | Pair, rare | 1 / 1 |

## 2. Categories

| Category | Shots | Rules |
|---|---|---|
| Standard | OverShoulder, ThreeQuarter, Profile, WideOverShoulder, Long | films the speaker; general cutting rules |
| Accent | CloseUp, LowAngle, HighAngle | films the speaker; cut at the latest after **1 NPC line**, or after **4 s** while you choose |
| Pair | TwoShot, GroundLevel | films both people, so it **may stay through one change of speaker**; held at least **3 NPC lines**, or **12 s** while you choose |

**Rare** is a flag on top of a category: only picked once the conversation has had **3 cuts**, so
short exchanges stay simple.

## 3. Cutting rules

| Rule | Default |
|---|---|
| **Speaker cut:** the shot shows the person who isn't speaking | |
| **Line cut:** within the NPC's turn, every N to M lines (random), once the shot has been up the minimum time | `iCutEveryMinLines=2`, `iCutEveryMaxLines=3`, `fMinShotTime=2.5` s |
| **Timed cut:** while you read the topic list and nobody speaks, after R to S seconds (random) | `fTimedCutMin=8`, `fTimedCutMax=12` |

Choosing the next shot:

- **No repeats:** never the same type of the same person, nor its mirror.
- **30-degree rule:** staying on the same person, the camera moves at least 30° around them or
  clearly changes the shot size.
- **Fit:** clear view of the subject, not too close to the listener.
- **Safety (for developers):** every shot is held at least 1.5 s; cut when either person moves
  over 50 units; cut at once when coming back from first person; nothing fits = keep the shot, or
  fall back to the game camera turning toward the NPC.

## 4. Special cases

| Situation | Behavior |
|---|---|
| **Opening (third person)** | The game camera turns toward the NPC at `fCameraSpeed` (up to 1 s). The first shot is the view this turn ends on, with no cut. |
| **First person** | No shots: a zoom that frames the NPC (`u1stZoom`) and a lock-on that keeps them centered. |
| **Barter, container (e.g. trading with a follower) or training menu open over the conversation** | No cuts; the shot holds and its timers pause, then carry on when the menu closes. |
| **Topic list** (`bHideDialogueMenu=1`) | Hidden while the NPC speaks, shown on your turn. |
| **Letterbox** (`bLetterBox`, off by default) | Black bars while talking; can move HUD notifications (`bEnableHUDMessagePositioning`). |

## 5. Kinds of conversation

| Conversation | Third person |
|---|---|
| Human or humanoid NPC | all shots |
| Creature with a head (e.g. a dog) | all shots that fit its size |
| Dragon (any flying actor) | no shots: game camera turning toward it (`uDragonZoom`) |
| Too close or too far apart (under 40 or over 400 units) | no shots: game camera turning toward the NPC |
| Mount, carriage, beast form, non-actor | vanilla camera (also in first person) |
| View turned off (`bDisableInFirstPerson` / `bDisableInThirdPerson`) | vanilla camera in that view |

## 6. Motion and variation within a shot

| Shot | Move after the cut |
|---|---|
| OverShoulder | push in 6% over 9 s |
| WideOverShoulder | push in 8% over 10 s |
| ThreeQuarter | push in 7% over 9 s |
| CloseUp | push in 10% over 6 s |
| Profile | orbit 6° toward the eyeline (more face) over 9 s |
| TwoShot | orbit 6°, either way, over 10 s |
| Long | rise 15 units over 10 s |
| GroundLevel | rise 12 units over 10 s |
| LowAngle, HighAngle | locked |

- **Variation:** every cut places its shot a little differently: up to ±5° around, ±10% distance
  (the lens follows, so the framing stays the same) and ±5 units in height.
- Strengths: `fCameraMotion` and `fShotVariation` (1 = default, 0 = off).

## 7. Compatibility notes

- **Load order:** keep the file name `000_UltimateConversationCamera.dll`; it must load before
  other SKSE plugins (see `bugs-and-future-work.md`).
- **SmoothCam:** set its dialogue mode to Disabled. A small snap on the first frame of a
  conversation is SmoothCam handing the camera back.
- Recommended: the "disable camera fade" option of an engine-fixes mod.
- Head tracking: `bHeadTracking`, `bConversationHT` (set the latter to 0 if another head-tracking
  mod should drive it).
- `bDebug=1` writes every cut, its reason and skipped shots to the console and to the log
  `My Games\Skyrim Special Edition\SKSE\Ultimate Conversation Camera.log`, and re-reads the INI at
  each conversation.
