#pragma once

// UCC shot types. The camera stays attached to the player, as in vanilla; every shot is a
// locked position UCC writes into the third-person camera (see Director in main.cpp).
// "Listener" is whoever isn't speaking, "subject" whoever is filmed (the speaker).
// Left/right versions are separate types: right = the camera is on the listener's right-hand
// side of the line between the two. Values are UCC's own, tuned in game.

#include "Settings.h"
#include <random>

namespace Tralala
{
	namespace Shots
	{
		enum Kind : int
		{
			kOverShoulderRight = 0,	// ACC's shot: the subject past the listener's shoulder
			kOverShoulderLeft,
			kProfileRight,			// chest-up, side-on
			kProfileLeft,
			kCloseUpRight,			// shoulders-up, near the eyeline
			kCloseUpLeft,
			kLowAngleRight,			// chest-up from below
			kLowAngleLeft,
			kCount,
			kNone = -1
		};

		enum class Anchor
		{
			kListener,	// offset from the listener's head (over-the-shoulder)
			kSubject,	// orbit the subject's head
		};

		struct Spec
		{
			Anchor anchor;
			float side;			// +1 right, -1 left
			// kListener: back = distance behind the listener, lateral = sideways offset
			// kSubject:  back = angle off the eyeline (degrees), lateral = distance as a fraction
			//            of the eyeline, clamped to [minDist, maxDist]
			float back;
			float lateral;
			float minDist;
			float maxDist;
			float rise;			// camera height relative to the anchor's head
			float frameScale;	// half-height framed at the subject, fraction of ACC's 75 units
			float aimRise;		// aim point relative to the subject's neck (ACC aims at the neck)
		};

		inline const Spec& GetSpec(Kind kind)
		{
			static const Spec specs[kCount] = {
				//  anchor             side   back   lateral  min    max     rise   frame  aim
				{ Anchor::kListener,  1.0f, 70.0f, 30.0f,  0.0f,   0.0f,   0.0f, 1.00f, 0.0f },	// over shoulder R
				{ Anchor::kListener, -1.0f, 70.0f, 30.0f,  0.0f,   0.0f,   0.0f, 1.00f, 0.0f },	// over shoulder L
				{ Anchor::kSubject,   1.0f, 40.0f, 0.55f, 60.0f, 110.0f,  -5.0f, 0.60f, 0.0f },	// profile R
				{ Anchor::kSubject,  -1.0f, 40.0f, 0.55f, 60.0f, 110.0f,  -5.0f, 0.60f, 0.0f },	// profile L
				{ Anchor::kSubject,   1.0f, 25.0f, 0.50f, 55.0f,  90.0f,  -3.0f, 0.42f, 8.0f },	// close-up R
				{ Anchor::kSubject,  -1.0f, 25.0f, 0.50f, 55.0f,  90.0f,  -3.0f, 0.42f, 8.0f },	// close-up L
				{ Anchor::kSubject,   1.0f, 30.0f, 0.55f, 60.0f, 110.0f, -35.0f, 0.65f, 0.0f },	// low angle R
				{ Anchor::kSubject,  -1.0f, 30.0f, 0.55f, 60.0f, 110.0f, -35.0f, 0.65f, 0.0f },	// low angle L
			};
			return specs[kind];
		}

		inline int Weight(Kind kind)
		{
			int w = 0;
			switch (kind)
			{
			case kOverShoulderRight:	w = Settings::iShotOverShoulderRight; break;
			case kOverShoulderLeft:		w = Settings::iShotOverShoulderLeft; break;
			case kProfileRight:			w = Settings::iShotProfileRight; break;
			case kProfileLeft:			w = Settings::iShotProfileLeft; break;
			case kCloseUpRight:			w = Settings::iShotCloseUpRight; break;
			case kCloseUpLeft:			w = Settings::iShotCloseUpLeft; break;
			case kLowAngleRight:		w = Settings::iShotLowAngleRight; break;
			case kLowAngleLeft:			w = Settings::iShotLowAngleLeft; break;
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
