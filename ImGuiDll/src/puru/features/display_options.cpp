#include "features.h"

auto puru::display_options() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;

	auto DisplayOptions = scimitar::DisplayOptions::get();
	if (!valid(DisplayOptions)) return;


	if (Globals->Visuals.bEnableDisplayOptions)
	{
		*( std::uint8_t* )(DisplayOptions + 0xC) = Globals->Visuals.bWorldLight;
		*( std::uint8_t* )(DisplayOptions + 0xB7) = Globals->Visuals.bUnrenderModel;
		*( std::uint8_t* )(DisplayOptions + 0xB8) = Globals->Visuals.bUnrenderSky;
		*( std::uint8_t* )(DisplayOptions + 0xB9) = Globals->Visuals.bUnrenderHUD;
		*( std::uint8_t* )(DisplayOptions + 0xB4) = Globals->Visuals.bNoSmoke;
		*( std::uint8_t* )(DisplayOptions + 0xBC) = Globals->Visuals.bNoPaint;
		*( std::uint8_t* )(DisplayOptions + 0xC9) = Globals->Visuals.bNoColourMask;
		*( std::uint8_t* )(DisplayOptions + 0xB3) = Globals->Visuals.bNoShadows;

		havok::IColor* SkyColour = reinterpret_cast< havok::IColor* >(DisplayOptions + 0x110);
		if (!SkyColour) return;

		if (Globals->Visuals.bUnrenderSky)
		{
			*SkyColour = havok::IColor::float_to_icolor(Globals->Visuals.SkyColour.x, Globals->Visuals.SkyColour.y, Globals->Visuals.SkyColour.z, Globals->Visuals.SkyColour.w);
		}
	}
	else
	{
		*( std::uint8_t* )(DisplayOptions + 0xC) = 1;
		*( std::uint8_t* )(DisplayOptions + 0xB7) = 0;
		*( std::uint8_t* )(DisplayOptions + 0xB8) = 0;
		*( std::uint8_t* )(DisplayOptions + 0xB9) = 0;
		*( std::uint8_t* )(DisplayOptions + 0xB4) = 0;
		*( std::uint8_t* )(DisplayOptions + 0xBC) = 0;
		*( std::uint8_t* )(DisplayOptions + 0xC9) = 0;
		*( std::uint8_t* )(DisplayOptions + 0xB3) = 0;
	}
}