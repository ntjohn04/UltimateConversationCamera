#pragma once

// UCC shot types. "Classic" is ACC's own over-the-shoulder shot: UCC does not place it, ACC's
// code path runs unchanged. Every other type is a locked shot placed by UCC in ACC's existing
// third-person collision hook (see UpdateShot in main.cpp). Values are UCC's own, tuned in game.

#include "Settings.h"
#include <random>

namespace Tralala
{
	namespace Shots
	{
		enum Kind : int
		{
			kClassic = 0,
			kProfile,	// chest-up, side-on
			kCloseUp,	// shoulders-up, close to the eyeline
			kLowAngle,	// chest-up from below
			kCount
		};

		struct Spec
		{
			float yawDeg;		// angle off the subject->owner eyeline, toward ACC's shoulder side
			float distFrac;		// camera distance from the subject's head, fraction of the eyeline length
			float minDist;		// ... clamped to [minDist, maxDist] (game units)
			float maxDist;
			float rise;			// camera height relative to the subject's head
			float frameScale;	// half-height framed at the subject, fraction of u3rdZoom (ACC's framing)
			float aimRise;		// aim point relative to the subject's neck (ACC aims at the neck)
		};

		inline const Spec& GetSpec(Kind kind)
		{
			static const Spec specs[kCount] = {
				// yaw  distFrac minDist maxDist  rise  frame  aim
				{  0.0f, 0.00f,  0.0f,   0.0f,   0.0f, 1.00f, 0.0f },	// classic (not placed)
				{ 40.0f, 0.55f, 60.0f, 110.0f,  -5.0f, 0.60f, 0.0f },	// profile
				{ 25.0f, 0.50f, 55.0f,  90.0f,  -3.0f, 0.42f, 8.0f },	// close-up: face centred, top of head in frame
				{ 30.0f, 0.55f, 60.0f, 110.0f, -35.0f, 0.65f, 0.0f },	// low angle
			};
			return specs[kind];
		}

		inline int Weight(Kind kind)
		{
			int w = 0;
			switch (kind)
			{
			case kClassic:	w = Settings::iShotClassic; break;
			case kProfile:	w = Settings::iShotProfile; break;
			case kCloseUp:	w = Settings::iShotCloseUp; break;
			case kLowAngle:	w = Settings::iShotLowAngle; break;
			default: break;
			}
			return w > 0 ? w : 0;
		}

		// Weighted random pick. A placed shot never repeats right after itself; Classic may
		// (it is the anchor, and on the other side it is the reverse shot anyway).
		inline Kind Pick(Kind last)
		{
			static std::mt19937 rng{ std::random_device{}() };

			int weights[kCount];
			int total = 0;
			for (int i = 0; i < kCount; i++)
			{
				Kind k = (Kind)i;
				weights[i] = (k != kClassic && k == last) ? 0 : Weight(k);
				total += weights[i];
			}

			if (total <= 0)
				return kClassic;

			int r = std::uniform_int_distribution<int>(0, total - 1)(rng);
			for (int i = 0; i < kCount; i++)
			{
				if (r < weights[i])
					return (Kind)i;
				r -= weights[i];
			}

			return kClassic;
		}
	}
}
