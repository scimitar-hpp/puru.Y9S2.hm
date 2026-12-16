#include "features.h"

auto puru::aspect_ratio() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;

	auto dword_8279160 = ( float* )(image + 0x8279160);

	if (Globals->Visuals.bAspectRatio)
	{
		*dword_8279160 = Globals->Visuals.fAspectRatio;
	}
	else
	{
		*dword_8279160 = 0.0f;
	}
}