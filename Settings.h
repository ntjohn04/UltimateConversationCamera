#pragma once

struct Settings
{
	static float	fCameraSpeed;		// opening turn toward the NPC, first-person lock-on, zoom lerps
	static float	f1stZoom;
	static float	fDragonZoom;
	static float	fMessagePosX;
	static float	fMessagePosY;
	static int		uLetterBoxThickness;
	static int		uLetterBoxSpeed;
	static bool		bHeadTracking;
	static bool		bConversationHT;
	static bool		bLetterBox;
	static bool		bHideDialogueMenu;
	static bool		bEnableHUDMessagePositioning;
	static bool		bDisableInFirstPerson;
	static bool		bDisableInThirdPerson;
	static bool		bDebug;				// cut/turn info to the console and the log; INI re-read each conversation

	// [Shots]: pick weight per shot type, 0 = never used
	static int		iShotOverShoulderRight;
	static int		iShotOverShoulderLeft;
	static int		iShotProfileRight;
	static int		iShotProfileLeft;
	static int		iShotCloseUpRight;
	static int		iShotCloseUpLeft;
	static int		iShotLowAngleRight;
	static int		iShotLowAngleLeft;
	static int		iShotWideOverShoulderRight;
	static int		iShotWideOverShoulderLeft;
	static int		iShotLongRight;
	static int		iShotLongLeft;
	static int		iShotTwoShotRight;
	static int		iShotTwoShotLeft;
	static int		iShotThreeQuarterRight;
	static int		iShotThreeQuarterLeft;
	static int		iShotHighAngleRight;
	static int		iShotHighAngleLeft;
	static int		iShotGroundLevelRight;
	static int		iShotGroundLevelLeft;

	// [Cuts]
	static int		iCutEveryMinLines;	// new shot every N-M NPC lines within a turn, 0 = off
	static int		iCutEveryMaxLines;
	static float	fMinShotTime;		// seconds a shot is held before a line cut
	static float	fTimedCutMin;		// cut after R-S seconds while the player chooses, 0 = off
	static float	fTimedCutMax;

	// [Motion]
	static float	fCameraMotion;	// strength of the slow move within a shot, 0 = locked shots, 1 = default
	static float	fShotVariation;	// strength of the small random change to each shot, 0 = off, 1 = default

	static void Load();
};
