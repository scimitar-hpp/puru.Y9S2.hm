#include "gadget_textures.h"

#include "gadget_icons_data.h"
#include "rappel_icon_data.h"
#include "texture_loader.h"

#include <d3d11.h>

#include <cstring>
#include <string>
#include <unordered_map>

namespace rendering
{

	namespace
	{

		std::unordered_map<std::string, ID3D11ShaderResourceView*> g_gadget_icons;
		ID3D11ShaderResourceView* g_placeholder = nullptr;
		ID3D11ShaderResourceView* g_rappel = nullptr;
		bool g_initialized = false;

		struct GadgetIconEntry
		{
			const char* name;
			const unsigned char* data;
			size_t size;
		};

		const GadgetIconEntry k_gadget_icons[ ] = {
			{ "Black Mirror", Black_MirrorImage, sizeof(Black_MirrorImage) },
			{ "Castle", CastleImage, sizeof(CastleImage) },
			{ "Sense", SenseImage, sizeof(SenseImage) },
			{ "Ying", YingImage, sizeof(YingImage) },
			{ "Frag Grenade", Frag_GrenadeImage, sizeof(Frag_GrenadeImage) },
			{ "Impact", ImpactImage, sizeof(ImpactImage) },
			{ "Mozzie Pest", Mozzie_PestImage, sizeof(Mozzie_PestImage) },
			{ "Defuser", DefuserImage, sizeof(DefuserImage) },
			{ "LV Explosive Lance", LV_Explosive_LanceImage, sizeof(LV_Explosive_LanceImage) },
			{ "EYENOX-MODELL III", EYENOX_MODELL_IIIImage, sizeof(EYENOX_MODELL_IIIImage) },
			{ "ERC-7", ERC_7Image, sizeof(ERC_7Image) },
			{ "CCE Shield", CCE_ShieldImage, sizeof(CCE_ShieldImage) },
			{ "Gemini Replicator", Gemini_ReplicatorImage, sizeof(Gemini_ReplicatorImage) },
			{ "Pantheon-Avatare V10", Pantheon_Avatare_V10Image, sizeof(Pantheon_Avatare_V10Image) },
			{ "Smart Glasses", Smart_GlassesImage, sizeof(Smart_GlassesImage) },
			{ "Spec-IO Electro-Sensor", Spec_IO_Electro_SensorImage, sizeof(Spec_IO_Electro_SensorImage) },
			{ "ADS", ADSImage, sizeof(ADSImage) },
			{ "Adrenal Surge", Adrenal_SurgeImage, sizeof(Adrenal_SurgeImage) },
			{ "EE-ONE-D", EE_ONE_DImage, sizeof(EE_ONE_DImage) },
			{ "Osa Shield", Osa_ShieldImage, sizeof(Osa_ShieldImage) },
			{ "Goyo", GoyoImage, sizeof(GoyoImage) },
			{ "Assurya Laser Gate", Assurya_Laser_GateImage, sizeof(Assurya_Laser_GateImage) },
			{ "Bulletproof Cam", Bulletproof_CamImage, sizeof(Bulletproof_CamImage) },
			{ "Black Eye", Black_EyeImage, sizeof(Black_EyeImage) },
			{ "Grim Bees", Grim_BeesImage, sizeof(Grim_BeesImage) },
			{ "Kona", KonaImage, sizeof(KonaImage) },
			{ "Banshee", BansheeImage, sizeof(BansheeImage) },
			{ "Ela Mine", Ela_MineImage, sizeof(Ela_MineImage) },
			{ "Zoto Canister", Zoto_CanisterImage, sizeof(Zoto_CanisterImage) },
			{ "Airjab", AirjabImage, sizeof(AirjabImage) },
			{ "Argus Camera", Argus_CameraImage, sizeof(Argus_CameraImage) },
			{ "Barbed Wire", Barbed_WireImage, sizeof(Barbed_WireImage) },
			{ "Blitz Shield", Blitz_ShieldImage, sizeof(Blitz_ShieldImage) },
			{ "Breach Charge", Breach_ChargeImage, sizeof(Breach_ChargeImage) },
			{ "BU-GI", BU_GIImage, sizeof(BU_GIImage) },
			{ "Camera", CameraImage, sizeof(CameraImage) },
			{ "Claymore", ClaymoreImage, sizeof(ClaymoreImage) },
			{ "Cluster Charge", Cluster_ChargeImage, sizeof(Cluster_ChargeImage) },
			{ "Drone", DroneImage, sizeof(DroneImage) },
			{ "Electroclaw", ElectroclawImage, sizeof(ElectroclawImage) },
			{ "Evil Eye", Evil_EyeImage, sizeof(Evil_EyeImage) },
			{ "F-NATT", F_NATTImage, sizeof(F_NATTImage) },
			{ "Flores Drone", Flores_DroneImage, sizeof(Flores_DroneImage) },
			{ "Frost Trap", Frost_TrapImage, sizeof(Frost_TrapImage) },
			{ "Gu", GuImage, sizeof(GuImage) },
			{ "Hard Breach Device", Hard_Breach_DeviceImage, sizeof(Hard_Breach_DeviceImage) },
			{ "Heartbeat Sensor", Heartbeat_SensorImage, sizeof(Heartbeat_SensorImage) },
			{ "HEL", HELImage, sizeof(HELImage) },
			{ "IQ Scanner", IQ_ScannerImage, sizeof(IQ_ScannerImage) },
			{ "Kapkan", KapkanImage, sizeof(KapkanImage) },
			{ "Kiba Barrier", Kiba_BarrierImage, sizeof(Kiba_BarrierImage) },
			{ "Kludge Drone", Kludge_DroneImage, sizeof(Kludge_DroneImage) },
			{ "Logic Bomb", Logic_BombImage, sizeof(Logic_BombImage) },
			{ "Mag-NET", Mag_NETImage, sizeof(Mag_NETImage) },
			{ "Mute Jammer", Mute_JammerImage, sizeof(Mute_JammerImage) },
			{ "Nitro Cell", Nitro_CellImage, sizeof(Nitro_CellImage) },
			{ "Observation Blocker", Observation_BlockerImage, sizeof(Observation_BlockerImage) },
			{ "Prisma", PrismaImage, sizeof(PrismaImage) },
			{ "Proximity Alarm", Proximity_AlarmImage, sizeof(Proximity_AlarmImage) },
			{ "Razorbloom", RazorbloomImage, sizeof(RazorbloomImage) },
			{ "Rook Armor", Rook_ArmorImage, sizeof(Rook_ArmorImage) },
			{ "SELMA", SELMAImage, sizeof(SELMAImage) },
			{ "Shield", ShieldImage, sizeof(ShieldImage) },
			{ "Shock Drone", Shock_DroneImage, sizeof(Shock_DroneImage) },
			{ "Shock Wire", Shock_WireImage, sizeof(Shock_WireImage) },
			{ "Smoke Grenade", Smoke_GrenadeImage, sizeof(Smoke_GrenadeImage) },
			{ "Thermite Breach", Thermite_BreachImage, sizeof(Thermite_BreachImage) },
			{ "Trax", TraxImage, sizeof(TraxImage) },
			{ "X-Kairos", X_KairosImage, sizeof(X_KairosImage) },
			{ "Yokai Drone", Yokai_DroneImage, sizeof(Yokai_DroneImage) },
		};

	} // namespace

	void initialize_gadget_icons(ID3D11Device* device)
	{
		if (g_initialized || !device) return;

		for (const auto& entry : k_gadget_icons)
		{
			ID3D11ShaderResourceView* srv = nullptr;

			if (load_png_texture(device, entry.data, entry.size, &srv) && srv)
			{
				g_gadget_icons[entry.name] = srv;
			}
		}

		load_png_texture(device, PlaceholderImage, sizeof(PlaceholderImage), &g_placeholder);
		load_png_texture(device, RappelImage, sizeof(RappelImage), &g_rappel, true);

		g_initialized = true;
	}

	void shutdown_gadget_icons( )
	{
		for (auto& [name, srv] : g_gadget_icons)
		{
			(void)name;

			if (srv)
			{
				srv->Release( );
			}
		}

		g_gadget_icons.clear( );

		if (g_placeholder)
		{
			g_placeholder->Release( );
			g_placeholder = nullptr;
		}

		if (g_rappel)
		{
			g_rappel->Release( );
			g_rappel = nullptr;
		}

		g_initialized = false;
	}

	ID3D11ShaderResourceView* get_gadget_icon(const char* gadget_name)
	{
		if (!g_initialized || !gadget_name) return nullptr;

		const auto it = g_gadget_icons.find(gadget_name);

		if (it != g_gadget_icons.end( ))
		{
			return it->second;
		}

		return nullptr;
	}

	ID3D11ShaderResourceView* get_gadget_placeholder_icon( )
	{
		return g_placeholder;
	}

	ID3D11ShaderResourceView* get_rappel_icon( )
	{
		return g_rappel;
	}
}
