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
		enum Kind : int
		{
			kOverShoulderRight = 0,		// ACC's shot: the speaker past the listener's shoulder
			kOverShoulderLeft,
			kProfileRight,				// chest-up, side-on
			kProfileLeft,
			kCloseUpRight,				// shoulders-up, near the eyeline
			kCloseUpLeft,
			kLowAngleRight,				// chest-up from below
			kLowAngleLeft,
			kWideOverShoulderRight,		// loose over-the-shoulder, both bodies
			kWideOverShoulderLeft,
			kLongRight,					// the speaker full figure, from beyond the listener
			kLongLeft,
			kTwoShotRight,				// both, side-on; belongs to nobody (held across a speaker change)
			kTwoShotLeft,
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
		};

		inline const Spec& GetSpec(Kind kind)
		{
			using A = Anchor;
			static const Spec specs[kCount] = {
				//  anchor        side   angle   dist   offset  min     max     rise   frame  aim    fov
				{ A::kListener,  1.0f,  0.0f,  70.0f, 30.0f,   0.0f,   0.0f,   0.0f, 1.00f,   0.0f, 0.0f },	// over shoulder
				{ A::kListener, -1.0f,  0.0f,  70.0f, 30.0f,   0.0f,   0.0f,   0.0f, 1.00f,   0.0f, 0.0f },
				{ A::kSubject,   1.0f, 40.0f,  0.55f,  0.0f,  60.0f, 110.0f,  -5.0f, 0.60f,   0.0f, 0.0f },	// profile
				{ A::kSubject,  -1.0f, 40.0f,  0.55f,  0.0f,  60.0f, 110.0f,  -5.0f, 0.60f,   0.0f, 0.0f },
				{ A::kSubject,   1.0f, 25.0f,  0.50f,  0.0f,  55.0f,  90.0f,  -3.0f, 0.42f,   8.0f, 0.0f },	// close-up
				{ A::kSubject,  -1.0f, 25.0f,  0.50f,  0.0f,  55.0f,  90.0f,  -3.0f, 0.42f,   8.0f, 0.0f },
				{ A::kSubject,   1.0f, 30.0f,  0.55f,  0.0f,  60.0f, 110.0f, -35.0f, 0.65f,   0.0f, 0.0f },	// low angle
				{ A::kSubject,  -1.0f, 30.0f,  0.55f,  0.0f,  60.0f, 110.0f, -35.0f, 0.65f,   0.0f, 0.0f },
				{ A::kListener,  1.0f,  0.0f, 140.0f, 50.0f,   0.0f,   0.0f,  15.0f, 1.70f, -15.0f, 0.0f },	// wide over shoulder
				{ A::kListener, -1.0f,  0.0f, 140.0f, 50.0f,   0.0f,   0.0f,  15.0f, 1.70f, -15.0f, 0.0f },
				{ A::kSubject,   1.0f, 40.0f,  1.40f,  0.0f, 150.0f, 300.0f,  15.0f, 1.20f, -30.0f, 0.0f },	// long
				{ A::kSubject,  -1.0f, 40.0f,  1.40f,  0.0f, 150.0f, 300.0f,  15.0f, 1.20f, -30.0f, 0.0f },
				{ A::kPair,      1.0f,  0.0f,   0.0f,  0.0f,   0.0f,   0.0f,   8.0f, 35.0f,   0.0f, 50.0f },	// two-shot
				{ A::kPair,     -1.0f,  0.0f,   0.0f,  0.0f,   0.0f,   0.0f,   8.0f, 35.0f,   0.0f, 50.0f },
			};
			return specs[kind];
		}

		inline const char* Name(Kind kind)
		{
			static const char* names[kCount] = {
				"OverShoulderRight", "OverShoulderLeft", "ProfileRight", "ProfileLeft",
				"CloseUpRight", "CloseUpLeft", "LowAngleRight", "LowAngleLeft",
				"WideOverShoulderRight", "WideOverShoulderLeft", "LongRight", "LongLeft",
				"TwoShotRight", "TwoShotLeft",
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
