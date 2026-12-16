#pragma once
#include "scimitar.h"

namespace scimitar2
{
	class GameManager;
	class RecordingManager;
	class EnvironmentManager;
	
	class RoundManager;
	class EngineConfigs;
	class DisplayOptions;

	class Network;
	class Client;

	class Controller;
	class Pawn;
	class Entity;
	
	class PawnAimManager;
	class Component;
	class GroundNavContext;
	class WeaponItemComponent;
	
	class RappelInteraction;

	class World;
	class Glow;
	class PhysicsWorld;

	class RenderPass;

	class ManagedObject;

	class ManagedObject
	{
	public:


	};


	class GameManager : public ManagedObject
	{
	public:

		static auto get() -> GameManager*
		{
			auto GameManager_6BCD1D8 = *( _QWORD* )(image + 0x6BCD1D8);

			return ( GameManager* )((((GameManager_6BCD1D8 ^ 0x32) - 0x2A) ^ 0x1230531A692125ELL));
		}

		auto getControllerList() -> std::pair<Controller*, _DWORD>
		{
			auto ControllerList = __ROL8__(__ROL8__(*( _QWORD* )(this + 0x440), 0x10) - 0x62LL, 0x3A);
			auto ListSize = __ROL8__(__ROL8__(*( _QWORD* )(this + 0x448), 0x10) + 0x4EFB6D1FA3B22CD5LL, 0x3A) & 0x3FFFFFFF;
			return { ( Controller* )ControllerList, ListSize };
		}

		auto getLocalController() -> Controller*
		{
			const auto qword_6BC48F0 = *( _QWORD* )(image + 0x6BC48F0);
			const auto qword_80DCCC4 = *( _QWORD* )(image + 0x80DCCC4);

			const auto state_addr = (((qword_6BC48F0 ^ 0x25E3E46C6E05F689LL) - 67) ^ 0x21D594D47DA45E51LL) + 0x30;
			auto* state = ( char* )(__ROL8__(*( _QWORD* )state_addr - 65LL, 7) ^ 0xF1CA83824BCECE67uLL);
			if (!state) return nullptr;

			const auto tls = memory::tls_index();
			if (!tls) return nullptr;

			if (!*( _BYTE* )(tls + 0x14)) reinterpret_cast< void(*)() >(image + 0x5AE0390)();

			if (*( _DWORD* )(tls + 0x3D0) != 2 && state[0xB] >= 0) return nullptr;


			const auto scrambled = __ROL8__(*( _QWORD* )(*( _QWORD* )state + 0x68) ^ 0x8C56B2BEC322AF8CuLL, 0x28);
			auto* local = ( Controller* )(( unsigned __int16 )(( _WORD )scrambled << 8)
				| ( unsigned __int64 )((( _DWORD )scrambled << 16) & 0xFF000000)
				| (scrambled << 32) & 0xFF000000000000LL
				| (scrambled << 16) & 0xFF0000000000LL
				| BYTE4(scrambled)
				| (scrambled << 16) & 0xFF00000000000000uLL
				| (scrambled >> 16) & 0xFF00000000LL
				| (scrambled >> 40) & 0xFF0000);


			return local;
		}

		auto getNetwork() -> Network*
		{
			auto v18 = *( _QWORD* )(this + 0x5940);

			return ( Network* )v18;
		}
	};

	class Controller
	{
	public:

		auto getPawn() -> Pawn*
		{

		}

	};

	class Pawn
	{
	public:

		auto getEntity() -> Entity*
		{

		}
	};

	class Component
	{
	public:

		auto enableComponent() -> void
		{
			auto function = (signed __int64(__fastcall*)(__int64, char))(image + 0x2C77D30);
			spoof_call(function, ( __int64 )this, 0);
		}

		auto disableComponent() -> void
		{
			auto function = (void(__fastcall*)(_WORD*, char))(image + 0x2C786B0);
			spoof_call(function, ( _WORD* )this, 0);
		}

	};

	class SkeletonComponent : public Component
	{
	public:

		auto getBonePos(uint32_t id) -> void
		{

		}
	};
}