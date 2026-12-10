# Ultimate Conversation Camera: how the camera works

Version 1.0.0-rc1. Values are the shipped defaults (INI names in `code`).

## 1. Shot types

Each type has a right and a left version, picked separately. Right/left is the side of the line
between the two people the camera is on, seen from the listener (for both-people shots: seen from
the player). "Subject" is whoever is speaking; "listener" is the other person.

| Shot | What it shows | Category | Weight (R/L) |
|---|---|---|---|
| OverShoulder | the speaker past the listener's shoulder | Standard | 3 / 3 |
| ThreeQuarter | clean single, between over-the-shoulder and profile | Standard | 1 / 1 |
| Profile | the speaker chest-up, side-on | Standard | 1 / 1 |
| WideOverShoulder | looser over-the-shoulder, both upper bodies | Standard | 1 / 1 |
| Long | the speaker full figure, from beyond the listener | Standard | 1 / 1 |
| CloseUp | the speaker shoulders-up, near the eyeline | Accent | 1 / 1 |
| LowAngle | the speaker chest-up, from below | Accent | 1 / 1 |
| HighAngle | the speaker from above | Accent, rare (after 3 cuts) | 1 / 1 |
| TwoShot | both people side-on | Pair | 1 / 1 |
| GroundLevel | both people from near the ground, looking up | Pair, rare (after 4 cuts) | 1 / 1 |

Weights (`iShot<Type><Side>`) are relative pick chances; 0 removes a type.

## 2. Categories

The rules group shots by **who is in the shot** and **how long they last**:

| Category | Shots | What's different |
|---|---|---|
| Standard | OverShoulder, ThreeQuarter, Profile, WideOverShoulder, Long | films the speaker; follows the general cutting rules (section 4) |
| Accent | CloseUp, LowAngle, HighAngle | films the speaker, but briefly: cut at the latest after **1 NPC line**, or after **4 s** while you choose |
| Pair | TwoShot, GroundLevel | films both people; belongs to neither, so it **may stay through one change of speaker**, and cuts at the next |

**Rare** is a flag on top of a category: the shot can only be picked after a number of cuts in the
same conversation (HighAngle 3, GroundLevel 4), so short exchanges stay simple.

"Wide" (WideOverShoulder, Long, GroundLevel) describes framing only. Wide shots don't follow any
rules of their own: WideOverShoulder and Long behave as Standard, GroundLevel as Pair.

## 3. Motion and variation within a shot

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

- One move per shot. It eases in and out, then the camera holds. Only the position moves: the lens
  is fixed and the aim keeps following the head.
- The move's end must stay at least 35 units from both heads, with the subject still in view;
  otherwise the shot is locked.
- **Variation:** every cut places its shot a little differently: up to ±5° around, ±10% distance
  (the lens follows, so the framing stays the same size) and ±5 units in height. If the varied
  spot doesn't fit, the plain one is used.
- Strengths: `fCameraMotion` and `fShotVariation` (1 = default, 0 = off).

## 4. General cutting rules

| Rule | Default |
|---|---|
| **Speaker cut:** the shot shows the person who isn't speaking | cut (Pair shots: at the second change of speaker) |
| **Line cut:** within the NPC's turn, every N to M lines (random each time) | `iCutEveryMinLines=2`, `iCutEveryMaxLines=3` |
| ...but only once the shot has been up at least | `fMinShotTime=2.5` s |
| **Timed cut:** while you read the topic list and nobody speaks, after R to S seconds (random) | `fTimedCutMin=8`, `fTimedCutMax=12` |
| **Moved cut:** either person has moved since the cut | more than 50 units |
| Every shot stays on screen at least | 1.5 s (except the cut back from first person) |

Choosing the next shot:

- **No repeats:** never the same type of the same person, nor its mirror (only the side would
  change). After a change of speaker, the mirror is allowed (the classic reverse shot).
- **30-degree rule:** a cut that stays on the same person (or both to both) must move at least
  30° around them or clearly change the shot size (more than 1.5× bigger or smaller); otherwise
  it would read as a jump, not a cut.
- **Fit:** a shot is used only if it fits the room: clear view of the subject (both people for
  Pair), not too close to the listener, both people 40 to 400 units apart. OverShoulder and WideOverShoulder first move
  in closer when the room is tight; OverShoulder can then go to just in front of the listener's eyes.
- **Nothing fits:** keep the current shot if it shows the right person; otherwise fall back to the
  game camera, turning toward the NPC (section 6).

Who is speaking: the NPC's turn starts when they talk; it becomes the player's turn after 0.35 s
of NPC silence, so short pauses between two lines don't count as a change of speaker.

## 5. Special cases

| Situation | Behavior |
|---|---|
| **Opening (third person)** | The game camera turns toward the NPC at `fCameraSpeed` (up to 1 s). The first shot is the view this turn ends on, with no cut, and directing starts from there. |
| **Opening in a tight room** | If the game starts fading the player out, the opening looks from the player's eyes instead ("fake first person"). |
| **First person** | No shots: a zoom that frames the NPC (`u1stZoom`) and a lock-on that keeps them centered, aimed slightly below their head. |
| **Switching view mid-conversation** (e.g. Switch Camera During Dialogue) | Going to first person: zoom and lock-on. Coming back to third person: immediate cut to a new shot. |
| **Barter, container (e.g. trading with a follower) or training menu open over the conversation** | No cuts; the shot holds and its timers pause, then carry on when the menu closes. |
| **Conversation ends** | The camera goes back behind the player, the FOV is restored. |
| **Player dies** | The FOV is restored. |
| **Topic list** (`bHideDialogueMenu=1`) | Hidden while the NPC speaks, shown on your turn. |
| **Letterbox** (`bLetterBox`, off by default) | Black bars while talking; can move HUD notifications (`bEnableHUDMessagePositioning`). |

## 6. Kinds of conversation

| Conversation | Third person | First person |
|---|---|---|
| Human or humanoid NPC | all shots | zoom + lock-on |
| Creature with a head (e.g. a dog) | all shots that fit its size | zoom + lock-on |
| Dragon (any flying actor) | no shots: game camera turning toward it, dragon zoom (`uDragonZoom`) | dragon zoom + lock-on |
| Too close or too far apart (under 40 or over 400 units) | no shots: game camera + turn toward the NPC | zoom + lock-on |
| Player on a mount or a carriage, in beast form, or talking to a non-actor | not handled: vanilla camera | not handled |
| View turned off (`bDisableInFirstPerson` / `bDisableInThirdPerson`) | not handled in that view | not handled in that view |

## 7. Compatibility notes

- The camera stays attached to the player as in vanilla; shots are camera positions written each
  frame. No camera target switching, no forced view changes, no game settings changed.
- **SmoothCam:** set its dialogue mode to Disabled. A small snap on the first frame of a
  conversation is SmoothCam handing the camera back.
- Recommended: the "disable camera fade" option of an engine-fixes mod.
- Player turning when switching view mid-conversation is the game's own turn-to-face behavior.
- Head tracking: `bHeadTracking`, `bConversationHT` (set the latter to 0 if another head-tracking
  mod should drive it).
- `bDebug=1` writes every cut, its reason and skipped shots to the console and to the log
  `My Games\Skyrim Special Edition\SKSE\Ultimate Conversation Camera.log`, and re-reads the INI at
  each conversation.
