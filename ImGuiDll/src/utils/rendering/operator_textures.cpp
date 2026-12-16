#include "operator_textures.h"
#include "vault_icon.h"
#include "rappel_icon_data.h"
#include "operator_icons_data.h"
#include "texture_loader.h"

#include <d3d11.h>

#include <cstring>
#include <string>
#include <unordered_map>

namespace rendering {

	namespace {

		std::unordered_map<std::string, ID3D11ShaderResourceView*> g_icons;
		ID3D11ShaderResourceView* g_terrorist_icon = nullptr;
		bool g_initialized = false;

		bool register_icon(ID3D11Device* device, const char* name, const unsigned char* data, size_t size)
		{
			ID3D11ShaderResourceView* srv = nullptr;
			if (!load_png_texture(device, data, size, &srv) || !srv)
				return false;

			g_icons[name] = srv;
			return true;
		}

		struct IconEntry
		{
			const char* name;
			const unsigned char* data;
			size_t size;
		};

		const IconEntry k_operator_icons[] = {
			{ "Rappel", RappelImage, sizeof(RappelImage)},
			{ "Vault", VaultImage, sizeof(VaultImage) },
			{ "Smoke", smokeImage, sizeof(smokeImage) },
			{ "Ace", aceImage, sizeof(aceImage) },
			{ "Alibi", alibiImage, sizeof(alibiImage) },
			{ "Amaru", amaruImage, sizeof(amaruImage) },
			{ "Aruni", aruniImage, sizeof(aruniImage) },
			{ "Ash", ashImage, sizeof(ashImage) },
			{ "Azami", azamiImage, sizeof(azamiImage) },
			{ "Bandit", banditImage, sizeof(banditImage) },
			{ "Blackbeard", blackbeardImage, sizeof(blackbeardImage) },
			{ "Blitz", blitzImage, sizeof(blitzImage) },
			{ "Brava", bravaImage, sizeof(bravaImage) },
			{ "Buck", buckImage, sizeof(buckImage) },
			{ "Capitao", capitaoImage, sizeof(capitaoImage) },
			{ "Castle", castleImage, sizeof(castleImage) },
			{ "Caveira", caveiraImage, sizeof(caveiraImage) },
			{ "Clash", clashImage, sizeof(clashImage) },
			{ "Deimos", deimosImage, sizeof(deimosImage) },
			{ "Doc", docImage, sizeof(docImage) },
			{ "Dokkaebi", dokkaebiImage, sizeof(dokkaebiImage) },
			{ "Echo", echoImage, sizeof(echoImage) },
			{ "Ela", elaImage, sizeof(elaImage) },
			{ "Fenrir", fenrirImage, sizeof(fenrirImage) },
			{ "Finka", finkaImage, sizeof(finkaImage) },
			{ "Flores", floresImage, sizeof(floresImage) },
			{ "Frost", frostImage, sizeof(frostImage) },
			{ "Fuze", fuzeImage, sizeof(fuzeImage) },
			{ "Glaz", glazImage, sizeof(glazImage) },
			{ "Goyo", goyoImage, sizeof(goyoImage) },
			{ "Gridlock", gridlockImage, sizeof(gridlockImage) },
			{ "Grim", grimImage, sizeof(grimImage) },
			{ "Hibana", hibanaImage, sizeof(hibanaImage) },
			{ "Iana", ianaImage, sizeof(ianaImage) },
			{ "Iq", iqImage, sizeof(iqImage) },
			{ "Jackal", jackalImage, sizeof(jackalImage) },
			{ "Jager", jagerImage, sizeof(jagerImage) },
			{ "Kaid", kaidImage, sizeof(kaidImage) },
			{ "Kali", kaliImage, sizeof(kaliImage) },
			{ "Kapkan", kapkanImage, sizeof(kapkanImage) },
			{ "Lesion", lesionImage, sizeof(lesionImage) },
			{ "Lion", lionImage, sizeof(lionImage) },
			{ "Maestro", maestroImage, sizeof(maestroImage) },
			{ "Maverick", maverickImage, sizeof(maverickImage) },
			{ "Melusi", melusiImage, sizeof(melusiImage) },
			{ "Mira", miraImage, sizeof(miraImage) },
			{ "Montagne", montagneImage, sizeof(montagneImage) },
			{ "Mozzie", mozzieImage, sizeof(mozzieImage) },
			{ "Mute", muteImage, sizeof(muteImage) },
			{ "Nokk", nokkImage, sizeof(nokkImage) },
			{ "Nomad", nomadImage, sizeof(nomadImage) },
			{ "Oryx", oryxImage, sizeof(oryxImage) },
			{ "Osa", osaImage, sizeof(osaImage) },
			{ "Pulse", pulseImage, sizeof(pulseImage) },
			{ "Ram", ramImage, sizeof(ramImage) },
			{ "Recruit", recruitImage, sizeof(recruitImage) },
			{ "Rook", rookImage, sizeof(rookImage) },
			{ "Sens", sensImage, sizeof(sensImage) },
			{ "Sentry", sentryImage, sizeof(sentryImage) },
			{ "Sledge", sledgeImage, sizeof(sledgeImage) },
			{ "Solis", solisImage, sizeof(solisImage) },
			{ "Striker", strikerImage, sizeof(strikerImage) },
			{ "Tachanka", tachankaImage, sizeof(tachankaImage) },
			{ "Thatcher", thatcherImage, sizeof(thatcherImage) },
			{ "Thermite", thermiteImage, sizeof(thermiteImage) },
			{ "Thorn", thornImage, sizeof(thornImage) },
			{ "Thunderbird", thunderbirdImage, sizeof(thunderbirdImage) },
			{ "Tubarao", tubaraoImage, sizeof(tubaraoImage) },
			{ "Twitch", twitchImage, sizeof(twitchImage) },
			{ "Valkyrie", valkyrieImage, sizeof(valkyrieImage) },
			{ "Vigil", vigilImage, sizeof(vigilImage) },
			{ "Wamai", wamaiImage, sizeof(wamaiImage) },
			{ "Warden", wardenImage, sizeof(wardenImage) },
			{ "Ying", yingImage, sizeof(yingImage) },
			{ "Zero", zeroImage, sizeof(zeroImage) },
			{ "Zofia", zofiaImage, sizeof(zofiaImage) },
			{ "Skopos", skoposImage, sizeof(skoposImage) },
		};

	} // namespace

	void initialize_operator_icons(ID3D11Device* device)
	{
		if (g_initialized || !device)
			return;

		CoInitializeEx(nullptr, COINIT_MULTITHREADED);

		for (const auto& entry : k_operator_icons)
			register_icon(device, entry.name, entry.data, entry.size);

		if (const auto recruit = g_icons.find("Recruit"); recruit != g_icons.end())
			g_terrorist_icon = recruit->second;

		g_initialized = true;
	}

	void shutdown_operator_icons()
	{
		for (auto& [name, srv] : g_icons)
		{
			(void)name;
			if (srv)
				srv->Release();
		}

		g_icons.clear();
		g_terrorist_icon = nullptr;
		g_initialized = false;
	}

	ID3D11ShaderResourceView* get_operator_icon(const char* operator_name)
	{
		if (!g_initialized)
			return nullptr;

		if (!operator_name || operator_name[0] == '\0' || std::strcmp(operator_name, "Unknown") == 0)
			return g_terrorist_icon;

		const auto it = g_icons.find(operator_name);
		if (it != g_icons.end() && it->second)
			return it->second;

		return g_terrorist_icon;
	}

}
