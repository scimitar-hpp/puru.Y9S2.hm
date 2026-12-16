#include "features.h"

inline const scimitar::BipedBoneID bones[] = {
  scimitar::NECK,
  scimitar::SPINE,
  scimitar::THORAX,
  scimitar::LUMBAR,
  scimitar::LCLAVICLE,
  scimitar::LSHOULDER,
  scimitar::LELBOW,
  scimitar::LHAND,
  scimitar::RCLAVICLE,
  scimitar::RSHOULDER,
  scimitar::RELBOW,
  scimitar::RHAND,
  scimitar::LHIP,
  scimitar::LKNEE,
  scimitar::LFOOT,
  scimitar::RHIP,
  scimitar::RKNEE,
  scimitar::RFOOT
}; inline const int numBones = sizeof(bones) / sizeof(bones[0]);

auto puru::ragebot() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;
	if (!Globals->Ragebot.bEnable) return;

	auto GameManager = scimitar::GameManager::get();
	if (!valid(GameManager)) return;

	auto [List, Size] = GameManager->getControllerList();
	if (!valid(List) || !Size) return;

	auto LocalController = GameManager->getLocalController();
	if (!valid(LocalController)) return;

	auto LocalPawn = LocalController->getPawn();
	if (!valid(LocalPawn)) return;

	auto LocalEntity = LocalPawn->getEntity();
	if (!valid(LocalEntity)) return;

	auto Weapon = LocalEntity->getWeaponItemComponent();
	if (!valid(Weapon)) return;

	auto R6CharacterComponent = LocalEntity->getR6CharacterComponent();
	if (!valid(R6CharacterComponent)) return;

	auto PhysicsWorld = R6CharacterComponent->getPhysicsWorld();
	if (!valid(PhysicsWorld)) return;

	auto CameraManager = AnvilNext::CameraManager::get();
	if (!valid(CameraManager)) return;

	float Closest = FLT_MAX;
	havok::ubiVector4 ClosestBone;
	havok::ubiVector2 ScreenBone;

	bool FoundTarget = false;

	ImVec2 ScreenCenter(GetSystemMetrics(SM_CXSCREEN) / 2.0f, GetSystemMetrics(SM_CYSCREEN) / 2.0f);

	havok::ubiVector4 NeckPos = LocalPawn->getBonePos(scimitar::BipedBoneID::NECK);
	havok::ubiVector3 pos = CameraManager->getViewMatrix().view_translation;
	havok::ubiVector4 Position = { pos.x, pos.y, pos.z, 0.0f };

	for (int i = 0; i < Size; ++i)
	{
		auto Controller = *reinterpret_cast< scimitar::Controller** >(List + (0x8 * i));
		if (!valid(Controller)) continue;

		if (Controller == LocalController) continue;

		auto Pawn = Controller->getPawn();
		if (!valid(Pawn)) continue;

		for (int b = 0; b < numBones; b++)
		{
			scimitar::BipedBoneID boneID = scimitar::BipedBoneID(bones[b]);
			havok::ubiVector4 BonePos = Pawn->getBonePos(boneID);

			auto CanShoot = PhysicsWorld->is_visible(Position, BonePos);

			if (CanShoot)
			{
				float distanceToCrosshair = std::sqrt(std::pow(ScreenBone.x - ScreenCenter.x, 2) + std::pow(ScreenBone.y - ScreenCenter.y, 2));
				if (distanceToCrosshair < Closest)
				{
					Closest = distanceToCrosshair;
					ClosestBone = BonePos;
					FoundTarget = true;
				}
			}
		}
	}

	if (FoundTarget)
	{
		static std::chrono::system_clock::time_point LastBullet = std::chrono::system_clock::now();
		std::chrono::system_clock::time_point now = std::chrono::system_clock::now();

		std::chrono::milliseconds delay(Globals->Ragebot.iDelay);

		if (now - LastBullet >= delay)
		{
			Weapon->createBullet(Position, ClosestBone);
			LastBullet = now;
		}
	}
}