#pragma once

struct Settings
{
	static float	fCameraSpeed;
	static float	fAddOverShoulderPosX;
	static float	fAddOverShoulderPozZ;
	static float	fAddOverShoulderPosY;
	static float	f1stZoom;
	static float	f3rdZoom;
	static float	fDragonZoom;
	static float	fMessagePosX;
	static float	fMessagePosY;
	static float	fHumanCamOffsetX;
	static float	fHumanCamOffsetY;
	static float	fHumanCamOffsetZ;
	static float	fCreatureCamOffsetX;
	static float	fCreatureCamOffsetY;
	static float	fCreatureCamOffsetZ;
	static int		uLetterBoxThickness;
	static int		uLetterBoxSpeed;
	static bool		bLockOn;
	static bool		bForceFirstPerson;
	static bool		bSmoothTransition;
	static bool		bSwitchTarget;
	static bool		bForceThirdPerson;
	static bool		bHeadTracking;
	static bool		bConversationHT;
	static bool		bLetterBox;
	static bool		bHideDialogueMenu;
	static bool		bEnableHUDMessagePositioning;
	static bool		bDisableInFirstPerson;
	static bool		bDisableInThirdPerson;
	static int		iDefaultWorldFOV;	// 0 = use the game's default FOV
	static int		iDefaultFirstFOV;	// 0 = use the game's default FOV

	// UCC shots ([Shots] section): pick weight per shot type, 0 = never used
	static int		iShotClassic;
	static int		iShotProfile;
	static int		iShotCloseUp;
	static int		iShotLowAngle;

	static void Load();
};
