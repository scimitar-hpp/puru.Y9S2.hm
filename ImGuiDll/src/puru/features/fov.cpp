#include "features.h"

auto puru::fov() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;

	auto EngineConfigs = scimitar::EngineConfigs::get();
	if (!valid(EngineConfigs)) return;

	if (Globals->Visuals.bFov)
	{
		EngineConfigs->setEyeFov(Globals->Visuals.fEyeFov);
		EngineConfigs->setViewmodelFov(Globals->Visuals.fViewmodelFov);
	}
	else
	{
		EngineConfigs->setEyeFov(90.0f);
		EngineConfigs->setViewmodelFov(50.0f);
	}
}