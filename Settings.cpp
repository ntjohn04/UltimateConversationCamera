#include "Settings.h"
#include <Shlwapi.h>
#include <string>
#include <algorithm>

#pragma comment(lib, "shlwapi.lib")

float	Settings::fCameraSpeed = 500.0f;
float	Settings::f1stZoom = 50.0f;
float	Settings::fDragonZoom = 125.0f;
float	Settings::fMessagePosX = -601.f;
float	Settings::fMessagePosY = -400.f;
int		Settings::uLetterBoxThickness = 175;
int		Settings::uLetterBoxSpeed = 5;
bool	Settings::bHeadTracking = true;
bool	Settings::bConversationHT = true;
bool	Settings::bLetterBox = false;
bool	Settings::bHideDialogueMenu = true;
bool	Settings::bEnableHUDMessagePositioning = false;
bool	Settings::bDisableInFirstPerson = false;
bool	Settings::bDisableInThirdPerson = false;
bool	Settings::bDebug = false;

int		Settings::iShotOverShoulderRight = 3;
int		Settings::iShotOverShoulderLeft = 3;
int		Settings::iShotProfileRight = 1;
int		Settings::iShotProfileLeft = 1;
int		Settings::iShotCloseUpRight = 1;
int		Settings::iShotCloseUpLeft = 1;
int		Settings::iShotLowAngleRight = 1;
int		Settings::iShotLowAngleLeft = 1;
int		Settings::iShotWideOverShoulderRight = 1;
int		Settings::iShotWideOverShoulderLeft = 1;
int		Settings::iShotLongRight = 1;
int		Settings::iShotLongLeft = 1;
int		Settings::iShotTwoShotRight = 1;
int		Settings::iShotTwoShotLeft = 1;
int		Settings::iShotThreeQuarterRight = 1;
int		Settings::iShotThreeQuarterLeft = 1;
int		Settings::iShotHighAngleRight = 1;
int		Settings::iShotHighAngleLeft = 1;
int		Settings::iShotGroundLevelRight = 1;
int		Settings::iShotGroundLevelLeft = 1;

int		Settings::iCutEveryMinLines = 2;
int		Settings::iCutEveryMaxLines = 3;
float	Settings::fMinShotTime = 2.5f;
float	Settings::fTimedCutMin = 8.0f;
float	Settings::fTimedCutMax = 12.0f;
float	Settings::fCameraMotion = 1.0f;
float	Settings::fShotVariation = 1.0f;

std::wstring thisPath = L"";

static int ReadInt(const wchar_t* section, const wchar_t* key, int def)
{
	return (int)GetPrivateProfileInt(section, key, def, thisPath.c_str());
}

// GetPrivateProfileInt is unsigned-only; negatives and decimals go through the string
static float ReadFloat(const wchar_t* section, const wchar_t* key, float def)
{
	wchar_t buf[32];
	GetPrivateProfileString(section, key, L"", buf, 32, thisPath.c_str());
	if (!buf[0])
		return def;
	return (float)_wtof(buf);
}

void Settings::Load()
{
	TCHAR path[MAX_PATH];
	HMODULE hm;
	if (GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
		GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		L"000_UltimateConversationCamera.dll", &hm))
	{
		GetModuleFileName(hm, path, MAX_PATH);
		PathRemoveFileSpec(path);
		thisPath = std::wstring(path);
		if (!thisPath.empty() && thisPath.at(thisPath.length() - 1) != '\\'){
			thisPath += L"\\UltimateConversationCamera.ini";
		}
	}

	const wchar_t* s = L"Settings";
	Settings::fCameraSpeed = (float)ReadInt(s, L"fCameraSpeed", 500);
	Settings::f1stZoom = (float)ReadInt(s, L"u1stZoom", 50);
	Settings::fDragonZoom = (float)ReadInt(s, L"uDragonZoom", 125);
	Settings::bHeadTracking = ReadInt(s, L"bHeadTracking", 1) != 0;
	Settings::bConversationHT = ReadInt(s, L"bConversationHT", 1) != 0;
	Settings::bLetterBox = ReadInt(s, L"bLetterBox", 0) != 0;
	Settings::uLetterBoxThickness = ReadInt(s, L"uLetterBoxThickness", 175);
	Settings::uLetterBoxSpeed = ReadInt(s, L"uLetterBoxSpeed", 5);
	Settings::fMessagePosX = ReadFloat(s, L"iMessagePosX", -601.0f);
	Settings::fMessagePosY = ReadFloat(s, L"iMessagePosY", -400.0f);
	Settings::bEnableHUDMessagePositioning = ReadInt(s, L"bEnableHUDMessagePositioning", 0) != 0;
	Settings::bHideDialogueMenu = ReadInt(s, L"bHideDialogueMenu", 1) != 0;
	Settings::bDisableInFirstPerson = ReadInt(s, L"bDisableInFirstPerson", 0) != 0;
	Settings::bDisableInThirdPerson = ReadInt(s, L"bDisableInThirdPerson", 0) != 0;
	Settings::bDebug = ReadInt(L"Debug", L"bDebug", 0) != 0;

	const wchar_t* sh = L"Shots";
	Settings::iShotOverShoulderRight = ReadInt(sh, L"iShotOverShoulderRight", 3);
	Settings::iShotOverShoulderLeft = ReadInt(sh, L"iShotOverShoulderLeft", 3);
	Settings::iShotProfileRight = ReadInt(sh, L"iShotProfileRight", 1);
	Settings::iShotProfileLeft = ReadInt(sh, L"iShotProfileLeft", 1);
	Settings::iShotCloseUpRight = ReadInt(sh, L"iShotCloseUpRight", 1);
	Settings::iShotCloseUpLeft = ReadInt(sh, L"iShotCloseUpLeft", 1);
	Settings::iShotLowAngleRight = ReadInt(sh, L"iShotLowAngleRight", 1);
	Settings::iShotLowAngleLeft = ReadInt(sh, L"iShotLowAngleLeft", 1);
	Settings::iShotWideOverShoulderRight = ReadInt(sh, L"iShotWideOverShoulderRight", 1);
	Settings::iShotWideOverShoulderLeft = ReadInt(sh, L"iShotWideOverShoulderLeft", 1);
	Settings::iShotLongRight = ReadInt(sh, L"iShotLongRight", 1);
	Settings::iShotLongLeft = ReadInt(sh, L"iShotLongLeft", 1);
	Settings::iShotTwoShotRight = ReadInt(sh, L"iShotTwoShotRight", 1);
	Settings::iShotTwoShotLeft = ReadInt(sh, L"iShotTwoShotLeft", 1);
	Settings::iShotThreeQuarterRight = ReadInt(sh, L"iShotThreeQuarterRight", 1);
	Settings::iShotThreeQuarterLeft = ReadInt(sh, L"iShotThreeQuarterLeft", 1);
	Settings::iShotHighAngleRight = ReadInt(sh, L"iShotHighAngleRight", 1);
	Settings::iShotHighAngleLeft = ReadInt(sh, L"iShotHighAngleLeft", 1);
	Settings::iShotGroundLevelRight = ReadInt(sh, L"iShotGroundLevelRight", 1);
	Settings::iShotGroundLevelLeft = ReadInt(sh, L"iShotGroundLevelLeft", 1);

	const wchar_t* c = L"Cuts";
	Settings::iCutEveryMinLines = ReadInt(c, L"iCutEveryMinLines", 2);
	Settings::iCutEveryMaxLines = ReadInt(c, L"iCutEveryMaxLines", 3);
	Settings::fMinShotTime = ReadFloat(c, L"fMinShotTime", 2.5f);
	Settings::fTimedCutMin = ReadFloat(c, L"fTimedCutMin", 8.0f);
	Settings::fTimedCutMax = ReadFloat(c, L"fTimedCutMax", 12.0f);

	const wchar_t* m = L"Motion";
	Settings::fCameraMotion = (std::max)(0.0f, ReadFloat(m, L"fCameraMotion", 1.0f));
	Settings::fShotVariation = (std::max)(0.0f, ReadFloat(m, L"fShotVariation", 1.0f));
}
