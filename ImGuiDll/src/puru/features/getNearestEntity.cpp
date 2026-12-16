#include "features.h"

auto puru::getNearestEntity(int entity_type) -> scimitar::Entity*
{
	if (!scimitar::RoundManager::isInRound()) return nullptr;

	if (entity_type > 2) return nullptr;


	auto GameManager = scimitar::GameManager::get();
	if (!valid(GameManager)) return nullptr;

	auto LocalController = GameManager->getLocalController();
	if (!valid(LocalController)) return nullptr;

	auto [List, Size] = GameManager->getControllerList();
	if (!valid(List) || !Size) return nullptr;

	auto CameraManager = AnvilNext::CameraManager::get();
	if (!valid(CameraManager)) return nullptr;

	auto RecordingManager = scimitar::RecordingManager::get();
	if (!valid(RecordingManager)) return nullptr;

	auto World = RecordingManager->getWorld();
	if (!valid(World)) return nullptr;

	auto RappelComponents = World->getRappelComponents();

	float Closest = FLT_MAX;
	scimitar::Entity* ClosestEntity = nullptr;

	ImVec2 ScreenCenter(ImGui::GetIO().DisplaySize.x * 0.5f, ImGui::GetIO().DisplaySize.y * 0.5f);

	if (entity_type == 1)
	{
		for (int i = 0; i < Size; ++i)
		{
			auto Controller = *reinterpret_cast< scimitar::Controller** >(List + (0x8 * i));
			if (!valid(Controller)) continue;

			if (Controller == LocalController) continue;

			auto Pawn = Controller->getPawn();
			if (!valid(Pawn)) continue;

			auto Entity = Pawn->getEntity();
			if (!valid(Entity)) continue;

			havok::ubiVector3 Origin = Entity->getOrigin();
			havok::ubiVector2 Screen;

			if (CameraManager->worldToScreen(Origin, Screen))
			{
				float Distance = std::sqrt(std::pow(Screen.x - ScreenCenter.x, 2) + std::pow(Screen.y - ScreenCenter.y, 2));

				if (Distance < Closest)
				{
					Closest = Distance;
					ClosestEntity = Entity;
				}
			}
		}

		return ClosestEntity;
	}

	

	if (entity_type == 2)
	{
		for (auto Component : RappelComponents)
		{
			if (!valid(Component)) continue;

			auto Entity = Component->getEntity();
			if (!valid(Entity)) continue;

			havok::ubiVector3 Origin = Entity->getOrigin();
			havok::ubiVector2 Screen;

			if (CameraManager->worldToScreen(Origin, Screen))
			{
				float Distance = std::sqrt(std::pow(Screen.x - ScreenCenter.x, 2) + std::pow(Screen.y - ScreenCenter.y, 2));

				if (Distance < Closest)
				{
					Closest = Distance;
					ClosestEntity = Entity;
				}
			}
		}

		return ClosestEntity;
	}
}