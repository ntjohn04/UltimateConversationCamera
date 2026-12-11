#pragma once

// UCC shot types. The camera stays attached to the player, as in vanilla; every shot is a
// locked position UCC writes into the third-person camera (see the director in main.cpp).
// "Listener" is whoever isn't speaking, "subject" whoever is filmed (the speaker).
// Left/right versions are separate types: right = the camera is on the listener's right-hand
// side of the line between the two (for the pair shots: the player's right).
// Values are UCC's own, tuned in game.

#include "Settings.h"
#include <random>

namespace Tralala
{
	namespace Shots
	{
		// Right/left versions sit next to each other: the mirror of a type is (kind ^ 1).
		enum Kind : int
		{
			kOverShoulderRight = 0,		// ACC's shot: the speaker past the listener's shoulder
			kOverShoulderLeft,
			kProfileRight,				// chest-up, side-on
			kProfileLeft,
			kCloseUpRight,				// shoulders-up, near the eyeline (accent)
			kCloseUpLeft,
			kLowAngleRight,				// chest-up from below (accent)
			kLowAngleLeft,
			kWideOverShoulderRight,		// loose over-the-shoulder, both bodies
			kWideOverShoulderLeft,
			kLongRight,					// the speaker full figure, from beyond the listener
			kLongLeft,
			kTwoShotRight,				// both, side-on; belongs to nobody (held across a speaker change)
			kTwoShotLeft,
			kThreeQuarterRight,			// clean single between over-the-shoulder and profile
			kThreeQuarterLeft,
			kHighAngleRight,			// the speaker from above (accent, longer conversations)
			kHighAngleLeft,
			kGroundLevelRight,			// both from near the ground, looking up (longer conversations)
			kGroundLevelLeft,
			kCount,
			kNone = -1
		};

		enum class Anchor
		{
			kListener,	// offset from the listener's head
			kSubject,	// orbit the speaker's head
			kPair,		// orbit the point between the two; aims between them
		};

		struct Spec
		{
			Anchor anchor;
			float side;			// +1 right, -1 left
			float angle;		// kSubject: degrees off the eyeline; kPair: degrees off side-on, toward the player's back
			float dist;			// kListener: units behind the listener; kSubject: fraction of the eyeline
			float offset;		// kListener: units sideways
			float minDist;		// kSubject: distance clamp (units)
			float maxDist;
			float rise;			// camera height relative to the anchor's head
			float frame;		// kListener/kSubject: half-height framed, fraction of ACC's 75 units;
								// kPair: margin (units) around the two
			float aimRise;		// aim point relative to the neck (ACC aims at the neck)
			float fov;			// kPair: preferred FOV
			int minLines;		// pair shots: cut no earlier than this NPC line (0 = [Cuts] rule)
			float minTime;		// pair shots: while the player chooses, hold at least this long (0 = [Cuts] rule)
			int maxLines;		// accent shots: cut at the latest on this NPC line (0 = [Cuts] rule)
			float maxTime;		// accent shots: while the player chooses, cut after this long (0 = [Cuts] rule)
			bool rare;		// rare shots: only once the conversation has had kRareAfterCuts cuts
		};

		// rare shots (HighAngle, GroundLevel) only come up once a conversation has had this many cuts
		constexpr int kRareAfterCuts = 3;

		inline const Spec& GetSpec(Kind kind)
		{
			using A = Anchor;
			static const Spec specs[kCount] = {
				//  anchor        side   angle   dist   offset  min     max     rise   frame  aim    fov    min lines/time max lines/time rare
				{ A::kListener,  1.0f,  0.0f,  70.0f, 30.0f,   0.0f,   0.0f,   0.0f, 1.00f,   0.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },	// over shoulder
				{ A::kListener, -1.0f,  0.0f,  70.0f, 30.0f,   0.0f,   0.0f,   0.0f, 1.00f,   0.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },
				{ A::kSubject,   1.0f, 40.0f,  0.55f,  0.0f,  60.0f, 110.0f,  -5.0f, 0.60f,   0.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },	// profile
				{ A::kSubject,  -1.0f, 40.0f,  0.55f,  0.0f,  60.0f, 110.0f,  -5.0f, 0.60f,   0.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },
				{ A::kSubject,   1.0f, 25.0f,  0.50f,  0.0f,  55.0f,  90.0f,  -3.0f, 0.42f,   8.0f, 0.0f,  0,  0.0f, 1, 4.0f, false },	// close-up
				{ A::kSubject,  -1.0f, 25.0f,  0.50f,  0.0f,  55.0f,  90.0f,  -3.0f, 0.42f,   8.0f, 0.0f,  0,  0.0f, 1, 4.0f, false },
				{ A::kSubject,   1.0f, 30.0f,  0.55f,  0.0f,  60.0f, 110.0f, -35.0f, 0.65f,   0.0f, 0.0f,  0,  0.0f, 1, 4.0f, false },	// low angle
				{ A::kSubject,  -1.0f, 30.0f,  0.55f,  0.0f,  60.0f, 110.0f, -35.0f, 0.65f,   0.0f, 0.0f,  0,  0.0f, 1, 4.0f, false },
				{ A::kListener,  1.0f,  0.0f, 140.0f, 50.0f,   0.0f,   0.0f,  15.0f, 1.70f, -15.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },	// wide over shoulder
				{ A::kListener, -1.0f,  0.0f, 140.0f, 50.0f,   0.0f,   0.0f,  15.0f, 1.70f, -15.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },
				{ A::kSubject,   1.0f, 40.0f,  1.40f,  0.0f, 150.0f, 300.0f,  15.0f, 1.20f, -30.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },	// long
				{ A::kSubject,  -1.0f, 40.0f,  1.40f,  0.0f, 150.0f, 300.0f,  15.0f, 1.20f, -30.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },
				{ A::kPair,      1.0f,  0.0f,   0.0f,  0.0f,   0.0f,   0.0f,   8.0f, 35.0f, -15.0f, 50.0f, 3, 12.0f, 0, 0.0f, false },	// two-shot
				{ A::kPair,     -1.0f,  0.0f,   0.0f,  0.0f,   0.0f,   0.0f,   8.0f, 35.0f, -15.0f, 50.0f, 3, 12.0f, 0, 0.0f, false },
				{ A::kSubject,   1.0f, 18.0f,  0.55f,  0.0f,  60.0f, 110.0f,   0.0f, 0.55f,   3.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },	// three-quarter
				{ A::kSubject,  -1.0f, 18.0f,  0.55f,  0.0f,  60.0f, 110.0f,   0.0f, 0.55f,   3.0f, 0.0f,  0,  0.0f, 0, 0.0f, false },
				{ A::kSubject,   1.0f, 30.0f,  0.55f,  0.0f,  60.0f, 110.0f,  55.0f, 0.60f,   0.0f, 0.0f,  0,  0.0f, 1, 4.0f, true },	// high angle
				{ A::kSubject,  -1.0f, 30.0f,  0.55f,  0.0f,  60.0f, 110.0f,  55.0f, 0.60f,   0.0f, 0.0f,  0,  0.0f, 1, 4.0f, true },
				{ A::kPair,      1.0f, 15.0f,   0.0f,  0.0f,   0.0f,   0.0f, -60.0f, 40.0f, -10.0f, 60.0f, 3, 12.0f, 0, 0.0f, true },	// ground level
				{ A::kPair,     -1.0f, 15.0f,   0.0f,  0.0f,   0.0f,   0.0f, -60.0f, 40.0f, -10.0f, 60.0f, 3, 12.0f, 0, 0.0f, true },
			};
			return specs[kind];
		}

		// Each shot's slow move: one gentle move from the cut, easing in and out, then held. Only
		// the position moves; the lens stays and the aim keeps following the head. Amounts are at
		// [Motion] fCameraMotion = 1. Accent shots stay locked: their angle is the statement.
		enum class Move
		{
			kNone,
			kPushIn,	// closer to the subject (amount: fraction of the distance)
			kOrbit,		// around the subject (or the pair) while facing them (amount: degrees)
			kRise,		// straight up (amount: units)
		};

		struct Motion
		{
			Move move;
			float amount;
			float seconds;
		};

		inline Motion GetMotion(Kind kind)
		{
			switch (kind & ~1)	// both sides move the same way
			{
			case kOverShoulderRight:		return { Move::kPushIn, 0.06f, 9.0f };
			case kProfileRight:				return { Move::kOrbit,  6.0f,  9.0f };	// toward the eyeline: more face
			case kCloseUpRight:				return { Move::kPushIn, 0.10f, 6.0f };
			case kWideOverShoulderRight:	return { Move::kPushIn, 0.08f, 10.0f };
			case kLongRight:				return { Move::kRise,   15.0f, 10.0f };
			case kTwoShotRight:				return { Move::kOrbit,  6.0f,  10.0f };	// either way
			case kThreeQuarterRight:		return { Move::kPushIn, 0.07f, 9.0f };
			case kGroundLevelRight:			return { Move::kRise,   12.0f, 10.0f };
			default:						return { Move::kNone,   0.0f,  0.0f };	// low and high angle
			}
		}

		// A small random change to a shot, new at every cut, so the same type never sits exactly
		// where it did last time. At [Motion] fShotVariation = 1: up to 5 degrees around, 10%
		// nearer or further (the lens follows, so the framing stays) and 5 units up or down.
		struct Variation
		{
			float angle = 0.0f;		// degrees (subject and pair shots)
			float distScale = 1.0f;
			float rise = 0.0f;		// units
		};

		inline const char* MoveName(Move move)
		{
			switch (move)
			{
			case Move::kPushIn:	return "push in";
			case Move::kOrbit:	return "orbit";
			case Move::kRise:	return "rise";
			default:			return "none";
			}
		}

		inline const char* Name(Kind kind)
		{
			static const char* names[kCount] = {
				"OverShoulderRight", "OverShoulderLeft", "ProfileRight", "ProfileLeft",
				"CloseUpRight", "CloseUpLeft", "LowAngleRight", "LowAngleLeft",
				"WideOverShoulderRight", "WideOverShoulderLeft", "LongRight", "LongLeft",
				"TwoShotRight", "TwoShotLeft", "ThreeQuarterRight", "ThreeQuarterLeft",
				"HighAngleRight", "HighAngleLeft", "GroundLevelRight", "GroundLevelLeft",
			};
			return kind >= 0 && kind < kCount ? names[kind] : "(none)";
		}

		inline bool IsPair(Kind kind)
		{
			return kind != kNone && GetSpec(kind).anchor == Anchor::kPair;
		}

		inline int Weight(Kind kind)
		{
			int w = 0;
			switch (kind)
			{
			case kOverShoulderRight:		w = Settings::iShotOverShoulderRight; break;
			case kOverShoulderLeft:			w = Settings::iShotOverShoulderLeft; break;
			case kProfileRight:				w = Settings::iShotProfileRight; break;
			case kProfileLeft:				w = Settings::iShotProfileLeft; break;
			case kCloseUpRight:				w = Settings::iShotCloseUpRight; break;
			case kCloseUpLeft:				w = Settings::iShotCloseUpLeft; break;
			case kLowAngleRight:			w = Settings::iShotLowAngleRight; break;
			case kLowAngleLeft:				w = Settings::iShotLowAngleLeft; break;
			case kWideOverShoulderRight:	w = Settings::iShotWideOverShoulderRight; break;
			case kWideOverShoulderLeft:		w = Settings::iShotWideOverShoulderLeft; break;
			case kLongRight:				w = Settings::iShotLongRight; break;
			case kLongLeft:					w = Settings::iShotLongLeft; break;
			case kTwoShotRight:				w = Settings::iShotTwoShotRight; break;
			case kTwoShotLeft:				w = Settings::iShotTwoShotLeft; break;
			case kThreeQuarterRight:		w = Settings::iShotThreeQuarterRight; break;
			case kThreeQuarterLeft:			w = Settings::iShotThreeQuarterLeft; break;
			case kHighAngleRight:			w = Settings::iShotHighAngleRight; break;
			case kHighAngleLeft:			w = Settings::iShotHighAngleLeft; break;
			case kGroundLevelRight:			w = Settings::iShotGroundLevelRight; break;
			case kGroundLevelLeft:			w = Settings::iShotGroundLevelLeft; break;
			default: break;
			}
			return w > 0 ? w : 0;
		}

		inline std::mt19937& Rng()
		{
			static std::mt19937 rng{ std::random_device{}() };
			return rng;
		}

		// Weighted random pick among the types still allowed (allowed[k] true); kNone if none.
		inline Kind Pick(const bool (&allowed)[kCount])
		{
			int weights[kCount];
			int total = 0;
			for (int i = 0; i < kCount; i++)
			{
				weights[i] = allowed[i] ? Weight((Kind)i) : 0;
				total += weights[i];
			}

			if (total <= 0)
				return kNone;

			int r = std::uniform_int_distribution<int>(0, total - 1)(Rng());
			for (int i = 0; i < kCount; i++)
			{
				if (r < weights[i])
					return (Kind)i;
				r -= weights[i];
			}

			return kNone;
		}

		inline int RandomInt(int lo, int hi)
		{
			if (hi < lo) { int t = lo; lo = hi; hi = t; }
			return std::uniform_int_distribution<int>(lo, hi)(Rng());
		}

		inline float RandomFloat(float lo, float hi)
		{
			if (hi < lo) { float t = lo; lo = hi; hi = t; }
			return std::uniform_real_distribution<float>(lo, hi)(Rng());
		}
	}
}
