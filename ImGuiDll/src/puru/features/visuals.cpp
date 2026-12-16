#include "features.h"

auto puru::visuals() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;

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

	auto R6CharacterComponent = LocalEntity->getR6CharacterComponent();
	if (!valid(R6CharacterComponent)) return;

	auto PhysicsWorld = R6CharacterComponent->getPhysicsWorld();
	if (!valid(PhysicsWorld)) return;

	auto CameraManager = AnvilNext::CameraManager::get();
	if (!valid(CameraManager)) return;

	havok::ubiVector3 CamPosv3 = CameraManager->getViewMatrix().view_translation;
	havok::ubiVector4 CamPos = havok::ubiVector4(CamPosv3.x, CamPosv3.y, CamPosv3.z, 0.f);

	for (int i = 0; i < Size; ++i)
	{
		auto Controller = *reinterpret_cast< scimitar::Controller** >(List + (0x8 * i));
		if (!valid(Controller)) continue;

		if (Controller == LocalController) continue;

		auto Pawn = Controller->getPawn();
		if (!valid(Pawn)) continue;

		auto Entity = Pawn->getEntity();
		if (!valid(Entity)) continue;

		if (Globals->Visuals.bSkeletons)
		{
			for (std::pair<scimitar::BipedBoneID, scimitar::BipedBoneID> Bones : scimitar::BonesPair)
			{
				auto id1 = scimitar::BipedBoneID(Bones.first);
				auto id2 = scimitar::BipedBoneID(Bones.second);

				havok::ubiVector4 pos1 = Pawn->getBonePos(id1);
				havok::ubiVector4 pos2 = Pawn->getBonePos(id2);

				havok::ubiVector3 w2sp1 = { pos1.x, pos1.y, pos1.z };
				havok::ubiVector3 w2sp2 = { pos2.x, pos2.y, pos2.z };

				havok::ubiVector2 screen1, screen2;

				if (CameraManager->worldToScreen(w2sp1, screen1) && CameraManager->worldToScreen(w2sp2, screen2))
				{
					if (PhysicsWorld->is_visible(CamPos, pos1) && PhysicsWorld->is_visible(CamPos, pos2))
					{
						rendering::draw_simple_skeleton(ImVec2(screen1.x, screen1.y), ImVec2(screen2.x, screen2.y), Globals->Visuals.vSkeletonRGB, 0.5f);
					}
					else
					{
						rendering::draw_simple_skeleton(ImVec2(screen1.x, screen1.y), ImVec2(screen2.x, screen2.y), Globals->Visuals.SkeletonRGB, 0.5f);
					}
				}
			}
		}

		
	}
}