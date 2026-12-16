#include "features.h"

struct Ghosting
{
	havok::ubiVector4 SavedPosition;
	std::chrono::steady_clock::time_point LastResetTime{};
	bool bHasSaved = false;
} Ghosting;

auto puru::ghosting() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;

	auto GameManager = scimitar::GameManager::get();
	if (!valid(GameManager)) return;

	auto Controller = GameManager->getLocalController();
	if (!valid(Controller)) return;

	auto Pawn = Controller->getPawn();
	if (!valid(Pawn)) return;

	auto Entity = Pawn->getEntity();
	if (!valid(Entity)) return;

	if (RauchUi::IsKeyDown(Globals->Keys.GhostingKey))
	{
		if (!Ghosting.bHasSaved)
		{
			havok::ubiVector3 Origin = Entity->getOrigin(); // fuck this clean code gimmick.
			Ghosting.SavedPosition = { Origin.x, Origin.y, Origin.z, 1.0f };
			Ghosting.bHasSaved = true;
		}
		const float Elapsed = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - Ghosting.LastResetTime).count();
		if (Elapsed < Globals->Misc.iGhostDelay) return;
		Entity->setOrigin(Ghosting.SavedPosition);
		Ghosting.LastResetTime = std::chrono::steady_clock::now();
	}
	else { Ghosting.bHasSaved = false; }
}
