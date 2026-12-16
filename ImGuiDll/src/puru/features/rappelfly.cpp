#include "features.h"

auto puru::rappel_fly() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;
	if (!Globals->Misc.bRappelFly) return;

	auto GameManager = scimitar::GameManager::get();
	if (!valid(GameManager)) return;

	auto LocalController = GameManager->getLocalController();
	if (!valid(LocalController)) return;

	auto LocalPawn = LocalController->getPawn();
	if (!valid(LocalPawn)) return;

	auto LocalEntity = LocalPawn->getEntity();
	if (!valid(LocalEntity)) return;

	auto RappelInteraction = LocalPawn->getRappelInteraction();
	if (!valid(RappelInteraction)) return;

	auto CameraManager = AnvilNext::CameraManager::get();
	if (!valid(CameraManager)) return;

	auto RecordingManager = scimitar::RecordingManager::get();
	if (!valid(RecordingManager)) return;

	auto World = RecordingManager->getWorld();
	if (!valid(World)) return;

	auto RappelComponents = World->getRappelComponents();

	auto ClosestRappelComponentEntity = puru::getNearestEntity(2);
	if (!valid(ClosestRappelComponentEntity)) return;

	auto ClosestRappelComponent = ( scimitar::Pawn* )(ClosestRappelComponentEntity->getComponentByName(CRC32("InteractiveRopePlaceComponent")));
	if (!valid(ClosestRappelComponent)) return;

	havok::ubiVector2 Screen;

	for (auto Component : RappelComponents)
	{
		if (!valid(Component)) continue;

		auto Entity = Component->getEntity();
		if (!valid(Entity)) continue;

		havok::ubiVector3 Origin = Entity->getOrigin();

		if (CameraManager->worldToScreen(Origin, Screen))
		{
			auto CameraPosition = CameraManager->getViewMatrix().view_translation;

			float dx = Origin.x - CameraPosition.x;
			float dy = Origin.y - CameraPosition.y;
			float dz = Origin.z - CameraPosition.z;

			float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

			float size = 36.0f * (4.0f / distance);

			size = std::clamp(size, 12.0f, 36.0f);

			if (ID3D11ShaderResourceView* icon = rendering::get_operator_icon("Rappel"))
			{
				if (Component == ClosestRappelComponent)
				{
					ImGui::GetBackgroundDrawList()->AddImage(( ImTextureID )icon, ImVec2(Screen.x - size * 0.5f, Screen.y - size * 0.5f), ImVec2(Screen.x + size * 0.5f, Screen.y + size * 0.5f), ImVec2(0, 0), ImVec2(1, 1), IM_COL32(0, 255, 0, 255));
				}
				else
				{
					ImGui::GetBackgroundDrawList()->AddImage(( ImTextureID )icon, ImVec2(Screen.x - size * 0.5f, Screen.y - size * 0.5f), ImVec2(Screen.x + size * 0.5f, Screen.y + size * 0.5f), ImVec2(0, 0));
				}
			}
		}
	}

	if (GetAsyncKeyState('F') & 0x1)
	{
		havok::ubiVector3 Origin = ClosestRappelComponentEntity->getOrigin();

		alignas(16) havok::ubiVector4 Position
		{
			Origin.x, Origin.y, Origin.z, 1.f
		};

		alignas(16) havok::ubiVector4 FlyOrigin
		{
			LocalEntity->getOrigin().x, LocalEntity->getOrigin().y, LocalEntity->getOrigin().z + 100.0f, 1.f
		};

		RappelInteraction->Rappel(( __int64 )ClosestRappelComponent, &FlyOrigin, Globals->Testing.iRappelType);
		
		LocalPawn->setPawnAction(2);
	}
}