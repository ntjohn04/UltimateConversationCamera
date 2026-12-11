#include "skse64/PluginAPI.h"
#include "skse64_common/Relocation.h"
#include "skse64_common/BranchTrampoline.h"
#include "skse64_common/SafeWrite.h"
#include "skse64/NiNodes.h"
#include "xbyak/xbyak.h"

#include "Camera.h"
#include "Controls.h"
#include "Utils.h"
#include "Settings.h"
#include "ObjectRef.h"
#include "Graphics.h"
#include "Menus.h"
#include "ScaleformUtils.h"
#include "Havok.h"
#include "Shots.h"
#include "skse64/GameAPI.h"
#include "skse64_common/skse_version.h"

#include <shlobj.h>

IDebugLog				gLog;
PluginHandle			g_pluginHandle = kPluginHandle_Invalid;

void* g_moduleHandle = nullptr;

uintptr_t g_defaultWorldFOVAddr = 0;
uintptr_t g_defaultFirstFOVAddr = 0;
uintptr_t g_onCameraMoveAddr = 0;
uintptr_t g_disablePlayerLookAddr = 0;
uintptr_t g_dialogueMenuAddr = 0;
uintptr_t g_raceMenuAddr = 0;
//uintptr_t g_processMovementAddr = 0;
uintptr_t g_minCurrentZoomAddr = 0;
uintptr_t g_onPlayerDeathAddr = 0;
uintptr_t g_freeLookAddr = 0;
uintptr_t g_firstFOVAddr = 0;
uintptr_t g_targetLocAddr = 0;
uintptr_t g_clearTargetAddr = 0;
uintptr_t g_updateActorAddr = 0;
uintptr_t g_actorPerFrameAddr = 0;
uintptr_t g_beginSaveAddr = 0;
uintptr_t g_finishSaveAddr = 0;
uintptr_t g_thirdCamHeightAddr = 0;
uintptr_t g_thirdCamColAddr = 0;
//uintptr_t g_thirdCamUpdateAddr = 0;
uintptr_t g_camCollisionAddr = 0;


void MainGetAddresses()
{
	const std::array<BYTE, 10> worldFOVpattern = { 0x0F, 0x28, 0xC1, 0xF3, 0x0F, 0x5E, 0xC6, 0x0F, 0x28, 0xF0 };
	g_defaultWorldFOVAddr = (uintptr_t)scan_memory(worldFOVpattern, 0x5F, true, 0x4, 0x8);

	g_defaultFirstFOVAddr = (uintptr_t)scan_memory(worldFOVpattern, 0x6F, true, 0x4, 0x8);

	const std::array<BYTE, 6> minZoompattern = { 0x8B, 0x47, 0x58, 0x89, 0x47, 0x64 };
	g_minCurrentZoomAddr = (uintptr_t)scan_memory(minZoompattern, 0x6, true, 0x4, 0x8);

	const std::array<BYTE, 13> cameraMovepattern = { 0x0F, 0xB6, 0x88, 0x9D, 0x01, 0x00, 0x00, 0x80, 0xE9, 0x07, 0xF6, 0xC1, 0xFD };
	g_onCameraMoveAddr = (uintptr_t)scan_memory(cameraMovepattern, 0x11, false);

	const std::array<BYTE, 7> lookpattern = { 0x48, 0x8B, 0x01, 0x4C, 0x8D, 0x43, 0x1C };
	g_disablePlayerLookAddr = (uintptr_t)scan_memory(lookpattern, 0x91, false);

	g_dialogueMenuAddr = (uintptr_t)scan_memory(lookpattern, 0xB4, false);

	g_raceMenuAddr = (uintptr_t)scan_memory(lookpattern, 0xBE, false);

	//const std::array<BYTE, 6> processMovepattern = { 0x0F, 0x28, 0xF7, 0x48, 0x8B, 0xCB };
	//g_processMovementAddr = (uintptr_t)scan_memory(processMovepattern, 0x4B, false);

	//const std::array<BYTE, 11> playerDeathpattern = { 0x44, 0x0F, 0xB6, 0xF8, 0xF6, 0x86, 0xDA, 0x0B, 0x00, 0x00, 0x0E };
	//g_onPlayerDeathAddr = (uintptr_t)scan_memory(playerDeathpattern, 0x22, true);

	//const std::array<BYTE, 11> playerDeathpattern = { 0x44, 0x0F, 0xB6, 0xF8, 0xF6, 0x86, 0xE2, 0x0B, 0x00, 0x00, 0x0E }; // AE 1.6.x
	//g_onPlayerDeathAddr = (uintptr_t)scan_memory(playerDeathpattern, 0x22, true);

	// 1.7.99+: PlayerCharacter gained a base class, player flags moved +8 (0xBE2 -> 0xBEA)
	const std::array<BYTE, 11> playerDeathpattern = { 0x44, 0x0F, 0xB6, 0xF8, 0xF6, 0x86, 0xEA, 0x0B, 0x00, 0x00, 0x0E };
	g_onPlayerDeathAddr = (uintptr_t)scan_memory(playerDeathpattern, 0x22, true);

	const std::array<BYTE, 4> freeLookpattern = { 0x80, 0x79, 0x4B, 0x00 };
	g_freeLookAddr = (uintptr_t)scan_memory(freeLookpattern, 0x10, false);

	const std::array<BYTE, 10> patchFOVpattern = { 0x0F, 0x28, 0xC1, 0xF3, 0x0F, 0x5E, 0xC6, 0x0F, 0x28, 0xF0 };
	g_firstFOVAddr = (uintptr_t)scan_memory(patchFOVpattern, 0x55, true);

	//const std::array<BYTE, 11> tgtLocpattern = { 0xC6, 0x45, 0x67, 0x00, 0x48, 0x8B, 0x86, 0xF0, 0x01, 0x00, 0x00 };
	//g_targetLocAddr = (uintptr_t)scan_memory(tgtLocpattern, 0xA4, true);

	const std::array<BYTE, 11> tgtLocpattern = { 0xC6, 0x45, 0x67, 0x00, 0x48, 0x8B, 0x86, 0xF8, 0x01, 0x00, 0x00 };
	g_targetLocAddr = (uintptr_t)scan_memory(tgtLocpattern, 0xA4, true);

	const std::array<BYTE, 6> clrTgtpattern = { 0x49, 0x8B, 0xC7, 0x0F, 0x57, 0xFF };
	g_clearTargetAddr = (uintptr_t)scan_memory(clrTgtpattern, 0x4A, false);

	g_actorPerFrameAddr = (uintptr_t)scan_memory(clrTgtpattern, 0x4A, false, 0x2, 0x6);

	g_updateActorAddr = (uintptr_t)scan_memory(clrTgtpattern, 0x44, false, 0x2, 0x6);

	const std::array<BYTE, 15> beginPattern = { 0x41, 0x83, 0x8D, 0x40, 0x03, 0x00, 0x00, 0x04, 0x48, 0x8B, 0x82, 0xB0, 0x0B, 0x00, 0x00 };
	g_beginSaveAddr = (uintptr_t)scan_memory(beginPattern, 0x3D, false);

	const std::array<BYTE, 7> finishPattern = { 0x89, 0x45, 0xD4, 0x4C, 0x8D, 0x45, 0x50 };
	g_finishSaveAddr = (uintptr_t)scan_memory(finishPattern, 0x8A, true);

	const std::array<BYTE, 12> camHeightPattern = { 0xF3, 0x0F, 0x11, 0x43, 0x08, 0x80, 0xBF, 0xE1, 0x00, 0x00, 0x00, 0x00 };
	g_thirdCamHeightAddr = (uintptr_t)scan_memory(camHeightPattern, 0x12, true);

	g_thirdCamColAddr = (uintptr_t)scan_memory(camHeightPattern, 0xF4, true);

	//const std::array<BYTE, 9> onUpdatePattern = { 0x48, 0x8D, 0x54, 0x24, 0x38, 0x48, 0x8B, 0x4B, 0x10 };
	//g_thirdCamUpdateAddr = (uintptr_t)scan_memory(onUpdatePattern, 0x99, false);

	const std::array<BYTE, 11> camColPattern = { 0xF3, 0x0F, 0x11, 0x5B, 0x08, 0x41, 0xB0, 0x01, 0x48, 0x8B, 0xD3 };
	g_camCollisionAddr = (uintptr_t)scan_memory(camColPattern, 0xF, true);

}


namespace Tralala
{
	const float PI = 3.1415927f;

	float g_firstDistance = 0.0f;
	float g_thirdDistance = 0.0f;
	float g_worldfovTo = 0.0f;
	float g_firstfovTo = 0.0f;
	int g_fovStep = 0;
	bool g_isNPC = false;
	bool g_zoom = false;
	bool g_lock = false;

	// UCC: ACC's framing constant for third person (was u3rdZoom): half-height in game units
	// framed at the subject's distance
	constexpr float kThirdFrame = 75.0f;
	constexpr float kFirstPersonAimDrop = 6.0f;	// first person: aim this far below the target bone

	// UCC: third person runs in two phases. The opening is ACC's turn toward the NPC with the
	// game camera; then the director places shots. The camera stays attached to the player.
	constexpr float kSettleTimeout = 1.0f;	// max time (s) the opening waits for the turn to finish
	float g_settleTimer = 0.0f;
	bool g_directing = false;	// opening done, the director owns third person
	bool g_shotPlaced = false;	// the director placed this frame's camera (else: game camera + lock-on)
	bool g_viewLeft = false;	// first person was seen since the last directed frame

	// UCC debug output (bDebug): the SKSE log always, the console when SKSE's console addresses
	// match the running game (they are SKSE's own, for its release runtime)
	bool g_consoleOK = false;

	static void DebugLog(const char* fmt, ...)
	{
		if (!Settings::bDebug)
			return;

		char buf[512];
		va_list args;
		va_start(args, fmt);
		vsnprintf(buf, sizeof(buf), fmt, args);
		va_end(args);

		_MESSAGE("%s", buf);
		if (g_consoleOK)
			Console_Print("UCC: %s", buf);
	}

	Actor* g_refTarget = nullptr;

	static void SetZoom(float targetFOV)
	{
		float mult = roundf(1.0f / *(float*)g_deltaTimeAddr) / 60.0f;

		int step = Settings::fCameraSpeed * 3.6f * (*(float*)g_deltaTimeAddr) * mult * mult;
		if (step <= 0) step = 1;
		g_worldfovTo = targetFOV;
		g_firstfovTo = targetFOV;
		g_fovStep = step;
	}

	// FOV to restore after a conversation: the game's own default
	static float DefaultWorldFOV()
	{
		return *(float*)g_defaultWorldFOVAddr;
	}

	static float DefaultFirstFOV()
	{
		return *(float*)g_defaultFirstFOVAddr;
	}

	static void ResetZoom()
	{
		float mult = roundf(1.0f / *(float*)g_deltaTimeAddr) / 60.0f;

		int step = Settings::fCameraSpeed * 3.6f * (*(float*)g_deltaTimeAddr) * mult * mult;
		if (step <= 0) step = 1;
		g_worldfovTo = DefaultWorldFOV();
		g_firstfovTo = DefaultFirstFOV();
		g_fovStep = step;
	}

	// Improved ACC: optionally leave a view untouched (also checked every frame, so a POV switch
	// mid-conversation into a disabled view gives that view back to the game)
	static bool ViewEnabled(PlayerCamera* camera)
	{
		if (Settings::bDisableInFirstPerson && camera->IsCameraFirstPerson())
			return false;

		if (Settings::bDisableInThirdPerson && camera->IsCameraThirdPerson())
			return false;

		return true;
	}

	static bool IsValidFaceToFace(PlayerCamera* camera, Actor** ret)
	{
		if (!camera->IsCameraFirstPerson() && !camera->IsCameraThirdPerson())
			return false;

		if (!ViewEnabled(camera))
			return false;

		if (MenuControls::GetSingleton()->beastForm)
			return false;

		if (PlayerCharacter::GetSingleton()->IsOnMount())
			return false;

		if (PlayerCharacter::GetSingleton()->IsOnCarriage())
			return false;

		TESObjectREFR* target = nullptr;
		target = MenuTopicManager::GetSingleton()->GetDialogueTarget();
		if (!target || !target->IsCharacter())
			return false;

		*ret = (Actor*)target;

		return true;
	}


	void DialogueMenuEventHandler(MenuOpenCloseEvent* evn)
	{
		PlayerCharacter* player = PlayerCharacter::GetSingleton();
		PlayerCamera* camera = PlayerCamera::GetSingleton();
		ThirdPersonState* tps = camera->GetThirdPersonCamera();

		if (evn->opening)
		{
			// debug: re-read the INI, so edits apply from the next conversation without a restart
			if (Settings::bDebug)
				Settings::Load();

			Actor* actor = nullptr;

			if (!IsValidFaceToFace(camera, &actor))
			{
				g_refTarget = nullptr;
				DebugLog("conversation: not handled (view disabled, mount, beast form or not an actor)");
				return;
			}

			g_topicsShown = false;
			DebugLog("conversation with %08X started in %s person", actor->formID,
				camera->IsCameraFirstPerson() ? "first" : "third");

			if (Settings::bHeadTracking)
				player->processManager->SetDialogueHeadTrackingTarget(actor);

			g_lock = true;
			g_zoom = true;
			g_settleTimer = 0.0f;
			g_directing = false;
			g_shotPlaced = false;
			g_viewLeft = false;
			// UCC: no forced POV and no change to the game's camera settings: the conversation is
			// filmed in whichever view the player is in (POV switch mods work as usual)
			if (camera->IsCameraFirstPerson())
			{
				float prefDist = actor->IsFlyingActor() ? Settings::fDragonZoom : Settings::f1stZoom;	// dragon has big head and absurd position xD
				float distance = camera->GetDistanceWithTargetBone(actor, true);
				float thisFOV = roundf((atanf(prefDist / distance) * 2.0f) * 180.0f / PI);
				if (thisFOV < 20.0f)
					thisFOV = 20.0f;

				SetZoom(thisFOV);
				g_firstDistance = distance;
				g_thirdDistance = 0.0f;
			}
			else
			{
				float prefDist = actor->IsFlyingActor() ? Settings::fDragonZoom : kThirdFrame;
				float distance = camera->GetDistanceWithTargetBone(actor, false);
				float thisFOV = roundf((atanf(prefDist / distance) * 2.0f) * 180.0f / PI);
				if (thisFOV < 30.0f)
					thisFOV = 30.0f;

				SetZoom(thisFOV);
				g_thirdDistance = distance;
				g_firstDistance = 0.0f;
			}

			g_refTarget = actor;
		}
		else
		{
			if (!g_zoom)
				return;

			g_zoom = false;
			g_lock = false;
			g_refTarget = nullptr;
			g_directing = false;
			g_shotPlaced = false;
			DebugLog("conversation ended");

			if (Settings::bHeadTracking)
				player->processManager->ClearHeadTracking();

			// UCC: shots aim the camera through its free-look offset; drop it so the camera is back
			// behind the player (the player's own facing is left as the conversation left it)
			if (tps)
				tps->diffRotX = tps->diffRotZ = 0.0f;

			ResetZoom();
		}
	}

	void MenuEventHandler(MenuOpenCloseEvent* evn)
	{
		if (evn->opening)
		{
			BSFixedString racesexMenu("RaceSex Menu");

			if (evn->menuName == racesexMenu) // fix for face sculptor
			{
				PlayerCamera* camera = PlayerCamera::GetSingleton();
				if (camera)
				{
					camera->worldFOV = DefaultWorldFOV();
					camera->firstPersonFOV = DefaultFirstFOV();
				}
			}
		}
	}

	float RotateCamera(PlayerCamera* camera, Actor* source, Actor* target,
		TESCameraController* controller, bool calcCrosshairToBoneMag)
	{
		NiPoint3 pos;
		camera->GetDistanceWithTargetBone(target, &pos);
		controller->unk1C = 1;

		// UCC: first person aims a little below the head, so the face isn't framed under a band
		// of empty space
		if (camera->IsCameraFirstPerson())
			pos.z -= kFirstPersonAimDrop;

		float xy, rotZ, rotX = 0.0f;

		xy = sqrtf(pos.x * pos.x + pos.y * pos.y);
		rotZ = atan2f(pos.x, pos.y);
		rotX = atan2f(-pos.z, xy);

		float diffAngleZ, diffAngleX = 0.0f;

		FirstPersonState* fps = camera->GetFirstPersonCamera();
		ThirdPersonState* tps = camera->GetThirdPersonCamera();

		if (source->IsNotInFurniture())
		{
			if (camera->IsCameraThirdPerson())
			{
				float angleDiffZ, angleDiffX;
				{
					source->rot.x -= tps->diffRotX;
					tps->diffRotX = tps->diffRotZ = 0.0f;

					angleDiffZ = rotZ - source->rot.z;
					angleDiffX = rotX - source->rot.x;

					while (angleDiffZ < -PI)
						angleDiffZ += 2.0f * PI;
					while (angleDiffZ > PI)
						angleDiffZ -= 2.0f * PI;
					while (angleDiffX < -PI)
						angleDiffX += 2.0f * PI;
					while (angleDiffX > PI)
						angleDiffX -= 2.0f * PI;
				}

				float mult = roundf(1.0f / *(float*)g_deltaTimeAddr) / 60.0f;

				angleDiffZ = angleDiffZ / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);
				angleDiffX = angleDiffX / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);

				float angleZ, angleX;
				{

					angleZ = source->rot.z + angleDiffZ;
					angleX = source->rot.x + angleDiffX;

					while (angleZ < 0.0f)
						angleZ += 2.0f * PI;
					while (angleZ > 2.0f * PI)
						angleZ -= 2.0f * PI;
					while (angleX < -PI)
						angleX += 2.0f * PI;
					while (angleX > PI)
						angleX -= 2.0f * PI;
				}

				source->SetAngleZ(angleZ);
				source->SetAngleX(angleX);

				if (calcCrosshairToBoneMag)
				{
					diffAngleZ = angleDiffZ;
					diffAngleX = angleDiffX;
				}
			}
			else if (camera->IsCameraFirstPerson())
			{
				float angleDiffZ, angleDiffX;
				{
					angleDiffZ = rotZ - source->rot.z;
					angleDiffX = rotX - source->rot.x;

					while (angleDiffZ < -PI)
						angleDiffZ += 2.0f * PI;
					while (angleDiffZ > PI)
						angleDiffZ -= 2.0f * PI;
					while (angleDiffX < -PI)
						angleDiffX += 2.0f * PI;
					while (angleDiffX > PI)
						angleDiffX -= 2.0f * PI;
				}

				float mult = roundf(1.0f / *(float*)g_deltaTimeAddr) / 60.0f;

				angleDiffZ = angleDiffZ / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);
				angleDiffX = angleDiffX / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);

				float angleZ, angleX;
				{
					angleZ = source->rot.z + angleDiffZ;
					angleX = source->rot.x + angleDiffX;

					while (angleZ < 0.0f)
						angleZ += 2.0f * PI;
					while (angleZ > 2.0f * PI)
						angleZ -= 2.0f * PI;
					while (angleX < -PI)
						angleX += 2.0f * PI;
					while (angleX > PI)
						angleX -= 2.0f * PI;
				}

				controller->startRotZ = source->rot.z;
				controller->startRotX = source->rot.x;
				controller->endRotZ = angleZ;
				controller->endRotX = angleX;
				controller->unk14 = Settings::fCameraSpeed;
				controller->unk1C = 0;

				if (calcCrosshairToBoneMag)
				{
					diffAngleZ = angleDiffZ;
					diffAngleX = angleDiffX;
				}
			}
		}
		else
		{
			if (camera->IsCameraFirstPerson())
			{
				float angleDiffZ, angleDiffX;
				{
					angleDiffZ = rotZ - camera->camRotZ;
					angleDiffX = rotX - source->rot.x;

					while (angleDiffZ < -PI)
						angleDiffZ += 2.0f * PI;
					while (angleDiffZ > PI)
						angleDiffZ -= 2.0f * PI;
					while (angleDiffX < -PI)
						angleDiffX += 2.0f * PI;
					while (angleDiffX > PI)
						angleDiffX -= 2.0f * PI;
				}

				float mult = roundf(1.0f / *(float*)g_deltaTimeAddr) / 60.0f;

				angleDiffZ = angleDiffZ / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);
				angleDiffX = angleDiffX / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);

				float angleX;
				{
					angleX = source->rot.x + angleDiffX;

					while (angleX < -PI)
						angleX += 2.0f * PI;
					while (angleX > PI)
						angleX -= 2.0f * PI;
				}

				source->SetAngleX(angleX);
				diffAngleX = angleDiffX;

				if (fps->sittingRot < 1.56f && fps->sittingRot > -1.56f) // PI / 2 but I use rounded value
				{
					fps->sittingRot += angleDiffZ;
					if (calcCrosshairToBoneMag)
					{
						if (sqrtf(angleDiffX * angleDiffX + angleDiffZ * angleDiffZ) <= 0.0005f)
							diffAngleZ = 0.0f;
						else
							diffAngleZ = angleDiffZ;
					}
				}
				else
				{
					fps->sittingRot += 0.0f;
					if (calcCrosshairToBoneMag)
						diffAngleZ = 0.0f;
				}
			}
			else if (camera->IsCameraThirdPerson())
			{
				float angleDiffZ, angleDiffX;
				{
					angleDiffZ = rotZ - camera->camRotZ;
					angleDiffX = atan2f(pos.z, xy) - (tps->diffRotX - source->rot.x);

					while (angleDiffZ < -PI)
						angleDiffZ += 2.0f * PI;
					while (angleDiffZ > PI)
						angleDiffZ -= 2.0f * PI;
					while (angleDiffX < -PI)
						angleDiffX += 2.0f * PI;
					while (angleDiffX > PI)
						angleDiffX -= 2.0f * PI;
				}

				float mult = roundf(1.0f / *(float*)g_deltaTimeAddr) / 60.0f;

				angleDiffZ = angleDiffZ / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);
				angleDiffX = angleDiffX / (Settings::fCameraSpeed * 1.8f * (*(float*)g_deltaTimeAddr) * mult * mult);

				tps->diffRotZ += angleDiffZ;
				tps->diffRotX += angleDiffX;

				if (calcCrosshairToBoneMag)
				{
					diffAngleZ = angleDiffZ;
					diffAngleX = angleDiffX;
				}
			}
		}

		float crosshairDist = 0.0f;

		if (calcCrosshairToBoneMag)
			crosshairDist = sqrtf(diffAngleZ * diffAngleZ + diffAngleX * diffAngleX);

		return crosshairDist;
	}

	// ACC's third-person framing by distance, for the game camera (opening and fallback)
	static void ThirdPersonZoom(PlayerCamera* camera, ThirdPersonState* tps)
	{
		if (fabsf(tps->curPosY - tps->dstPosY) >= 1.0f)	// the game is still zooming
			return;

		float prefDist = g_refTarget->IsFlyingActor() ? Settings::fDragonZoom : kThirdFrame;
		float distance = camera->GetDistanceWithTargetBone(g_refTarget, false);

		if (abs(g_thirdDistance - distance) >= 10.0f)
		{
			float newFOV = roundf((atanf(prefDist / distance) * 2.0f) * 180.0f / PI);
			if (newFOV < 30.0f)
				newFOV = 30.0f;

			SetZoom(newFOV);
			g_thirdDistance = distance;
		}
	}

	// ACC's lock-on (the player turns toward the NPC) runs in first person, during the
	// third-person opening, and as the fallback when the director has no shot to place
	static bool LockOnActive(PlayerCamera* camera)
	{
		return camera->IsCameraFirstPerson() || !g_directing || !g_shotPlaced;
	}

	TESObjectWEAP* OnCameraMove(PlayerCharacter* player, bool isLeftHand)
	{
		if (Settings::bHeadTracking && Settings::bConversationHT && player->IsOnMount())
			player->SetIsNPCAnimVar();

		PlayerCamera* camera = PlayerCamera::GetSingleton();
		TESCameraController* controller = TESCameraController::GetSingleton();
		MenuTopicManager* mtm = MenuTopicManager::GetSingleton();

		if (camera->IsCameraFirstPerson() || camera->IsCameraThirdPerson())
		{
			if (Settings::bHeadTracking)
			{
				BSFixedString isNPCVar("IsNPC");

				if (Settings::bConversationHT && g_refTarget && mtm && mtm->isInDialogueState)
					player->animGraphHolder.SetAnimationVariableBool(isNPCVar, true);
				else
				{
					UInt32 attackState = player->actorState.flags08 >> 0x1C;
					switch (attackState)
					{
					case 0x1: // fix for melee
					case 0x2:
					case 0x3:
					case 0x4:
					case 0x8: // fix for bow
					case 0x9:
					case 0xA:
						player->animGraphHolder.SetAnimationVariableBool(isNPCVar, false);
						break;
					}

					if (player->IsCasting()) // fix for spell
						player->animGraphHolder.SetAnimationVariableBool(isNPCVar, false);
				}
			}

			if (camera->IsCameraFirstPerson())
				g_viewLeft = true;	// the director cuts when third person comes back

			bool active = g_refTarget && g_lock && ViewEnabled(camera);

			if (g_fovStep > 0)
			{
				if (g_fovStep == 1)
				{
					camera->worldFOV = g_worldfovTo;;
					camera->firstPersonFOV = g_firstfovTo;
				}
				else
				{
					float diff = g_worldfovTo - camera->worldFOV;
					camera->worldFOV += diff / g_fovStep;
					float diff2 = g_firstfovTo - camera->firstPersonFOV;
					camera->firstPersonFOV += diff2 / g_fovStep;
				}

				if (active && LockOnActive(camera))
					RotateCamera(camera, player, g_refTarget, controller, false);

				g_fovStep--;
			}
			else if (active)
			{
				ThirdPersonState* tps = camera->GetThirdPersonCamera();

				if (camera->IsCameraFirstPerson())
				{
					float prefDist = g_refTarget->IsFlyingActor() ? Settings::fDragonZoom : Settings::f1stZoom;
					float distance = camera->GetDistanceWithTargetBone(g_refTarget, true);

					if (abs(g_firstDistance - distance) >= 5.0f)
					{
						float newFOV = roundf((atanf(prefDist / distance) * 2.0f) * 180.0f / PI);
						if (newFOV < 20.0f)
							newFOV = 20.0f;

						SetZoom(newFOV);
						g_firstDistance = distance;
					}

					RotateCamera(camera, player, g_refTarget, controller, false);
				}
				else if (!g_directing)
				{
					// opening: ACC's turn toward the NPC with the game camera, then the director
					// takes over. If the turn can't finish (pitch limits, furniture, ...), don't wait
					ThirdPersonZoom(camera, tps);
					float targetDist = RotateCamera(camera, player, g_refTarget, controller, true);

					g_settleTimer += *(float*)g_deltaTimeAddr;
					if (targetDist <= 0.001f || g_settleTimer >= kSettleTimeout)
						g_directing = true;
				}
				else if (!g_shotPlaced)
				{
					// no shot can be placed here (creature, dragon, no room): ACC's lock-on
					ThirdPersonZoom(camera, tps);
					RotateCamera(camera, player, g_refTarget, controller, false);
				}
			}
		}

		return player->GetEquippedWeapon(isLeftHand);
	}

	void OnPlayerDeath()
	{
		g_refTarget = nullptr;
		g_directing = false;
		g_shotPlaced = false;

		PlayerCamera* camera = PlayerCamera::GetSingleton();
		if (camera)
		{
			camera->worldFOV = DefaultWorldFOV();
			camera->firstPersonFOV = DefaultFirstFOV();
		}
	}

	// FECKIN' PHYSICS
	/*
	float GetThirdPersonCameraHeight_Hook(Tralala::Actor * actor)
	{
		Tralala::PlayerCharacter* player = Tralala::PlayerCharacter::GetSingleton();

		static float playerHeight = 0.0f;
		static float npcHeight = 0.0f;

		if (!Settings::bSwitchTarget || !Tralala::MenuTopicManager::GetSingleton()->isInDialogueState
			|| !g_refTarget)
		{
			playerHeight = 0.0f;
			npcHeight = 0.0f;

			return actor->GetCameraHeight();
		}

		NiPoint3 headPos;
		bool ret = false;

		if (!actor->GetTargetHeadNodePosition(&headPos, &ret))
			actor->GetMarkerPosition(&headPos);

		float headPosZ = headPos.z - actor->pos.z;

		if (actor->actorState.IsWeaponDrawn() || actor->IsSneaking()
			|| !actor->IsNotInFurniture())
			headPosZ += 5.0f;

		if (actor == player)
		{
			npcHeight = 0.0f;

			if (playerHeight == 0.0f)
			{
				playerHeight = headPosZ;
				return headPosZ;
			}

			if (!actor->IsNotInFurniture())
				return playerHeight;

			if ((headPosZ - playerHeight) >= 3.0f)
				playerHeight += 0.5f;
			else if ((headPosZ - playerHeight) <= -3.0f)
				playerHeight -= 0.5f;

			return playerHeight;
		}
		else
		{
			playerHeight = 0.0f;

			if (npcHeight == 0.0f)
			{
				npcHeight = headPosZ;
				return headPosZ;
			}

			if (!actor->IsNotInFurniture())
				return npcHeight;

			if ((headPosZ - npcHeight) >= 3.0f)
				npcHeight += 0.5f;
			else if ((headPosZ - npcHeight) <= -3.0f)
				npcHeight -= 0.5f;

			return npcHeight;
		}
	}
	*/

	float GetThirdPersonCameraHeight_Hook(Actor* actor)
	{
		static float npcCamPosZ = 0.0f;

		if (!g_zoom || !MenuTopicManager::GetSingleton()->isInDialogueState
			|| !g_refTarget)
		{
			npcCamPosZ = 0.0f;
			return actor->GetCameraHeight();
		}

		NiPoint3 headPos;
		bool ret = true;

		if (!actor->GetTargetHeadNodePosition(&headPos, &ret))
		{
			ret = false;
			actor->GetMarkerPosition(&headPos);
		}

		float camPosZ = headPos.z - actor->pos.z;

		PlayerCharacter* player = PlayerCharacter::GetSingleton();
		if (actor == player)
		{
			if (!actor->IsNotInFurniture())
				return camPosZ + 6.0f;

			return actor->GetCameraHeight();
		}
		else
		{
			if (!ret)
				return camPosZ;

			if (actor->IsInAir() || actor->IsSneaking())
				return camPosZ;

			if (actor->actorState.IsWeaponDrawn() ||
				!actor->IsNotInFurniture())
			{
				if (npcCamPosZ <= 0.0f)
					npcCamPosZ = camPosZ + 6.0f;

				return npcCamPosZ;
			}

			return camPosZ;
		}
	}


	// ---- UCC director ------------------------------------------------------------------------
	// The camera stays attached to the player, as in vanilla. In third person, once ACC's opening
	// turn is done, the director films the conversation:
	//  - it keeps its own record of whose turn it is and when NPC lines start (read-only: it only
	//    looks at the same "is the NPC speaking" state ACC always used),
	//  - it decides when to cut (turn change, every N-M lines, long lines, back from first person),
	//  - it places each shot as a locked position written into the third-person camera here, in
	//    ACC's collision hook, the slot ACC already wrote for its "fake first person", and aims
	//    through the camera's free-look offset, as ACC did.
	// Nothing else in the game is touched. When no shot fits (creatures, dragons, cramped spots)
	// the game's own camera and ACC's lock-on run instead.

	constexpr float kTurnDebounce = 0.35f;	// NPC quiet this long = the player's turn (ACC: 10 frames;
											// longer, so a pause between two lines isn't a turn)
	constexpr float kMinCutGap = 1.5f;		// a shot is always on screen at least this long
	constexpr float kProbeMargin = 10.0f;	// the view check reaches this far past the camera
	constexpr float kActorDrift = 50.0f;	// either person moved this far since the cut: cut again
	constexpr float kListenerClear = 50.0f;	// shots from beyond the listener keep this far from them
	constexpr float kMotionHeadClear = 35.0f;	// a moving camera keeps this far from both heads

	struct Director
	{
		bool		active = false;
		bool		npcSpeaking = false;	// whose turn it is (debounced)
		bool		npcWasTalking = false;	// NPC voice last frame, for line starts
		float		quietTime = 0.0f;
		bool		placed = false;			// a shot owns the camera (else the game camera runs)
		Shots::Kind	kind = Shots::kNone;	// kNone while placed: the opening hold
		bool		subjectIsNpc = false;	// who is filmed (pair shots: both)
		bool		pair = false;
		bool		heldTurn = false;		// pair shot already held across one speaker change
		bool		pairDone = false;		// ... and the speaker changed again
		int			cutCount = 0;			// shots placed this conversation (rare shots wait for it)
		NiPoint3	camPos;
		NiPoint3	npcAnchor;
		NiPoint3	playerAnchor;
		float		aimRise = 0.0f;
		bool		snapAim = false;
		int			linesSinceCut = 0;
		int			cutEveryLines = 0;		// 0 = no line cuts
		float		shotTime = 0.0f;
		bool		menuOver = false;	// barter / container / training menu open over the dialogue
		NiPoint3	moveFrom;			// the shot's slow move: from the cut position to moveTo
		NiPoint3	moveTo;
		float		moveTime = 0.0f;
		float		moveSeconds = 0.0f;	// 0 = locked
		float		timedCutAt = 0.0f;		// 0 = no timed cut
		// A cut appears one frame after it is made. The game builds each frame's camera rotation
		// before our hook runs, so a new aim only shows a frame later; showing the new position
		// and FOV at once gave one frame of the new spot pointing the old way.
		bool		shown = false;			// last frame showed a directed shot (at shownPos)
		NiPoint3	shownPos;
		bool		deferShow = false;		// cut made this frame: show the old shot once more
		bool		revealPending = false;	// next frame: show the new shot (position + FOV)
		float		pendingFov = 0.0f;
	};

	static Director g_director;

	// the opening's last camera position, handed to the director so its first shot is exactly
	// what was on screen (no jump at the handoff)
	static NiPoint3 g_openingCamPos;
	static bool g_openingCamValid = false;

	static float WrapPi(float a)
	{
		while (a < -PI)
			a += 2.0f * PI;
		while (a > PI)
			a -= 2.0f * PI;
		return a;
	}

	// instant FOV change (cuts), instead of SetZoom's few-frame lerp
	static void SnapZoom(float targetFOV)
	{
		PlayerCamera* camera = PlayerCamera::GetSingleton();

		g_worldfovTo = targetFOV;
		g_firstfovTo = targetFOV;
		g_fovStep = 0;
		camera->worldFOV = targetFOV;
		camera->firstPersonFOV = targetFOV;
	}

	static bool HeadPos(Actor* actor, NiPoint3* out)
	{
		bool unused = true;
		return actor->GetTargetHeadNodePosition(out, &unused);
	}

	static float Length(const NiPoint3& v)
	{
		return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	}

	// Can `who` be seen from pos? The same cast ACC used for its own shots, reaching a little past
	// the camera so it doesn't end up flush against a wall.
	static bool ViewClear(PlayerCamera* camera, Actor* who, const NiPoint3& head, const NiPoint3& pos)
	{
		void* world = who->GetbhkWorldM();
		if (!world)
			return false;

		NiPoint3 from = head;
		from.x = who->pos.x;
		from.y = who->pos.y;

		NiPoint3 delta = pos - from;
		float len = Length(delta);
		NiPoint3 to = pos;
		if (len > 0.001f)
			to = pos + delta * (kProbeMargin / len);

		Havok::hkpRootCdPoint resultInfo;
		Actor* resultActor = nullptr;
		return !camera->GetClosestPoint(world, &from, &to, &resultInfo, &resultActor, 1.0f);
	}

	// Computes shot `kind`. False when it can't be used here: creature/dragon (no head node /
	// flying), unusual distance, or the view is blocked.
	static bool PlaceShot(Shots::Kind kind, PlayerCamera* camera, Actor* player, Actor* npc, bool subjectIsNpc,
		const Shots::Variation& v, NiPoint3* outPos, float* outFOV)
	{
		const Shots::Spec& spec = Shots::GetSpec(kind);

		if (player->IsFlyingActor() || npc->IsFlyingActor())
			return false;

		NiPoint3 playerHead, npcHead;
		if (!HeadPos(player, &playerHead) || !HeadPos(npc, &npcHead))
			return false;

		Actor* subject = subjectIsNpc ? npc : player;
		Actor* listener = subjectIsNpc ? player : npc;
		const NiPoint3& subjectHead = subjectIsNpc ? npcHead : playerHead;
		const NiPoint3& listenerHead = subjectIsNpc ? playerHead : npcHead;

		float dx = listenerHead.x - subjectHead.x;
		float dy = listenerHead.y - subjectHead.y;
		float eyeline = sqrtf(dx * dx + dy * dy);
		if (eyeline < 40.0f || eyeline > 400.0f)
			return false;

		// u: subject -> listener; r: the listener's right (the listener faces the subject)
		float ux = dx / eyeline, uy = dy / eyeline;
		float rx = -uy, ry = ux;

		NiPoint3 pos;
		bool found = false;
		float fov = 0.0f;

		if (spec.anchor == Shots::Anchor::kListener)
		{
			// pulled in when the room is tight; ACC's shot goes down to its "fake first person"
			for (float scale : { 1.0f, 0.5f })
			{
				float back = spec.dist * scale * v.distScale;
				float lateral = spec.offset * scale * spec.side;
				pos.x = listenerHead.x + ux * back + rx * lateral;
				pos.y = listenerHead.y + uy * back + ry * lateral;
				pos.z = listenerHead.z + spec.rise + v.rise;

				if (ViewClear(camera, subject, subjectHead, pos))
				{
					found = true;
					break;
				}
			}

			if (!found && kind <= Shots::kOverShoulderLeft)
			{
				pos.x = listenerHead.x - ux * 10.0f;	// just in front of the listener's eyes
				pos.y = listenerHead.y - uy * 10.0f;
				pos.z = listenerHead.z + 4.0f;
				found = ViewClear(camera, subject, subjectHead, pos);
			}
		}
		else if (spec.anchor == Shots::Anchor::kSubject)
		{
			float dist = spec.dist * eyeline;
			if (dist < spec.minDist) dist = spec.minDist;
			if (dist > spec.maxDist) dist = spec.maxDist;
			dist *= v.distScale;

			bool between = spec.dist < 1.0f;	// between the two, or from beyond the listener
			if (between && dist > 0.6f * eyeline)
				dist = 0.6f * eyeline;			// stay clear of the listener
			if (dist < 40.0f)
				return false;

			float yaw = (std::max)(8.0f, spec.angle + v.angle) * PI / 180.0f;
			float dirX = ux * cosf(yaw) + rx * spec.side * sinf(yaw);
			float dirY = uy * cosf(yaw) + ry * spec.side * sinf(yaw);

			pos.x = subjectHead.x + dirX * dist;
			pos.y = subjectHead.y + dirY * dist;
			pos.z = subjectHead.z + spec.rise + v.rise;

			if (!between && Length(pos - listenerHead) < kListenerClear)
				return false;

			found = ViewClear(camera, subject, subjectHead, pos);
		}
		else	// kPair: both people, side-on; frame of reference is the player's, so it doesn't
		{		// depend on who is speaking
			float px = playerHead.x - npcHead.x;
			float py = playerHead.y - npcHead.y;
			float pairDist = sqrtf(px * px + py * py);
			px /= pairDist;
			py /= pairDist;
			float sx = -py, sy = px;	// the player's right (the player faces the NPC)

			float yaw = (spec.angle + v.angle) * PI / 180.0f;
			float dirX = sx * spec.side * cosf(yaw) + px * sinf(yaw);
			float dirY = sy * spec.side * cosf(yaw) + py * sinf(yaw);

			NiPoint3 mid = (playerHead + npcHead) * 0.5f;
			float halfExtent = pairDist * 0.5f + spec.frame;

			for (float tryFov : { spec.fov, spec.fov + 20.0f })	// further back, or closer and wider
			{
				float dist = halfExtent / tanf(tryFov * 0.5f * PI / 180.0f) * v.distScale;
				if (dist < 60.0f)
					dist = 60.0f;

				pos.x = mid.x + dirX * dist;
				pos.y = mid.y + dirY * dist;
				pos.z = mid.z + spec.rise + v.rise;

				if (ViewClear(camera, npc, npcHead, pos) && ViewClear(camera, player, playerHead, pos))
				{
					found = true;
					fov = roundf((atanf(halfExtent / dist) * 2.0f) * 180.0f / PI);
					break;
				}
			}
		}

		if (!found)
			return false;

		if (spec.anchor != Shots::Anchor::kPair)
		{
			float dist = Length(subjectHead - pos);
			if (dist < 1.0f)
				return false;
			fov = roundf((atanf(kThirdFrame * spec.frame / dist) * 2.0f) * 180.0f / PI);
		}

		if (fov < 20.0f) fov = 20.0f;
		if (fov > 80.0f) fov = 80.0f;

		*outPos = pos;
		*outFOV = fov;
		return true;
	}

	static void ResetCutCounters(Director& d)
	{
		d.linesSinceCut = 0;
		d.shotTime = 0.0f;

		d.cutEveryLines = Settings::iCutEveryMinLines > 0 ?
			Shots::RandomInt(Settings::iCutEveryMinLines, (std::max)(Settings::iCutEveryMinLines, Settings::iCutEveryMaxLines)) : 0;

		d.timedCutAt = Settings::fTimedCutMin > 0.0f ?
			Shots::RandomFloat(Settings::fTimedCutMin, (std::max)(Settings::fTimedCutMin, Settings::fTimedCutMax)) : 0.0f;

		// accent shots (close-up, low and high angle) are brief: one line at most, and a short
		// hold while the player chooses. Pair shots are the reverse: they hold longer.
		// A rule turned off in the INI (0) stays off.
		if (d.placed && d.kind != Shots::kNone)
		{
			const Shots::Spec& spec = Shots::GetSpec(d.kind);
			if (spec.minLines > 0 && d.cutEveryLines > 0 && d.cutEveryLines < spec.minLines)
				d.cutEveryLines = spec.minLines;
			if (spec.minTime > 0.0f && d.timedCutAt > 0.0f && d.timedCutAt < spec.minTime)
				d.timedCutAt = spec.minTime;
			if (spec.maxLines > 0 && (d.cutEveryLines <= 0 || d.cutEveryLines > spec.maxLines))
				d.cutEveryLines = spec.maxLines;
			if (spec.maxTime > 0.0f && (d.timedCutAt <= 0.0f || d.timedCutAt > spec.maxTime))
				d.timedCutAt = spec.maxTime;
		}
	}

	static void Hold(Director& d, PlayerCharacter* player, Actor* npc)
	{
		d.npcAnchor = npc->pos;
		d.playerAnchor = player->pos;
		d.heldTurn = false;
		d.pairDone = false;
		ResetCutCounters(d);
	}

	// The 30-degree rule: a cut that keeps the same subject must change the view clearly - at
	// least ~30 degrees around them, or a clearly different framing. Anything closer reads as
	// the camera jumping a little instead of cutting.
	constexpr float kDegToRad = 3.1415927f / 180.0f;

	static bool JumpCut(const Director& d, PlayerCamera* camera, PlayerCharacter* player, Actor* npc,
		bool subjectIsNpc, Shots::Kind kind, const NiPoint3& pos, float fov)
	{
		bool newPair = Shots::IsPair(kind);
		if (!d.placed || d.pair != newPair || (!newPair && d.subjectIsNpc != subjectIsNpc))
			return false;	// a different subject is always a real cut

		NiPoint3 anchor;
		if (newPair)
		{
			NiPoint3 npcHead, playerHead;
			if (!HeadPos(npc, &npcHead) || !HeadPos(player, &playerHead))
				return false;
			anchor = (npcHead + playerHead) * 0.5f;
		}
		else if (!HeadPos(subjectIsNpc ? npc : static_cast<Actor*>(player), &anchor))
			return false;

		NiPoint3 a = d.camPos - anchor;
		NiPoint3 b = pos - anchor;
		float la = Length(a), lb = Length(b);
		if (la < 1.0f || lb < 1.0f)
			return false;

		float cosAngle = (a.x * b.x + a.y * b.y + a.z * b.z) / (la * lb);
		if (cosAngle < cosf(30.0f * kDegToRad))
			return false;	// moved far enough around

		const float halfRad = 0.5f * kDegToRad;
		float oldSize = la * tanf(camera->worldFOV * halfRad);
		float newSize = lb * tanf(fov * halfRad);
		float ratio = newSize / oldSize;
		return ratio > 0.67f && ratio < 1.5f;	// and about the same size
	}

	static Shots::Variation RandomVariation()
	{
		Shots::Variation v;
		float s = Settings::fShotVariation;
		if (s > 0.0f)
		{
			v.angle = Shots::RandomFloat(-5.0f, 5.0f) * s;
			v.distScale = (std::max)(0.5f, 1.0f + Shots::RandomFloat(-0.1f, 0.1f) * s);
			v.rise = Shots::RandomFloat(-5.0f, 5.0f) * s;
		}
		return v;
	}

	// Plans the placed shot's slow move (Shots::GetMotion). The end of the move must be as good a
	// position as the start: clear of both heads, with the subject (both, for pair shots) in
	// view. If it isn't, the shot simply stays locked. Returns what was planned, for the log.
	static const char* PlanMotion(Director& d, PlayerCamera* camera, PlayerCharacter* player, Actor* npc)
	{
		d.moveFrom = d.moveTo = d.camPos;
		d.moveTime = 0.0f;
		d.moveSeconds = 0.0f;

		Shots::Motion m = Shots::GetMotion(d.kind);
		float amount = m.amount * Settings::fCameraMotion;
		if (m.move == Shots::Move::kNone || amount <= 0.0f || m.seconds <= 0.0f)
			return "none";

		NiPoint3 playerHead, npcHead;
		if (!HeadPos(player, &playerHead) || !HeadPos(npc, &npcHead))
			return "none";

		Actor* subject = d.subjectIsNpc ? npc : static_cast<Actor*>(player);
		const NiPoint3& subjectHead = d.subjectIsNpc ? npcHead : playerHead;
		const NiPoint3& listenerHead = d.subjectIsNpc ? playerHead : npcHead;
		NiPoint3 anchor = d.pair ? (playerHead + npcHead) * 0.5f : subjectHead;

		NiPoint3 off = d.camPos - anchor;
		NiPoint3 end = d.camPos;

		switch (m.move)
		{
		case Shots::Move::kPushIn:
			end = anchor + off * (1.0f - (std::min)(amount, 0.5f));
			break;

		case Shots::Move::kRise:
			end.z += amount;
			break;

		case Shots::Move::kOrbit:
		{
			// singles turn toward the eyeline (more of the face); pair shots either way
			float sign;
			if (d.pair)
				sign = Shots::RandomInt(0, 1) ? 1.0f : -1.0f;
			else
			{
				NiPoint3 toListener = listenerHead - anchor;
				sign = off.x * toListener.y - off.y * toListener.x > 0.0f ? 1.0f : -1.0f;
			}

			float a = (std::min)(amount, 30.0f) * sign * PI / 180.0f;
			end.x = anchor.x + off.x * cosf(a) - off.y * sinf(a);
			end.y = anchor.y + off.x * sinf(a) + off.y * cosf(a);
			break;
		}

		default:
			break;
		}

		if (Length(end - playerHead) < kMotionHeadClear || Length(end - npcHead) < kMotionHeadClear ||
			Length(d.camPos - playerHead) < kMotionHeadClear || Length(d.camPos - npcHead) < kMotionHeadClear)
			return "none (too close)";

		bool clear = d.pair ?
			ViewClear(camera, npc, npcHead, end) && ViewClear(camera, player, playerHead, end) :
			ViewClear(camera, subject, subjectHead, end);
		if (!clear)
			return "none (blocked)";

		d.moveTo = end;
		d.moveSeconds = m.seconds;
		return Shots::MoveName(m.move);
	}

	static void Cut(PlayerCamera* camera, PlayerCharacter* player, Actor* npc, const char* reason)
	{
		Director& d = g_director;

		// a shot still waiting to be shown takes its FOV now, so its state is never half-applied
		if (d.revealPending)
		{
			d.revealPending = false;
			SnapZoom(d.pendingFov);
		}

		bool subjectIsNpc = d.npcSpeaking;	// film whoever is speaking

		// no repeats: the same type on the same person (or the same pair shot) is not a cut, and
		// neither is its mirror (only the side changes). Across a speaker change the mirror is
		// the classic reverse shot and stays allowed.
		bool repeat = d.placed && d.kind != Shots::kNone && (d.pair || d.subjectIsNpc == subjectIsNpc);

		bool allowed[Shots::kCount];
		for (int i = 0; i < Shots::kCount; i++)
		{
			allowed[i] = !(repeat && (i == d.kind || i == (d.kind ^ 1))) &&
				(!Shots::GetSpec((Shots::Kind)i).rare || d.cutCount >= Shots::kRareAfterCuts);	// rare shots: longer conversations
		}

		Shots::Kind kind;
		NiPoint3 pos;
		float fov = 0.0f;
		std::string skipped;	// debug: types that didn't fit here
		while ((kind = Shots::Pick(allowed)) != Shots::kNone)
		{
			Shots::Variation v = RandomVariation();
			bool fits = PlaceShot(kind, camera, player, npc, subjectIsNpc, v, &pos, &fov) ||
				(Settings::fShotVariation > 0.0f && PlaceShot(kind, camera, player, npc, subjectIsNpc, Shots::Variation(), &pos, &fov));
			bool similar = fits && JumpCut(d, camera, player, npc, subjectIsNpc, kind, pos, fov);
			if (fits && !similar)
				break;
			allowed[kind] = false;
			if (Settings::bDebug)
				skipped += std::string(skipped.empty() ? "" : ", ") + Shots::Name(kind) + (similar ? " (too similar)" : "");
		}


		const char* who = subjectIsNpc ? "NPC" : "player";

		if (kind == Shots::kNone && d.placed && (repeat || d.kind == Shots::kNone) &&
			(d.pair || d.subjectIsNpc == subjectIsNpc))
		{
			ResetCutCounters(d);	// nothing else fits: keep the current shot
			DebugLog("cut (%s): nothing else fits, keeping %s | skipped: %s", reason,
				d.kind == Shots::kNone ? "the opening view" : Shots::Name(d.kind), skipped.empty() ? "-" : skipped.c_str());
			return;
		}

		d.kind = kind;
		d.placed = kind != Shots::kNone;
		d.subjectIsNpc = subjectIsNpc;
		d.pair = Shots::IsPair(kind);
		Hold(d, player, npc);

		if (!d.placed)
		{
			g_thirdDistance = 0.0f;	// game camera: ACC's zoom recomputes
			DebugLog("cut (%s): no shot fits, game camera + lock-on | skipped: %s", reason,
				skipped.empty() ? "-" : skipped.c_str());
			return;
		}

		d.camPos = pos;
		d.aimRise = Shots::GetSpec(kind).aimRise;
		d.snapAim = true;
		d.cutCount++;

		// from a shot on screen, the new one appears next frame, all at once (see Director)
		if (d.shown)
		{
			d.deferShow = true;
			d.pendingFov = fov;
		}
		else
			SnapZoom(fov);

		const char* move = PlanMotion(d, camera, player, npc);

		DebugLog("cut (%s): %s of %s, fov %.0f, move: %s, next line cut after %d lines | skipped: %s", reason,
			Shots::Name(kind), d.pair ? "both" : who, fov, move, d.cutEveryLines, skipped.empty() ? "-" : skipped.c_str());
	}

	// Aims the camera at target through its free-look offset (ACC's math): snaps on the cut
	// frame, then follows small movements smoothly.
	static void Aim(ThirdPersonState* tps, PlayerCamera* camera, PlayerCharacter* player, const NiPoint3& target, bool* snap)
	{
		NiPoint3 delta = target - tps->camPos;

		float xy = sqrtf(delta.x * delta.x + delta.y * delta.y);
		float rotZ = atan2f(delta.x, delta.y);
		float rotX = atan2f(delta.z, xy);

		float camRotX = tps->diffRotX - player->rot.x;
		float diffZ = WrapPi(rotZ - camera->camRotZ);
		float diffX = WrapPi(rotX - camRotX);

		// the cut frame turns all the way; after that only the smooth follow. (ACC kept snapping
		// until the error was below 0.001 rad, which chases a moving head frame by frame - a few
		// frames of jitter right after a cut, worst on close-ups at the start of a line.)
		if (*snap)
			*snap = false;
		else
		{
			float follow = *(float*)g_deltaTimeAddr * 2.0f;	// ~0.5 s to catch up
			if (follow > 1.0f) follow = 1.0f;
			diffZ *= follow;
			diffX *= follow;
		}

		tps->diffRotZ += diffZ;
		tps->diffRotX += diffX;
	}

	static bool Drifted(const NiPoint3& now, const NiPoint3& then)
	{
		NiPoint3 moved = now - then;
		return moved.x * moved.x + moved.y * moved.y > kActorDrift * kActorDrift;
	}

	// One directed frame. True when a shot owns the camera (tps->camPos written).
	static bool DirectorFrame(ThirdPersonState* tps, PlayerCamera* camera, PlayerCharacter* player, Actor* npc)
	{
		Director& d = g_director;
		MenuTopicManager* mtm = MenuTopicManager::GetSingleton();
		float dt = *(float*)g_deltaTimeAddr;

		bool npcTalking = npc->IsTalking();
		bool npcTurn = (npcTalking || mtm->unk70) && !mtm->unkB9;	// ACC's "the NPC is speaking"
		const char* reason = nullptr;	// set = cut now
		bool turnChanged = false;
		bool lineStarted = false;

		if (!d.active)
		{
			d = Director();
			d.active = true;
			d.npcSpeaking = npcTurn;
			d.npcWasTalking = npcTalking;
			g_viewLeft = false;

			if (g_openingCamValid)
			{
				// first shot: hold what the opening showed (the NPC from behind the player)
				d.placed = true;
				d.subjectIsNpc = true;
				d.camPos = g_openingCamPos;
				Hold(d, player, npc);
				DebugLog("opening done: holding the opening view (%s's turn)", npcTurn ? "NPC" : "player");
			}
			else
				reason = "start";

			g_openingCamValid = false;
		}
		else
		{
			if (npcTurn)
			{
				d.quietTime = 0.0f;
				if (!d.npcSpeaking)
				{
					d.npcSpeaking = true;
					turnChanged = true;
				}
				else if (npcTalking && !d.npcWasTalking)
					lineStarted = true;	// next line of the same turn
			}
			else
			{
				d.quietTime += dt;
				if (d.npcSpeaking && d.quietTime >= kTurnDebounce)
				{
					d.npcSpeaking = false;
					turnChanged = true;	// the player's turn
				}
			}

			d.npcWasTalking = npcTalking;

			if (g_viewLeft)
			{
				g_viewLeft = false;
				d.shown = false;	// the old shot is long gone: no frame to repeat
				reason = "back from first person";
			}
		}

		if (turnChanged)
		{
			DebugLog("turn: %s", d.npcSpeaking ? "NPC" : "player");

			// a pair shot belongs to nobody: it may stay through one speaker change
			if (d.placed && d.pair)
			{
				if (d.heldTurn)
					d.pairDone = true;
				d.heldTurn = true;
			}
		}

		// a barter, container or training menu over the conversation: the shot holds still and its
		// timers wait, so cutting picks up where it left off once the menu closes
		bool menuOver = *(UInt32*)g_barterHandle || *(UInt32*)g_containerHandle || g_isTrainingMenu;
		if (menuOver != d.menuOver)
		{
			d.menuOver = menuOver;
			DebugLog(menuOver ? "menu open: cuts paused" : "menu closed: cuts resume");
		}
		if (!menuOver)
			d.shotTime += dt;

		// every shot stays on screen at least kMinCutGap (except the cut back from first person).
		// The speaker cut is a state, not an event: it happens once the shot shows the wrong
		// person and has been up long enough, and quietly drops if the speaker switches back
		// in the meantime (a short pause between two lines).
		bool canCut = !menuOver && d.shotTime >= kMinCutGap;

		if (!reason && canCut && (d.pair ? d.pairDone : d.subjectIsNpc != d.npcSpeaking))
			reason = "speaker";

		if (lineStarted && d.cutEveryLines > 0 && !menuOver)
		{
			d.linesSinceCut++;
			DebugLog("NPC line (%d of %d before a cut)", d.linesSinceCut, d.cutEveryLines);

			if (!reason && d.linesSinceCut >= d.cutEveryLines && d.shotTime >= Settings::fMinShotTime &&
				d.shotTime >= kMinCutGap)
				reason = "lines";
		}

		// timed: only while the player reads the topic list and nobody speaks, so the sound never
		// jumps mid-line (also not while a DBVO line plays: the list is hidden then)
		if (!reason && canCut && d.timedCutAt > 0.0f && d.shotTime >= d.timedCutAt &&
			!d.npcSpeaking && g_topicsShown && !player->IsTalking())
			reason = "timed";

		if (!reason && canCut && d.placed && (Drifted(npc->pos, d.npcAnchor) || Drifted(player->pos, d.playerAnchor)))
			reason = "moved";

		if (reason)
			Cut(camera, player, npc, reason);
		if (!d.placed)
		{
			d.shown = false;	// the game camera has it
			d.deferShow = d.revealPending = false;
			return false;
		}

		// the cut made last frame shows now: position, FOV and (already turned) aim together
		bool reveal = d.revealPending;
		if (reveal)
		{
			d.revealPending = false;
			SnapZoom(d.pendingFov);
		}

		// the shot's slow move: eases in and out (no jolt at the cut, no stop), then holds
		if (d.moveSeconds > 0.0f && d.moveTime < d.moveSeconds)
		{
			d.moveTime += dt;
			float t = (std::min)(1.0f, d.moveTime / d.moveSeconds);
			float e = t * t * (3.0f - 2.0f * t);
			d.camPos = d.moveFrom + (d.moveTo - d.moveFrom) * e;
		}

		tps->camPos = d.camPos;

		// a cut is a new shot: drop the game's easing out of a past camera collision. Otherwise,
		// when the old shot had brushed against something, the game glides the camera from the
		// old spot to the new one for half a second. FLT_MAX is the game's own "nothing to ease".
		if (d.snapAim || reveal)
			tps->collisionBlend = FLT_MAX;

		NiPoint3 target;
		if (d.pair)
		{
			NiPoint3 npcNeck, playerNeck;
			npc->GetTargetNeckPosition(&npcNeck);
			player->GetTargetNeckPosition(&playerNeck);
			target = (npcNeck + playerNeck) * 0.5f;
		}
		else
		{
			Actor* subject = d.subjectIsNpc ? npc : static_cast<Actor*>(player);
			subject->GetTargetNeckPosition(&target);
		}
		target.z += d.aimRise;
		Aim(tps, camera, player, target, &d.snapAim);	// aims from the new position

		// cut frame: this frame's rotation is already the old shot's, so show the old position
		// with it once more; the new shot appears next frame
		if (d.deferShow)
		{
			d.deferShow = false;
			d.revealPending = true;
			tps->camPos = d.shownPos;
		}

		d.shownPos = tps->camPos;
		d.shown = true;
		return true;
	}

	void TPCamProcessCollision_Hook(ThirdPersonState* tps)
	{
		PlayerCharacter* player = PlayerCharacter::GetSingleton();
		PlayerCamera* camera = (PlayerCamera*)tps->camera;
		MenuTopicManager* mtm = MenuTopicManager::GetSingleton();

		static bool isFade = false;

		bool inConversation = g_zoom && g_lock && g_refTarget && mtm && mtm->isInDialogueState &&
			player->parentCell && camera->cameraRefHandle == PlayerRefHandle && ViewEnabled(camera);

		if (!inConversation)
		{
			isFade = false;
			g_director.active = false;
			g_shotPlaced = false;
			g_openingCamValid = false;
			return tps->ProcessCameraCollision();
		}

		if (!g_directing)
		{
			g_director.active = false;
			g_shotPlaced = false;

			// opening (ACC): if the game starts fading the player out because the room is too
			// tight, look from the player's eyes instead ("fake first person")
			if (camera->objectFadeHandle == PlayerRefHandle)
				isFade = true;

			if (!isFade || camera->objectFadeHandle == PlayerRefHandle)
				tps->ProcessCameraCollision();
			else
			{
				NiPoint3 headPos;
				if (!HeadPos(player, &headPos))
					player->GetMarkerPosition(&headPos);

				if (player->loadedState && player->loadedState->node)
				{
					NiPoint3 offset(0.0f, 5.0f, 5.0f);	// ACC's shipped iHumanCamOffset
					tps->camPos = headPos + player->loadedState->node->m_worldTransform.rot * offset;
				}
				else
					tps->camPos = headPos;
			}

			g_openingCamPos = tps->camPos;
			g_openingCamValid = true;
			return;
		}

		g_shotPlaced = DirectorFrame(tps, camera, player, g_refTarget);
		if (!g_shotPlaced)
			return tps->ProcessCameraCollision();
	}

	bool CameraProcessCollision_Hook(PlayerCamera* camera, NiPoint3* camPos, bool isFade)
	{
		PlayerCharacter* player = PlayerCharacter::GetSingleton();

		// the director films close to the player: keep the player from being faded out (ACC)
		if (g_zoom && MenuTopicManager::GetSingleton()->isInDialogueState
			&& g_refTarget && camera->cameraRefHandle == PlayerRefHandle && player->processManager)
		{
			if (camera->objectFadeHandle == PlayerRefHandle)
			{
				camera->objectFadeHandle = InvalidRefHandle();
				if (player->processManager->unk10)
				{
					UInt32 unkVar = player->processManager->unk10->unk130;
					if (unkVar == 2)
					{
						player->Unk_0x5ECF90();
					}
				}
			}

			isFade = false;
		}

		return camera->ProcessCollision(camPos, isFade);
	}

	bool SetFreeLook(ThirdPersonState* tps, bool freeLook)
	{
		PlayerCamera* camera = (PlayerCamera*)tps->camera;

		// free look during the conversation, so the camera can be aimed apart from the player (ACC)
		if (g_zoom && MenuTopicManager::GetSingleton()->isInDialogueState
			&& g_refTarget /*&& (!camera->isWeapSheathed || camera->cameraRefHandle != PlayerRefHandle)*/)
		{
			freeLook = true;
		}

		return freeLook;
	}

	void SetTargetLocationHook(ActorProcessManager* apm, TESObjectREFR* source, NiPoint3* location)
	{

		if (!Settings::bHeadTracking)
			return apm->SetTargetLocation(source, location);

		if (source != PlayerCharacter::GetSingleton())
			return apm->SetTargetLocation(source, location);

		if (!g_refTarget)
			return apm->SetTargetLocation(source, location);

		NiPoint3 pos;
		g_refTarget->GetMarkerPosition(&pos);

		return apm->SetTargetLocation(source, &pos);
	}

	bool ClearHeadTrackingTargetHook(Actor* source)
	{

		SInt32 updateActorPerFrame = *(SInt32*)g_actorPerFrameAddr;
		if (*(SInt32*)g_updateActorAddr > updateActorPerFrame)
		{
			return true;
		}
		else
		{
			PlayerCharacter* player = PlayerCharacter::GetSingleton();
			MenuTopicManager* mtm = MenuTopicManager::GetSingleton();

			if (source == player)
			{
				if (Settings::bHeadTracking && Settings::bConversationHT &&
					(!mtm->isInDialogueState || !g_refTarget))
					return true;
			}

			return false;
		}
	}

	void BeginSavingHook()
	{
		PlayerCharacter* player = PlayerCharacter::GetSingleton();

		if (player)
		{
			g_isNPC = player->GetIsNPCAnimVar();

			if (player->SetIsNPCAnimVar())
				_MESSAGE("Reset IsNPC animation variable.");
		}
	}

	void FinishSavingHook()
	{
		PlayerCharacter* player = PlayerCharacter::GetSingleton();

		if (player && g_isNPC)
			player->SetIsNPCAnimVar(true);
	}

}

extern "C"
{

	__declspec(dllexport) SKSEPluginVersionData SKSEPlugin_Version =
	{
		SKSEPluginVersionData::kVersion,

		MAKE_EXE_VERSION(1, 0, 0),
		"Ultimate Conversation Camera",

		"JimmyTheHeadcrab (based on ACC by NasGorTelorCeplok)",
		"",

		0,
		// signature scanning + 1.6.629+ struct layout; SKSE 2.3.x refuses signatures-only plugins on 1.6.629+
		SKSEPluginVersionData::kVersionIndependent_Signatures | SKSEPluginVersionData::kVersionIndependent_StructsPost629,
		{ 0 },

		0,	// works with any version of the script extender. you probably do not need to put anything here
	};

	bool SKSEPlugin_Load(const SKSEInterface* skse)
	{
		gLog.OpenRelative(CSIDL_MYDOCUMENTS, "\\My Games\\Skyrim Special Edition\\SKSE\\Ultimate Conversation Camera.log");

		g_pluginHandle = skse->GetPluginHandle();

		if (skse->isEditor)
		{
			_MESSAGE("loaded in editor, marking as incompatible");
			return false;
		}

		if (!g_branchTrampoline.Create(1024 * 64))
		{
			_ERROR("couldn't create branch trampoline. this is fatal. skipping remainder of init process.");
			return false;
		}

		if (!g_localTrampoline.Create(1024 * 64, g_moduleHandle))
		{
			_ERROR("couldn't create codegen buffer. this is fatal. skipping remainder of init process.");
			return false;
		}

		_MESSAGE("Load");

		MainGetAddresses();
		Tralala::UtilsGetAddresses();
		Tralala::PlayerCameraGetAddress();
		Tralala::ControlsGetAddresses();
		Tralala::ObjectRefGetAddresses();
		Tralala::ScaleformUtilGetAddresses();
		Menus::GetAddresses();
		Graphics::GetAddresses();
		Havok::GetAddresses();

		Settings::Load();

		Tralala::g_consoleOK = skse->runtimeVersion == RUNTIME_VERSION_1_7_104;
		_MESSAGE("debug output: %s, console: %s", Settings::bDebug ? "on" : "off", Tralala::g_consoleOK ? "yes" : "no (other runtime, log only)");


		{
			struct InstallHookDialogueMenu_Code : Xbyak::CodeGenerator {
				InstallHookDialogueMenu_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel1;
					Xbyak::Label retnLabel2;
					Xbyak::Label funcLabel;
					Xbyak::Label dialogueClose;

					push(rcx);
					push(rdx);
					push(r8);
					push(r9);
					sub(rsp, 0x20);

					mov(rcx, rdx);
					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);
					pop(r9);
					pop(r8);
					pop(rdx);
					pop(rcx);

					cmp(byte[rdx + 0x8], 0);
					je(dialogueClose);

					jmp(ptr[rip + retnLabel1]);

					L(funcLabel);
					dq(funcAddr);

					L(dialogueClose);
					jmp(ptr[rip + retnLabel2]);

					L(retnLabel1);
					dq(g_dialogueMenuAddr + 0x6);

					L(retnLabel2);
					dq(g_dialogueMenuAddr + 0xD6);
					//dq(g_dialogueMenuAddr + 0xD0); SE
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookDialogueMenu_Code code(codeBuf, GetFnAddr(Tralala::DialogueMenuEventHandler));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write6Branch(g_dialogueMenuAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookMenuEventHandler_Code : Xbyak::CodeGenerator {
				InstallHookMenuEventHandler_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel1;
					Xbyak::Label retnLabel2;
					Xbyak::Label funcLabel;
					Xbyak::Label notdialogueMenu;

					push(rcx);
					push(rdx);
					push(r8);
					push(r9);
					sub(rsp, 0x20);

					mov(rcx, rdx);
					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);
					pop(r9);
					pop(r8);
					pop(rdx);
					pop(rcx);

					cmp(qword[rdx], r8);
					jne(notdialogueMenu);

					jmp(ptr[rip + retnLabel1]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel1);
					dq(g_raceMenuAddr + 0x6);

					L(notdialogueMenu);
					jmp(ptr[rip + retnLabel2]);

					L(retnLabel2);
					dq(g_raceMenuAddr + 0xF3);
					//dq(g_raceMenuAddr + 0xED); SE
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookMenuEventHandler_Code code(codeBuf, GetFnAddr(Tralala::MenuEventHandler));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write6Branch(g_raceMenuAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookOnCameraMove_Code : Xbyak::CodeGenerator {
				InstallHookOnCameraMove_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel;
					Xbyak::Label funcLabel;

					sub(rsp, 0x20);

					xor (edx, edx);
					//mov(rcx, rdi); SE
					mov(rcx, rsi);
					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);

					jmp(ptr[rip + retnLabel]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel);
					dq(g_onCameraMoveAddr + 0x5);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookOnCameraMove_Code code(codeBuf, GetFnAddr(Tralala::OnCameraMove));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write5Branch(g_onCameraMoveAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookDisablePlayerLook_Code : Xbyak::CodeGenerator {
				InstallHookDisablePlayerLook_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label normal;
					Xbyak::Label funcLabel;
					Xbyak::Label retn;

					push(rax);
					push(rcx);

					mov(cl, al);

					// UCC: lock-on is always on (bLockOn removed)

					push(rcx);
					push(rdx);
					sub(rsp, 0x20);

					mov(rax, Tralala::g_playerCameraAddr);
					xor (rdx, rdx);
					mov(ptr[rsp], rdx);
					lea(rdx, ptr[rsp]);
					mov(rcx, ptr[rax]);
					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);
					pop(rdx);
					pop(rcx);

					test(al, al);
					je(normal);

					mov(rax, Tralala::g_playerControlsAddr);
					mov(rax, ptr[rax]);
					mov(byte[rax + 0x1D8], 0x0);
					pop(rcx);
					pop(rax);
					jmp(ptr[rip + retn]);

					L(normal);
					mov(rax, Tralala::g_playerControlsAddr);
					mov(rax, ptr[rax]);
					mov(byte[rax + 0x1D8], cl);
					pop(rcx);
					pop(rax);
					jmp(ptr[rip + retn]);

					L(retn);
					dq(g_disablePlayerLookAddr + 0x6);

					L(funcLabel);
					dq(funcAddr);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookDisablePlayerLook_Code code(codeBuf, GetFnAddr(Tralala::IsValidFaceToFace));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write6Branch(g_disablePlayerLookAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookOnPlayerDeath_Code : Xbyak::CodeGenerator {
				InstallHookOnPlayerDeath_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label funcLabel;
					Xbyak::Label skip;
					Xbyak::Label retn1;
					Xbyak::Label retn2;

					test(al, al);
					je(skip);

					push(rcx);
					push(rdx);
					push(r8);
					push(r9);
					sub(rsp, 0x20);

					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);
					pop(r9);
					pop(r8);
					pop(rdx);
					pop(rcx);

					jmp(ptr[rip + retn2]);

					L(funcLabel);
					dq(funcAddr);

					L(skip);
					jmp(ptr[rip + retn1]);

					L(retn1);
					dq(g_onPlayerDeathAddr + 0x6);

					L(retn2);
					dq(g_onPlayerDeathAddr + 0x9B7);
					//dq(g_onPlayerDeathAddr + 0x856);  SE
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookOnPlayerDeath_Code code(codeBuf, GetFnAddr(Tralala::OnPlayerDeath));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write6Branch(g_onPlayerDeathAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookSetFreeLook_Code : Xbyak::CodeGenerator {
				InstallHookSetFreeLook_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label notfree;
					Xbyak::Label retnLabel1;
					Xbyak::Label retnLabel2;
					Xbyak::Label funcLabel;

					push(rax);
					push(rdx);
					sub(rsp, 0x20);

					mov(dl, dil);
					mov(rcx, rbx);
					call(ptr[rip + funcLabel]);

					mov(dil, al);

					add(rsp, 0x20);
					pop(rdx);
					pop(rax);

					cmp(byte[rbx + 0xDC], dil);

					je(notfree);

					jmp(ptr[rip + retnLabel1]);

					L(notfree);
					jmp(ptr[rip + retnLabel2]);

					L(retnLabel1);
					dq(g_freeLookAddr + 0x9);

					L(retnLabel2);
					dq(g_freeLookAddr + 0x84);
					//dq(g_freeLookAddr + 0x74); SE

					L(funcLabel);
					dq(funcAddr);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookSetFreeLook_Code code(codeBuf, GetFnAddr(Tralala::SetFreeLook));
			g_localTrampoline.EndAlloc(code.getCurr());

			if (!g_branchTrampoline.Write5Branch(g_freeLookAddr, uintptr_t(code.getCode())))
				return false;

			SafeWrite16(g_freeLookAddr + 0x5, NOP16);
		}

		{
			struct InstallHookTargetLocation_Code : Xbyak::CodeGenerator {
				InstallHookTargetLocation_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel;
					Xbyak::Label funcLabel;

					sub(rsp, 0x20);

					lea(r8, ptr[rsp + 0x58]);
					mov(rdx, rsi);
					mov(rcx, ptr[rsi + 0xF8]);
					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);

					jmp(ptr[rip + retnLabel]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel);
					dq(g_targetLocAddr + 0x5);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookTargetLocation_Code code(codeBuf, GetFnAddr(Tralala::SetTargetLocationHook));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write5Branch(g_targetLocAddr, uintptr_t(code.getCode())))
				return false;
		}


		{
			struct InstallHookClearTarget_Code : Xbyak::CodeGenerator {
				InstallHookClearTarget_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel1;
					Xbyak::Label retnLabel2;
					Xbyak::Label funcLabel;
					Xbyak::Label disable;

					push(rax);
					push(rcx);
					sub(rsp, 0x20);

					mov(rcx, rsi);
					call(ptr[rip + funcLabel]);

					test(al, al);
					jne(disable);

					add(rsp, 0x20);
					pop(rcx);
					pop(rax);
					mov(rax, ptr[rcx + 0x1F8]);
					jmp(ptr[rip + retnLabel2]);

					L(disable);
					add(rsp, 0x20);
					pop(rcx);
					pop(rax);
					mov(rax, ptr[rcx + 0x1F8]);
					jmp(ptr[rip + retnLabel1]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel1);
					dq(g_clearTargetAddr + 0x7A2);
					//dq(g_clearTargetAddr + 0x798); SE

					L(retnLabel2);
					dq(g_clearTargetAddr + 0x19);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookClearTarget_Code code(codeBuf, GetFnAddr(Tralala::ClearHeadTrackingTargetHook));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write6Branch(g_clearTargetAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookBeginSaving_Code : Xbyak::CodeGenerator {
				InstallHookBeginSaving_Code(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel;
					Xbyak::Label funcLabel;

					push(r9);
					push(r8);
					push(rdx);
					push(rcx);
					sub(rsp, 0x20);

					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);
					pop(rcx);
					pop(rdx);
					pop(r8);
					pop(r9);

					mov(qword[rbp + 0x40], 0xFFFFFFFFFFFFFFFE);
					jmp(ptr[rip + retnLabel]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel);
					dq(g_beginSaveAddr + 0x6);

				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookBeginSaving_Code code(codeBuf, GetFnAddr(Tralala::BeginSavingHook));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write6Branch(g_beginSaveAddr, uintptr_t(code.getCode())))
				return false;

			SafeWrite16(g_beginSaveAddr + 0x6, NOP16);
		}

		{
			struct InstallHookFinishSavingCode : Xbyak::CodeGenerator {
				InstallHookFinishSavingCode(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel;
					Xbyak::Label funcLabel;

					push(r9);
					push(r8);
					push(rdx);
					push(rcx);
					sub(rsp, 0x20);

					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);
					pop(rcx);
					pop(rdx);
					pop(r8);
					pop(r9);

					lea(rcx, qword[rsp + 0x58]);
					jmp(ptr[rip + retnLabel]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel);
					dq(g_finishSaveAddr + 0x5);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookFinishSavingCode code(codeBuf, GetFnAddr(Tralala::FinishSavingHook));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write5Branch(g_finishSaveAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookCameraHeightCode : Xbyak::CodeGenerator {
				InstallHookCameraHeightCode(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel;
					Xbyak::Label funcLabel;

					sub(rsp, 0x20);

					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);

					jmp(ptr[rip + retnLabel]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel);
					dq(g_thirdCamHeightAddr + 0x5);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookCameraHeightCode code(codeBuf, GetFnAddr(Tralala::GetThirdPersonCameraHeight_Hook));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write5Branch(g_thirdCamHeightAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookThirdCamColCode : Xbyak::CodeGenerator {
				InstallHookThirdCamColCode(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel;
					Xbyak::Label funcLabel;

					movss(dword[rbx + 0x8], xmm3); // overwritten code

					sub(rsp, 0x20);

					mov(rcx, rdi); // rdi = TP cam state
					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);

					jmp(ptr[rip + retnLabel]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel);
					dq(g_thirdCamColAddr + 0x5);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookThirdCamColCode code(codeBuf, GetFnAddr(Tralala::TPCamProcessCollision_Hook));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write5Branch(g_thirdCamColAddr, uintptr_t(code.getCode())))
				return false;
		}

		{
			struct InstallHookCameraCollisionCode : Xbyak::CodeGenerator {
				InstallHookCameraCollisionCode(void* buf, uintptr_t funcAddr) : Xbyak::CodeGenerator(4096, buf)
				{
					Xbyak::Label retnLabel;
					Xbyak::Label funcLabel;

					sub(rsp, 0x20);

					call(ptr[rip + funcLabel]);

					add(rsp, 0x20);

					jmp(ptr[rip + retnLabel]);

					L(funcLabel);
					dq(funcAddr);

					L(retnLabel);
					dq(g_camCollisionAddr + 0x5);
				}
			};

			void* codeBuf = g_localTrampoline.StartAlloc();
			InstallHookCameraCollisionCode code(codeBuf, GetFnAddr(Tralala::CameraProcessCollision_Hook));
			g_localTrampoline.EndAlloc(code.getCurr());


			if (!g_branchTrampoline.Write5Branch(g_camCollisionAddr, uintptr_t(code.getCode())))
				return false;
		}


		Menus::InstallHook();
		Graphics::InstallHook();

		SafeWrite8(g_firstFOVAddr + 0x3, 0xB8);	// change xmm6 to xmm7

		return true;
	}
}
