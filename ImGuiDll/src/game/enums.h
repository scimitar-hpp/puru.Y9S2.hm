#pragma once

#include "scimitar.h"

namespace scimitar
{
	

	enum EMovementComponent : uint32_t
	{
		EDrvAnimation = 0x2800E489,
		EDrvSprinting = 0xDFD83971,
		EDrvWeapon = 0xA6F78616,
		EDrvMelee = 0xB1531297,
		EDrvShooting = 0xCE425D1A,
		EDrvDrone = 0x903F7852,
		EDrvGadget = 0x799B767A,
		EDrvLeaning = 0x2434CD8B,
		EDrvVaulting = 0xF6D74D80,
		EDrvContext = 0x5F2FB343,
		EDrvNavigation = 0x529E3224,
		EDrvInteraction = 0xBDF390BC,
		EDrvAIReaction = 0x8CB9FFB7,
		EDrvCustomPawnAction = 0xDBE19682,
		EDrvAIReactionRequest = 0x4F640F07,
		EDrvAILoopBarkRequest = 0x73450BF3,



		ESrvR6AIData = 0x229E5633,
		ESrvEffect = 0xB1059FBA,
		ESrvMobility = 0x948CF73,
		ESrvDebug = 0x646F16A3,
		ESrvGroup = 0x650A15C1,
		ESrvCoordinator = 0x9CFFF5DD,
		ESrvScripting = 0x8ABC2229,
		ESrvPerception = 0xCF133C7C,
		ESrvLocation = 0x818666A4,
		ESrvAbilities = 0x65EAE982,
		ESrvHostage = 0xA0C9A8AB,
		ESrvTargetSelection = 0x5474FBAA,
		ESrvBark = 0x997BCB6A,
		ESrvSoundPerameter = 0x640E803,
		ESrvGameplayData = 0x2A8D0CEE,
		ESrvAlarmState = 0xC2845550,
		ESrvRulesOfEngagement = 0x348EC7f9,
		ESrvAIReaction = 0x45CD5F35,
		ESrvEnvironmentDetection = 0x53F4B355,
		ESrvNavmeshLocator = 0x8088ACC5,
		ESrvEventMonitor = 0xB08E171C,
		ESrvDanger = 0xB1706E3D,
		ESrvRessources = 0xB8FC825E,


		Unknown1 = 0xE7BB7DA4,
		Unknown2 = 0xEA2230A1,
	};

	struct ctu_op
	{
		std::uint8_t ctu;
		std::uint8_t op;
	};

	inline const char* OPs[36][7] = {
		{ "", "Smoke", "Mute", "Sledge", "Thatcher", "", "" },
		{ "Recruit", "Castle", "Ash", "Pulse", "Thermite", "", "" },
		{ "", "Doc", "Rook", "Twitch", "Montagne", "", "" },
		{ "", "Glaz", "Fuze", "Kapkan", "Tachanka", "", "" },
		{ "", "Blitz", "Iq", "Jager", "Bandit", "", "" },
		{ "", "Buck", "Frost", "", "", "", "" },
		{ "", "Blackbeard", "Valkyrie", "", "", "", "" },
		{ "", "Capitao", "Caveira", "", "", "", "" },
		{ "", "Hibana", "Echo", "", "", "", "" },
		{ "", "Jackal", "Mira", "", "", "", "" },
		{ "", "Ying", "Lesion", "", "", "", "" },
		{ "", "Ela", "Zofia", "", "", "", "" },
		{ "", "Dokkaebi", "Vigil", "", "", "", "" },
		{ "", "", "Lion", "Finka", "", "", "" },
		{ "", "Maestro", "Alibi", "", "", "", "" },
		{ "", "Maverick", "Clash", "", "", "", "" },
		{ "", "Nomad", "Kaid", "", "", "", "" },
		{ "", "Mozzie", "Gridlock", "", "", "", "" },
		{ "", "Nokk", "", "", "", "", "" },
		{ "", "Warden", "", "", "", "", "" },
		{ "", "Goyo", "", "", "", "", "" },
		{ "", "Amaru", "", "", "", "", "" },
		{ "", "Kali", "Wamai", "Ace", "Aruni", "Osa", "Grim" },
		{ "", "Oryx", "Flores", "Azami", "Fenrir", "", "" },
		{ "", "Iana", "", "", "", "", "" },
		{ "", "Melusi", "", "", "", "", "" },
		{ "Zero", "Striker", "Sentry", "", "", "", "" },
		{ "Thunderbird", "", "", "", "", "", "" },
		{ "Thorn", "", "", "", "", "", "" },
		{ "Sens", "", "", "", "", "", "" },
		{ "Solis", "", "", "", "", "", "" },
		{ "Brava", "", "", "", "", "", "" },
		{ "Ram", "", "", "", "", "", "" },
		{ "Tubarao", "", "", "", "", "", "" },
		{ "Deimos", "", "", "", "", "", "" },
		{ "Skopos", "", "", "", "", "", "" },
	};

	inline const char* operatorNameFromIds(std::uint8_t ctu, std::uint8_t op)
	{
		if (ctu >= 36 || op >= 7) return "Unknown";

		const char* name = OPs[ctu][op];
		if (!name || name[0] == '\0') return "Unknown";

		return name;
	}

	enum BipedBoneID
	{
		PELVIS = 0xDED10611,
		STOMACH = 0x530EC1CB,
		LUMBAR = 0x8F39FA4E,
		THORAX = 0x1630ABF4,
		SPINE = 0x8023796D,
		NECK = 0x7C159A2,

		LHIP = 0x176183F0,
		LKNEE = 0x60DF401,
		LFOOT = 0x58988870,
		LTOE = 0xB95094E1,

		LCLAVICLE = 0x2D4660A8,
		LSHOULDER = 0xEB830ADA,
		LELBOW = 0x89B93A80,
		LHAND = 0xB675F36C,

		RHIP = 0x757F1291,
		RKNEE = 0x863D09FC,
		RFOOT = 0x9B14362C,
		RTOE = 0x42BE0FCB,

		RCLAVICLE = 0xF60647E5,
		RSHOULDER = 0x6BB3F727,
		RELBOW = 0x7257a1AA,
		RHAND = 0x75F94D30,

		HEAD = 0xA9CEFD4A,
		ROOT = 0x22E53C03,

		LTHUMB1 = 0x78f4e1ac,
		LTHUMB2 = 0xe1fdb016,
		LTHUMB3 = 0x96fa8080,
		LINDEX1 = 0x1e679ed0,
		LINDEX2 = 0x876ecf6a,
		LINDEX3 = 0xf069fffc,
		LMIDDLE1 = 0x911fbacf,
		LMIDDLE2 = 0x816eb75,
		LMIDDLE3 = 0x7f11dbe3,
		LRING1 = 0xd34048cf,
		LRING2 = 0x4a491975,
		LRING3 = 0x3d4e29e3,
		LPINKY1 = 0xf4a6edbc,
		LPINKY2 = 0x6dafbc06,
		LPINKY3 = 0x1aa88c90,
		RTHUMB1 = 0x9829becf,
		RTHUMB2 = 0x120ef75,
		RTHUMB3 = 0x7627dfe3,
		RINDEX1 = 0xfebac1b3,
		RINDEX2 = 0x67b39009,
		RINDEX3 = 0x10b4a09f,
		RMIDDLE1 = 0x45445772,
		RMIDDLE2 = 0xdc4d06c8,
		RMIDDLE3 = 0xab4a365e,
		RRING1 = 0xdbf635c5,
		RRING2 = 0x42ff647f,
		RRING3 = 0x35f854e9,
		RPINKY1 = 0x147bb2df,
		RPINKY2 = 0x8d72e365,
		RPINKY3 = 0xfa75d3f3,
	};

	inline std::vector<std::pair<BipedBoneID, BipedBoneID>> BonesPair = {
	{ RTOE, RFOOT },
	{ RFOOT, RKNEE },
	{ RKNEE, RHIP },
	{ RHIP, PELVIS },

	{ LTOE, LFOOT },
	{ LFOOT, LKNEE },
	{ LKNEE, LHIP },
	{ LHIP, PELVIS },

	{ PELVIS, STOMACH },
	{ STOMACH, LUMBAR },
	{ LUMBAR, THORAX },
	{ THORAX, SPINE },
	{ SPINE, NECK },

	{ SPINE, LSHOULDER },
	{ LSHOULDER, LELBOW },
	{ LELBOW, LHAND },

	{ SPINE, RSHOULDER },
	{ RSHOULDER, RELBOW },
	{ RELBOW, RHAND },
	};

	inline std::vector<std::pair<BipedBoneID, BipedBoneID>> HandsPair = {
		{ LHAND, LTHUMB1 },
		{ LTHUMB1, LTHUMB2 },
		{ LTHUMB2, LTHUMB3 },
		{ LHAND, LINDEX1 },
		{ LINDEX1, LINDEX2 },
		{ LINDEX2, LINDEX3 },
		{ LHAND, LMIDDLE1 },
		{ LMIDDLE1, LMIDDLE2 },
		{ LMIDDLE2, LMIDDLE3 },
		{ LHAND, LRING1 },
		{ LRING1, LRING2 },
		{ LRING2, LRING3 },
		{ LHAND, LPINKY1 },
		{ LPINKY1, LPINKY2 },
		{ LPINKY2, LPINKY3 },

		{ RHAND, RTHUMB1 },
		{ RTHUMB1, RTHUMB2 },
		{ RTHUMB2, RTHUMB3 },
		{ RHAND, RINDEX1 },
		{ RINDEX1, RINDEX2 },
		{ RINDEX2, RINDEX3 },
		{ RHAND, RMIDDLE1 },
		{ RMIDDLE1, RMIDDLE2 },
		{ RMIDDLE2, RMIDDLE3 },
		{ RHAND, RRING1 },
		{ RRING1, RRING2 },
		{ RRING2, RRING3 },
		{ RHAND, RPINKY1 },
		{ RPINKY1, RPINKY2 },
		{ RPINKY2, RPINKY3 },
	};
	

	enum class entity_id : _DWORD
	{
		recon_drone = 0xC6227CB4,
		shock_drone = 0xB7930FB6,
		bulletproof_camera = 0x4FF3271F,
		black_eye_camera = 0x7C9C5171,
		yokai_drone = 0x615E052B,
		prisma_hologram = 0x8F8574A9,
		ee_one_d_drone = 0xF48BFE3D,
		pest_launcher = 0xF948E73F,
		evil_eye_camera = 0x92106D9A,
		kawan_hive_launcher = 0xA6BEE699,

		claymore = 0x9B2CB09D,
		the_caber_launcher = 0x18C2BE75,
		remote_gas_grenade = 0x41AEF5C7,
		cluster_charge = 0xB7930F82,
		entry_denial_device = 0xB7930F80,
		nitro_cell = 0xCE8EA8BB,
		nitro_cell_1 = 0xC6227CBC,
		gu_mine = 0x65D03904,

		frag_grenade = 0xF9498252,
		frag_grenade_1 = 0xC6227CBA,
		impact_grenade = 0x83555823,

		breaching_round = 0x06FD4831,
		trax_stingers = 0xEFAE1DD9,
		volcan_canister = 0x87054DAC,
		volcan_canister_1 = 0x0AF2952A,
		surya_gate = 0xBDCE5F2F,

		breach_charge = 0xC6227CA6,
		breach_charge_1 = 0xF9498260,
		breach_charge_2 = 0x2803C7D5,
		exothermic_charge = 0xC6227CC6,
		signal_disruptor = 0xB7930F96,
		x_kairos_pellet = 0x6ED81E97,
		active_defence_system = 0x9B2CB09B,
		banshee_sonic_defense = 0x6B1B849B,
		candela_charge = 0x3E10F551,
		shock_wire = 0xB7930F8E,
		welcome_mat = 0xFC75DB92,
		black_mirror = 0x9050875F,
		grzmot_mine = 0x8B89E1BE,
		barbed_wire = 0xCE8EA8B7,
		emp_grenade = 0xC6227CB6,
		deployable_shield = 0xCE8EA8B9,
		deployable_shield_1 = 0x396652CD,

		s_e_l_m_a_aqua_breacher = 0x6B1B8492,
		volcan_shield = 0xB0C4F941,
		mag_net_system = 0xE28D6936,

		airjab_launcher = 0xD027E29E,
		smoke_grenade = 0xC6227CC2,
		flashbang_grenade = 0xC6227CB8,
		armor_panel = 0x06FC47CE,
		electroclaw = 0x18EC2F9B,
		lv_explosive_lance = 0xE28D72F8,
		armor_pack = 0xCE8EA8B5,

		cce_shield = 0x27C61C7E,
		shumikha_incendiary_grenade = 0xF88B7544,
		le_roc_shield = 0x78D1D7D0,
		ballistic_shield = 0x06FC6934,

		volcan_shield_1 = 0x8A8B941E,
		proximity_alarm = 0x18C91F6D,
		barbed_wire_1 = 0x8F4197B4,

		g52_tactical_shield = 0x06FC693A,
		claymore_1 = 0x6FD1B2B4,
		welcome_mat_1 = 0x8F4197B2,
		argus_camera = 0x705E87F8,
		impact_grenade_1 = 0xEAEB76B3,
		concussion_grenade = 0x433CF697,
		hard_breach_charge = 0x547D17BF,

		kona_station = 0x2A0CC9AD,
		rce_ratero_charge = 0x684B14CA,
		razorbloom_shell = 0x192E349F,
		talon_8_clear_shield = 0xDC2F2157,

		rou_projector_system = 0xA0ADFEC4,
		remote_smoke_grenade = 0xE0382B0C,

		observation_blocker = 0x610D1FFF,
		f_natt_dread_mine = 0xA42DDF47,
		v10_pantheon_shells = 0xACDAED25,
		zoto_canister = 0x048D31AA,
		kiba_barrier = 0x668B10D0,
		brava_drone = 0x52EFC9CD,
		bu_gi_auto_breacher = 0x9F2F26CB,
		impact_emp_grenade = 0x610C77C5,
		unknown
	};

	inline const char* getGadgetIconName(entity_id id)
	{
		switch (id)
		{
		case entity_id::recon_drone: return "Drone";
		case entity_id::shock_drone: return "Shock Drone";
		case entity_id::bulletproof_camera: return "Bulletproof Cam";
		case entity_id::black_eye_camera: return "Black Eye";
		case entity_id::yokai_drone: return "Yokai Drone";
		case entity_id::prisma_hologram: return "Prisma";
		case entity_id::ee_one_d_drone: return "EE-ONE-D";
		case entity_id::pest_launcher: return "Mozzie Pest";
		case entity_id::evil_eye_camera: return "Evil Eye";
		case entity_id::kawan_hive_launcher: return "Kona";
		case entity_id::claymore:
		case entity_id::claymore_1: return "Claymore";
		case entity_id::remote_gas_grenade:
		case entity_id::remote_smoke_grenade:
		case entity_id::smoke_grenade: return "Smoke Grenade";
		case entity_id::cluster_charge: return "Cluster Charge";
		case entity_id::nitro_cell:
		case entity_id::nitro_cell_1: return "Nitro Cell";
		case entity_id::gu_mine: return "Gu";
		case entity_id::frag_grenade:
		case entity_id::frag_grenade_1: return "Frag Grenade";
		case entity_id::impact_grenade:
		case entity_id::impact_grenade_1:
		case entity_id::impact_emp_grenade: return "Impact";
		case entity_id::trax_stingers: return "Trax";
		case entity_id::volcan_canister:
		case entity_id::volcan_canister_1: return "Goyo";
		case entity_id::surya_gate: return "Assurya Laser Gate";
		case entity_id::breach_charge:
		case entity_id::breach_charge_1:
		case entity_id::breach_charge_2: return "Breach Charge";
		case entity_id::exothermic_charge: return "Thermite Breach";
		case entity_id::signal_disruptor: return "Mute Jammer";
		case entity_id::x_kairos_pellet: return "X-Kairos";
		case entity_id::active_defence_system: return "ADS";
		case entity_id::banshee_sonic_defense: return "Banshee";
		case entity_id::shock_wire: return "Shock Wire";
		case entity_id::welcome_mat:
		case entity_id::welcome_mat_1: return "Kapkan";
		case entity_id::black_mirror: return "Black Mirror";
		case entity_id::grzmot_mine: return "Ela Mine";
		case entity_id::barbed_wire:
		case entity_id::barbed_wire_1: return "Barbed Wire";
		case entity_id::deployable_shield:
		case entity_id::deployable_shield_1:
		case entity_id::talon_8_clear_shield: return "Shield";
		case entity_id::s_e_l_m_a_aqua_breacher: return "SELMA";
		case entity_id::mag_net_system: return "Mag-NET";
		case entity_id::airjab_launcher: return "Airjab";
		case entity_id::electroclaw: return "Electroclaw";
		case entity_id::lv_explosive_lance: return "LV Explosive Lance";
		case entity_id::cce_shield: return "CCE Shield";
		case entity_id::proximity_alarm: return "Proximity Alarm";
		case entity_id::argus_camera: return "Argus Camera";
		case entity_id::hard_breach_charge: return "Hard Breach Device";
		case entity_id::kona_station: return "Kona";
		case entity_id::razorbloom_shell: return "Razorbloom";
		case entity_id::observation_blocker: return "Observation Blocker";
		case entity_id::f_natt_dread_mine: return "F-NATT";
		case entity_id::v10_pantheon_shells: return "Pantheon-Avatare V10";
		case entity_id::zoto_canister: return "Zoto Canister";
		case entity_id::kiba_barrier: return "Kiba Barrier";
		case entity_id::brava_drone: return "Kludge Drone";
		case entity_id::bu_gi_auto_breacher: return "BU-GI";
		case entity_id::g52_tactical_shield:
		case entity_id::ballistic_shield:
		case entity_id::le_roc_shield:
		case entity_id::volcan_shield:
		case entity_id::volcan_shield_1: return "Blitz Shield";
		default: return nullptr;
		}
	}
}