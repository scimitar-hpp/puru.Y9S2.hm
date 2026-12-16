#pragma once
#include "memory.h"
#include "math/havok_math.h"
#include "defs/ida_defs.h"
#include "enums.h"
#include "spoof_call.h"
#include "classdescriptordata.h"
#include "crc32.h"
#include "xorstr.h"
#include "menu.h"
#include <vector>
#include <cstdint>
#include <thread>
#include <Windows.h>
#include <intrin.h>
#include <immintrin.h>
#include <cmath>

namespace scimitar
{
	class GameManager;
	class Network;
	class RecordingManager;
	class EngineConfigs;
	class RoundManager;
	class DisplayOptions;

	class Controller;
	class Pawn;
	class Entity;

	class Client;

	class Replication;
	class GroundNavContext;
	class SkeletonComponent;
	class DamageComponent;
	class AIComponent;
	class R6CharacterComponent;
	class PawnInventoryComponent;
	class WeaponItemComponent;
	class WeaponComponent;
	class WeaponInfo;

	class EngineDriverVaulting;

	class RappelInteraction;

	class WeaponShootingSystem;

	class PhysicsWorld;
	class World;
	class EnvironmentAreaManager;

	class Component;
	class ManagedObject;

	class RoundManager
	{
	public:

		enum class round_state : _BYTE
		{
			loading_screen = 0x0,
			planning = 0x1,
			preparation_phase = 0x2,
			action_phase = 0x3,
			end_screen = 0x4,
			main_menu = 0x5
		};

		static auto get() -> scimitar::RoundManager*
		{
			auto& qword_7D629A8 = *( _QWORD* )(image + 0x7D629A8);

			if ((retaddr & 0x200000000LL) != 0)
				return ( scimitar::RoundManager* )(retaddr & 0xFFFFFFFE00000000uLL ^ __ROL8__(retaddr & 0xFFFFFFFE00000000uLL ^ qword_7D629A8, 0x19));
			else
				return ( scimitar::RoundManager* )__ROL8__(qword_7D629A8, 0x19);
		}

		auto getRoundState() -> scimitar::RoundManager::round_state
		{
			if ((retaddr & 0x200000000LL) != 0)
				return ( scimitar::RoundManager::round_state )( unsigned int )__ROL4__(*( _DWORD* )(( _QWORD )this + 0xF8) + ( _DWORD )0xD729CDA, 0x15);
			else
				return ( scimitar::RoundManager::round_state )( unsigned int )(( _DWORD )0xD729CDA + __ROL4__(*( _DWORD* )(( _QWORD )this + 0xF8), 0x15));
		}

		static auto isInRound() -> bool
		{
			auto RoundManager = scimitar::RoundManager::get();
			if (!valid(RoundManager)) return false;

			auto state = RoundManager->getRoundState();

			if (state == scimitar::RoundManager::round_state::preparation_phase || state == scimitar::RoundManager::round_state::action_phase)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	};

	class DisplayOptions
	{
	public:

		static auto get() -> scimitar::DisplayOptions*
		{
			__int64 v122; // r9
			__int64 v123; // rbp
			__int64 v125; // rax
			__int64 v126; // rcx

			auto qword_8273190 = *( _QWORD* )(image + 0x8273190);

			v122 = *( _QWORD* )(qword_8273190 + 0x18);
			v123 = *( _QWORD* )(v122 + 0x378);
			v125 = *( _QWORD* )(v123 + 0x7A0);
			v126 = *( _QWORD* )(v125 + 8);

			return ( scimitar::DisplayOptions* )v126;
		}
	};

	class Component
	{
	public:

		auto disableComponent() -> void
		{
			auto function = (bool(__fastcall*)(_WORD*, __int64))(image + 0x4C6A310);
			spoof_call(function, ( _WORD* )this, *( _QWORD* )(this + 0xB8));
		}

		auto enableComponent() -> void
		{
			_WORD* v12 = ( _WORD* )this; // rsi

			v12[0x10] = 6451; // fuck it
		}

	};

	class ManagedObject
	{
	public:

		auto getClassID() -> uint32_t
		{
			unsigned __int8* v13; // rcx
			int v14; // eax

			v13 = *( unsigned __int8** )(*( _QWORD* )this + 0x38LL);
			v14 = v13[28] ^ 0x14 | ((v13[31] ^ 0x82) << 24) | ((v13[30] ^ 0xF) << 16) | ((v13[29] ^ 0xB8) << 8);

			return ( uint32_t )v14;
		}

	};

	class EngineConfigs : public ManagedObject
	{
	public:

		static auto get() -> scimitar::EngineConfigs*
		{
			auto function = (__int64(__fastcall*)(__int64))(image + 0x5EAD30);

			auto qword_7D629B8 = *( _QWORD* )(image + 0x7D629B8);
			if (!valid(qword_7D629B8)) return nullptr;

			return ( scimitar::EngineConfigs* )(spoof_call(function, ( __int64 )qword_7D629B8));
		}

		auto setEyeFov(float fov) -> void
		{
			__int64 v11; // rax
			_BYTE* v12 = ( _BYTE* )this; // rdi
			__m128i Radian; // xmm6

			float Radians = fov * (3.14159265358979323846f / 180.f);

			Radian = _mm_cvtsi32_si128(std::bit_cast< std::uint32_t >(Radians));

			LODWORD(v11) = _mm_cvtsi128_si32(Radian) + 0x2044E737;
			v12[0x5C] = v11 ^ 0xB5;
			v12[0x5D] = BYTE1(v11) ^ 0x99;
			v12[0x5E] = BYTE2(v11) ^ 0x4F;
			LOBYTE(v11) = BYTE3(v11) ^ 5;
			v12[0x5F] = BYTE3(v11) ^ 5;
			*(( _DWORD* )v12 + 0x17) -= 0x5941D01A;
		}

		auto setViewmodelFov(float fov) -> void
		{
			float Radians = fov * (3.14159265358979323846f / 180.f);

			unsigned int bits = 0;
			memcpy(&bits, &Radians, sizeof(bits));

			bits = _rotr(bits, 0x0C);
			bits -= 0x0C;
			bits = _rotr(bits, 0x1C);

			*( _DWORD* )(this + 0x84) = bits;
		}
	};

	class AIComponent : public Component
	{
	public:

		auto resolveAIComponent(scimitar::EMovementComponent id) -> __int64*
		{
			__int64 v9; // rax
			__int64* v10; // rax

			auto function = (__int64(__fastcall*)(__int64, unsigned __int64, _QWORD*))(image + 0x6458090);

			v9 = *( _QWORD* )(this + 0x48);
			v10 = ( __int64* )spoof_call(function, *( _QWORD* )(v9 + 0x148), id, 0);

			return *( __int64** )v10;
		}
	};

	class GameManager : public ManagedObject
	{
	public:

		static auto get() -> scimitar::GameManager*
		{
			unsigned __int64 v3; // rax
			unsigned __int64 v4; // rcx

			auto qword_7D629A0 = *( _QWORD* )(image + 0x7D629A0);
			v3 = retaddr >> 0x21;

			v4 = qword_7D629A0 + (v3 | retaddr & 0xFFFFFFFE00000000uLL) - 0x5D;

			return ( scimitar::GameManager* )v4;
		}

		auto getControllerList() -> std::pair<scimitar::Controller*, _DWORD>
		{
			unsigned __int64 v2; // rbx
			unsigned __int64 v14 = ( unsigned __int64 )this; // r8

			__int64 ControllerList; // rdx
			__int64 ListSize; // r8

			v2 = retaddr >> 0x21;

			ControllerList = __ROL8__(*( _QWORD* )(v14 + 0x3F0), 0x1D) + v2 + 0x71B9C591211B1734LL;
			ListSize = __ROL8__(*( _QWORD* )(v14 + 0x3F8), 0x1D) + v2 + 0x49A148C24D46B683LL;

			return { ( scimitar::Controller* )ControllerList, ( _DWORD )ListSize & 0x3FFFFFFF };
		}

		auto getLocalController() -> scimitar::Controller*
		{
			auto function = (unsigned __int64(__fastcall*)(_QWORD*))(image + 0x3507A90);

			auto LocalController = ( _DWORD** )spoof_call(function, ( _QWORD )this + 0x70);

			return ( scimitar::Controller* )*( _QWORD* )LocalController;
		}

		auto getNetwork() -> scimitar::Network*
		{
			return ( scimitar::Network* )(*( _QWORD* )(this + 0x5BE8));
		}
	};

	class Controller
	{
	public:

		auto getPawn() -> scimitar::Pawn*
		{
			unsigned __int64 v7; // rbx
			__int64 v13; // rcx
			unsigned __int64 v14; // rbx
			__int64 _Controller = ( __int64 )this; // rdi

			v13 = (*( _QWORD* )(_Controller + 0x78) ^ 0x472860BC0CCD9F5FLL) + 0x496353BED6B453DBLL;
			v14 = 0xF55D23D469291A9DuLL;

			v7 = v13 ^ v14;

			return ( scimitar::Pawn* )v7;
		}
	};

	class Pawn
	{
	public:

		auto getEntity() -> scimitar::Entity*
		{
			__int64 v23; // rax

			v23 = __ROL8__(*( _QWORD* )(this + 0x18), 0x11) + 0x4D459858FBDF098CLL;

			return ( scimitar::Entity* )v23;
		}

		auto getReplication() -> scimitar::Replication*
		{
			auto function = (unsigned __int64(__fastcall*)(__int64))(image + 0xF6AD00);
			return ( scimitar::Replication* )(spoof_call(function, ( __int64 )this));
		}

		auto setPawnAction(int action) -> void
		{
			auto function = (char(__fastcall*)(__int64, __int64))(image + 0xF93010);
			spoof_call(function, ( __int64 )this, ( __int64 )action);
		}

		auto getBonePos(scimitar::BipedBoneID id) -> havok::ubiVector4
		{
			struct a1
			{
				std::uint8_t pad_0[0x18];
				std::uint64_t EntityEncrypted;
				std::uint8_t pad_20[0x34];
				std::int32_t BoneID;
			};

			static_assert(offsetof(a1, EntityEncrypted) == 0x18);
			static_assert(offsetof(a1, BoneID) == 0x54);
			static_assert(sizeof(a1) == 0x58);

			auto function = (__m128 * (__fastcall*)(a1*, __m128*))(image + 0x4064F50);

			a1 Args{};
			Args.EntityEncrypted = *( _QWORD* )(( uint64_t )this + 0x18);
			Args.BoneID = id;

			__m128 ret;

			spoof_call(function, &Args, &ret);

			return havok::ubiVector4{ ret.m128_f32[0], ret.m128_f32[1], ret.m128_f32[2], ret.m128_f32[3] };
		}

		auto getRappelInteraction() -> scimitar::RappelInteraction*
		{
			unsigned __int64 v18; // rbp
			unsigned __int64 v32; // rcx
			__int64 v33; // rax
			unsigned __int64 v220; // [rsp+40h] [rbp-C8h] BYREF

			v18 = (retaddr >> 0x21) & 3 ^ 1;
			if (v18)
			{
				if (v18 == 1)
				{
					v32 = __ROL8__((*( _QWORD* )(this + 0x2D0) ^ 0x1CLL) + (retaddr & 0xFFFFFFFE00000000uLL), 0x13);

				}
				if (v18 == 2)
				{
					v32 = (__ROL8__(*( _QWORD* )(this + 0x2D0), 0x13) + (retaddr & 0xFFFFFFFE00000000uLL)) ^ 0x1C;
				}
				v220 = (retaddr >> 0x21) & 3 ^ 1;
				v33 = __ROL8__(*( _QWORD* )(this + 0x2D0), 0x13) ^ 0x1CLL;
			}
			else
			{
				v33 = __ROL8__(*( _QWORD* )(this + 0x2D0) ^ 0x1CLL, 0x13);
			}

			v32 = v33 + (retaddr & 0xFFFFFFFE00000000uLL);

			return ( scimitar::RappelInteraction* )v32;
		}
	};

	class Entity
	{
	public:

		auto getOrigin() -> havok::ubiVector3
		{
			return *( havok::ubiVector3* )(( _QWORD )this + 0x50);
		}

		auto setOrigin(havok::ubiVector4 origin) -> void
		{
			auto function = (__int64(__fastcall*)(__int64, __i128*, char))(image + 0x1FF4D40);

			memcpy(( void* )(this + 0x50), &origin, sizeof(havok::ubiVector4));
			alignas(16) havok::ubiVector4 matrix[4];
			memcpy(matrix, ( void* )(this + 0x20), sizeof(matrix));
			spoof_call(function, this, matrix, 1);
		}

		auto getSkeletonComponent() -> scimitar::SkeletonComponent*
		{
			return ( scimitar::SkeletonComponent* )(this->getComponentByName(CRC32("SkeletonComponent")));
		}

		auto getDamageComponent() -> scimitar::DamageComponent*
		{
			return ( scimitar::DamageComponent* )(this->getComponentByName(CRC32("DamageComponent")));
		}

		auto getR6CharacterComponent() -> scimitar::R6CharacterComponent*
		{
			return ( scimitar::R6CharacterComponent* )(this->getComponentByName(CRC32("R6CharacterComponent")));
		}

		auto getPawnInventoryComponent() -> scimitar::PawnInventoryComponent*
		{
			return ( scimitar::PawnInventoryComponent* )(this->getComponentByName(CRC32("PawnInventoryComponent")));
		}

		auto isValid() -> bool
		{
			return (*( _DWORD* )(( _QWORD )this + 0xB4) & 0x40) == 0;
		}

		auto getAIComponent() -> scimitar::AIComponent*
		{
			return ( scimitar::AIComponent* )(this->getComponentByName(CRC32("AIComponent")));
		}

		auto getComponentByName(uint32_t id) -> uint64_t*
		{
			auto ComponentList = *( void*** )(this + 0xD8);
			auto ListSize = *( _DWORD* )(this + 0xE0) & 0x3FFFFFFF;
			if (!valid(ComponentList) || !ListSize) return nullptr;

			for (uint32_t i = 0; i < ListSize; ++i)
			{
				scimitar::ManagedObject* CurrentComponent = ( scimitar::ManagedObject* )ComponentList[i];
				if (!valid(CurrentComponent)) continue;

				uint32_t ClassID = CurrentComponent->getClassID();

				if (ClassID == id)
				{
					return ( uint64_t* )CurrentComponent;
				}
			}

			return nullptr;
		}

		auto getWeaponItemComponent() -> scimitar::WeaponItemComponent*
		{
			struct temp
			{
				std::uint8_t pad_0[0x80];
				scimitar::Entity* Ent;
			};

			static_assert(offsetof(temp, Ent) == 0x80);

			temp temp{};

			temp.Ent = this;

			auto function = (__int64(__fastcall*)(__int64))(image + 0x6ACC1D0);

			return ( scimitar::WeaponItemComponent* )(spoof_call(function, ( __int64 )&temp));
		}

		auto getPawn() -> scimitar::Pawn*
		{
			auto function = (__int64(__fastcall*)(scimitar::Entity*))(image + 0x3DAEBD0);

			auto Pawn = spoof_call(function, this);

			return ( scimitar::Pawn* )Pawn;
		}

		auto getEngineDriverVaulting() -> scimitar::EngineDriverVaulting*
		{
			auto AIComponent = this->getAIComponent();
			if (!valid(AIComponent)) return nullptr;

			return ( scimitar::EngineDriverVaulting* )(AIComponent->resolveAIComponent(scimitar::EMovementComponent::EDrvVaulting));
		}
	};

	class EngineDriverVaulting
	{
	public:

		auto vault(havok::ubiVector3 location) -> void
		{
			auto setupvault = (void(__fastcall*)(__int64))(image + 0x3DD32D0);
			auto asyncvaultdata = (unsigned __int64(__fastcall*)(__int64, __i128*, unsigned __int64))(image + 0x6057650);

			auto Pawn = ( scimitar::Pawn* )(*( _QWORD* )(( std::uintptr_t )this + 0x40));
			if (!valid(Pawn)) return;

			auto Entity = Pawn->getEntity();
			if (!valid(Entity)) return;

			auto VaultData = *( _QWORD* )(( std::uintptr_t )this + 0x60) + 0x120;

			auto v5 = *( _QWORD* )(( std::uintptr_t )Pawn + 0x1C0);
			auto VaultContext = (v5 << 0x10) & 0xFF00000000000000uLL
				| BYTE4(v5)
				| (v5 >> 0x10) & 0xFF00
				| (( _DWORD )v5 << 8) & 0xFF000000
				| (( unsigned __int64 )(( unsigned __int16 )v5 & 0xFF00) << 0x18)
				| (( _DWORD )v5 << 0x10) & 0xFF0000
				| v5 & 0xFF000000000000LL
				| (v5 >> 0x10) & 0xFF0000000000LL;

			*( havok::ubiVector3* )(( std::uintptr_t )VaultData + 0x00) = location;
			*( havok::ubiVector3* )(( std::uintptr_t )VaultData + 0x10) = location;
			*( havok::ubiVector3* )(( std::uintptr_t )VaultData + 0x20) = location;

			spoof_call(setupvault, ( __int64 )Entity);
			spoof_call(asyncvaultdata, VaultContext, ( __i128* )VaultData, (v5 >> 0x10) & 0xFF00);

			Pawn->setPawnAction(3);
		}
	};

	class RappelInteraction
	{
	public:

		auto Rappel(__int64 RappelComponent, const havok::ubiVector4* Position, int Type) -> void
		{
			printf("Calling Rappel with type: %d\n", Globals->Testing.iRappelType);
			auto function = (__int64(__fastcall*)(__m128*, __int64, __m128*, int))(image + 0x15BD620);

			__m128 Pos = _mm_set_ps(Position->w, Position->z, Position->y, Position->x);

			spoof_call(function, (__m128*)this, RappelComponent, &Pos, Type);
		}

	};

	class Replication
	{
	public:

		enum class team_id
		{
			BLUE = 0x0,
			ORANGE = 0x1,
			SPECTATOR = 0x2,
			ATTACKER = 0x3,
			DEFENDER = 0x4,
			INVALID = 0x6,
			UNKNOWN = 0xFF
		};

		auto getName() -> const char*
		{
			auto Name = *( const char** )(( _QWORD )this + 0x50);
			if (!valid(Name)) return 0x0;
			return Name;
		}

		auto getAlliance() -> scimitar::Replication::team_id
		{
			unsigned __int64 a1 = ( unsigned __int64 )this;

			unsigned __int64 v3; // r13
			unsigned __int64 v5; // rbx
			char result; // al
			char v7; // cl
			unsigned __int64* v59; // [rsp+30h] [rbp-98h] BYREF
			unsigned __int64* v60; // [rsp+38h] [rbp-90h]
			unsigned __int64 v61; // [rsp+40h] [rbp-88h]
			unsigned __int64 v62; // [rsp+48h] [rbp-80h]
			unsigned __int64 v63; // [rsp+50h] [rbp-78h] BYREF
			volatile signed __int32* v64; // [rsp+60h] [rbp-68h]
			unsigned __int64 v65[3]; // [rsp+68h] [rbp-60h] BYREF

			v3 = retaddr >> 0x21;
			v5 = 0x33519104B83F33E3LL
				- (retaddr >> 0x21)
				- 6 * ((0x2AAAAAAAAAAAAAABLL * ( __i128 )(0x33519104B83F33E3LL - (retaddr >> 0x21))) >> 0x40);
			v62 = v5;
			if (0x33519104B83F33E3LL - (retaddr >> 0x21) == 6
				* ((0x2AAAAAAAAAAAAAABLL
					* ( __i128 )(0x33519104B83F33E3LL - (retaddr >> 0x21))) >> 0x40))
			{
				result = __ROL1__((v3 ^ *( _BYTE* )(a1 + 0x816)) + 0x62, 3);
				goto LABEL_13;
			}
			v61 = v62;
			if (v62 == 1)
			{
				result = __ROL1__(v3 ^ *( _BYTE* )(a1 + 0x816), 3) + 0x62;
				goto LABEL_13;
			}
			v60 = ( unsigned __int64* )v61;
			if (v61 == 2)
			{
				v7 = __ROL1__(*( _BYTE* )(a1 + 0x816) + 0x62, 3);
			}
			else
			{
				v59 = v60;
				if (v60 == ( unsigned __int64* )3)
				{
					result = __ROL1__((*( _BYTE* )(a1 + 0x816) + 0x62) ^ v3, 3);
					goto LABEL_13;
				}
				v63 = ( unsigned __int64 )v59;
				if (v59 == ( unsigned __int64* )4)
				{
					result = (__ROL1__(*( _BYTE* )(a1 + 0x816), 3) ^ v3) + 0x62;
					goto LABEL_13;
				}
				v65[0] = v63;
				v7 = __ROL1__(*( _BYTE* )(a1 + 0x816), 3) + 0x62;
			}
			result = v7 ^ v3;
		LABEL_13:
			return ( team_id )result;
		}

		auto getOperator() -> ctu_op
		{
			unsigned __int8* a1 = ( unsigned __int8* )this;

			auto v1 = ((a1[0xCF] ^ 0xC4) << 0x18) | ((a1[0xCE] ^ 1) << 0x10) | ((a1[0xCD] ^ 0x2A) << 8) | a1[0xCC] ^ 0xE5;
			auto v2 = ((a1[0xCB] ^ 0xD7) << 0x18)
				+ ((a1[0xCA] ^ 0x89) << 0x10)
				+ ((a1[0xC9] ^ 0xF2) << 8)
				+ (a1[0xC8] ^ 0x41)
				- (retaddr >> 0x21)
				- 0x54438FB5;

			return ( ctu_op )((( unsigned __int16 )v2 << 8) | ( unsigned __int16 )v1);
		}
	};

	class SkeletonComponent : public Component
	{
	public:


	};

	class DamageComponent : public Component
	{
	public:

		auto getHealth() -> std::pair<_DWORD, _DWORD>
		{

		}
	};

	class R6CharacterComponent
	{
	public:

		auto getPhysicsWorld() -> scimitar::PhysicsWorld*
		{
			return *( scimitar::PhysicsWorld** )(this + 0x3E0);
		}
	};

	class WeaponItemComponent : public Pawn
	{
	public:

		auto getWeaponShootingSystem() -> scimitar::WeaponShootingSystem*
		{
			unsigned __int64 v44; // rcx
			unsigned __int64 v47; // rcx

			v47 = *( _QWORD* )(this + 0x180);
			v44 = __ROL8__(
				(WORD2(v47) & 0xFF00
					| (v47 << 8) & 0xFF00000000000000uLL
					| (v47 << 0x10) & 0xFF00000000LL
					| (v47 << 0x18) & 0xFF000000000000LL
					| (v47 << 8) & 0xFF0000000000LL
					| (( _DWORD )v47 << 8) & 0xFF0000
					| ( unsigned int )(*( _DWORD* )(this + 0x180) << 0x18)
					| HIBYTE(v47))
				+ 0x2F,
				0x38);

			return ( scimitar::WeaponShootingSystem* )v44;
		}

		auto getOwner() -> scimitar::Controller*
		{
			auto a1 = *( _QWORD* )(this + 0x30C0);

			auto Controller = (*(__int64(__fastcall**)(_BYTE*))(*( _QWORD* )a1 + 0x70LL))(( _BYTE* )a1);
			return ( scimitar::Controller* )Controller;
		}

		auto createBullet(havok::ubiVector4 source, havok::ubiVector4 target) -> void
		{
			havok::ubiVector4 difference = source - target;
			float hypothenuse = sqrtf((difference.x * difference.x) + (difference.y * difference.y) + (difference.z * difference.z));
			if (hypothenuse <= 0.f) return;
			havok::ubiVector4 result = difference / hypothenuse;
			havok::ubiVector4 direction = { -result.x, -result.y, -result.z, 0.f };

			auto Owner = this->getOwner();

			auto function = (__int64(__fastcall*)(__int64, unsigned __int64*, _QWORD*))(image + 0x4C0FCA0);
			*( _BYTE* )(Owner + 0x52) = 0;
			spoof_call(function, ( __int64 )this, ( unsigned __int64* )&source, ( _QWORD* )&direction);
			*( _BYTE* )(Owner + 0x52) = 1;
		}
	};

	class WeaponShootingSystem
	{
	public:

		/*auto createBullet(havok::ubiVector4 source, havok::ubiVector4 destination) -> void
		{

		}*/
	};

	class RecordingManager
	{
	public:

		static auto get() -> scimitar::RecordingManager*
		{
			return *( scimitar::RecordingManager** )(image + 0x8EA4820);
		}

		auto getWorld() -> scimitar::World*
		{
			return *( scimitar::World** )(( _QWORD )this + 0x18);
		}
	};

	class World
	{
	public:

		auto getWorldList() -> std::pair<scimitar::Entity*, _DWORD>
		{
			auto v22 = ( _QWORD* )this;

			unsigned __int64 v86;
			unsigned __int64 v87;

			v86 = (__ROL8__(v22[0x7E], 6) - 0x6642159B2B4B6864ULL) ^ 0x1B0F3F1FAA569EE8ULL;
			v87 = (__ROL8__(v22[0x7F], 6) - 0x6642159B2B4B6864ULL) ^ 0x1B0F3F1FAA569EE8ULL;

			return { ( scimitar::Entity* )v86, ( _DWORD )v87 & 0x3FFFFFFF };
		}

		auto getRappelComponents() -> std::vector<scimitar::Pawn*>
		{
			std::vector<scimitar::Pawn*> Components;

			struct ComponentArray
			{
				std::uint64_t data;
				int flags;

				auto size() const -> size_t
				{
					return static_cast< size_t >(flags & 0x3FFFFFFF);
				}
			};

			auto [List, Size] = this->getWorldList();
			if (!valid(List) || !Size) return Components;

			for (_DWORD i = 0; i < Size; ++i)
			{
				auto Entity = **reinterpret_cast< scimitar::Entity*** >(List + (0x8 * i));
				if (!valid(Entity)) return Components;

				auto Pawn = Entity->getComponentByName(CRC32("InteractiveRopePlaceComponent"));
				if (valid(Pawn))
				{
					Components.push_back(( scimitar::Pawn* )Pawn);
				}
			}

			return Components;
		}

		auto getEnvironmentAreaManager() -> scimitar::EnvironmentAreaManager*
		{
			auto v18 = *( _QWORD* )(this + 0x18);
			if (!valid(v18)) return nullptr;

			auto v19 = *( _QWORD* )(v18 + 0x70);
			if (!valid(v19)) return nullptr;

			auto v21 = *( _QWORD* )(v19 + 0x00);
			if (!valid(v21)) return nullptr;

			return ( scimitar::EnvironmentAreaManager* )(( _QWORD )v21 + 0x1D0);
		}
	};

	class EnvironmentAreaManager
	{
	public:



	};

	class PhysicsWorld
	{
	public:


		std::atomic<bool> rays_enabled{ true };
		std::atomic<int> rays_busy{ 0 };

		inline auto stop_rays() -> void
		{
			rays_enabled.store(false, std::memory_order_release);
			while (rays_busy.load(std::memory_order_acquire) > 0)
				Sleep(1);
		}

		struct Collector
		{
			std::uint32_t MaxHits;
			std::uint32_t pad_04;
			std::uint64_t HitArray;
			std::uint64_t HitCount;
			std::uint8_t DidHit;
			std::uint8_t pad_19[7];
			std::uint64_t Unknown;
		};

		struct RayQuery
		{
			std::uint8_t Pad_00[8];
			std::uint64_t PWorld;           // 0x08

			std::uint8_t Pad_10[0x38];
			std::uint64_t Transform;        // 0x48

			std::uint32_t Flags;            // 0x50
			std::uint32_t Filter;           // 0x54
			std::uint8_t Pad_58;
			std::uint8_t FilterEnabled;     // 0x59
			std::uint8_t Pad_5A[0x56];

			std::uint8_t MaxHits;           // 0xB0
			std::uint8_t Pad_B1[0x0F];

			__m128* Start;                  // 0xC0

			std::uint8_t Pad_C8[0x88];

			__m128* End;                    // 0x150

			std::uint8_t Pad_158[0xB0];

			std::uint64_t CallbackData;     // 0x208
		};

		static_assert(sizeof(Collector) == 0x28);

		static_assert(offsetof(RayQuery, PWorld) == 0x08);
		static_assert(offsetof(RayQuery, Transform) == 0x48);
		static_assert(offsetof(RayQuery, Flags) == 0x50);
		static_assert(offsetof(RayQuery, Filter) == 0x54);
		static_assert(offsetof(RayQuery, FilterEnabled) == 0x59);
		static_assert(offsetof(RayQuery, MaxHits) == 0xB0);
		static_assert(offsetof(RayQuery, Start) == 0xC0);
		static_assert(offsetof(RayQuery, End) == 0x150);
		static_assert(offsetof(RayQuery, CallbackData) == 0x208);
		static_assert(sizeof(RayQuery) == 0x210);

		inline auto is_visible(const havok::ubiVector4& Source, const havok::ubiVector4& Destination) -> bool
		{
			if (!rays_enabled.load(std::memory_order_acquire) || !valid(this)) return false;

			rays_busy.fetch_add(1, std::memory_order_acq_rel);

			alignas(16) RayQuery Query {};
			alignas(16) Collector Collector {};

			alignas(16) __m128 Start = _mm_set_ps(Source.w, Source.z, Source.y, Source.x);
			alignas(16) __m128 End = _mm_set_ps(Destination.w, Destination.z, Destination.y, Destination.x);

			Query.PWorld = ( _QWORD )this;
			Query.Flags = 0x126045;
			Query.Filter = 0x100;
			Query.FilterEnabled = 1;
			Query.MaxHits = 8;
			Query.Start = &Start;
			Query.End = &End;
			Query.CallbackData = ( __int64 )&Collector;

			auto Raycast = (__int64(__fastcall*)(__int64))(image + 0x7325A0);
			auto Freeray = (void(__fastcall*)(__int64))(image + 0x24982B0);

			auto Cleanup = [&]()
				{
					spoof_call(Freeray, ( __int64 )&Collector);
					rays_busy.fetch_sub(1, std::memory_order_acq_rel);
				};

			auto result = spoof_call(Raycast, ( __int64 )&Query);

			if (!result)
			{
				Cleanup();
				return true;
			}

			auto HitCount = *( _DWORD* )(( __int64 )&Collector + 0x10) & 0x3FFFFFFF;

			if (!HitCount)
			{
				Cleanup();
				return true;
			}

			auto HitArray = Collector.HitArray;

			if (!valid(( void* )HitArray))
			{
				Cleanup();
				return true;
			}

			auto MaxHits = HitCount > 8 ? 8 : HitCount;

			for (int i = 0; i < MaxHits; ++i)
			{
				auto Hit = HitArray + (0x50 * i);
				auto Object = *( _QWORD* )Hit;

				if (!valid(( void* )Object)) continue;

				auto HitPosition = *( havok::ubiVector4* )(Hit + 0x20);
				auto Face = *( _BYTE* )(Hit + 0x4D);

				auto DeltaDest = HitPosition - Destination;
				auto DeltaSource = HitPosition - Source;

				auto DistDest = DeltaDest.x * DeltaDest.x + DeltaDest.y * DeltaDest.y + DeltaDest.z * DeltaDest.z;
				auto DistSource = DeltaSource.x * DeltaSource.x + DeltaSource.y * DeltaSource.y + DeltaSource.z * DeltaSource.z;

				if (DistDest <= 0.0121f || (Face == 1 && DistDest <= 0.0225f) || DistSource <= 0.01f) continue;

				Cleanup();
				return false;
			}

			Cleanup();
			return true;
		}

	};

	class Network
	{
	public:

		auto getNetworkList() -> std::vector<scimitar::Client*>
		{
			std::vector<scimitar::Client*> Clients;

			auto List = *( _QWORD* )(this + 0x1E0);
			if (!valid(List)) return Clients;

			for (int i = 0; i < 256; ++i) // Just doing 256 as the size cause the list size isnt handled properly by the game.
			{
				auto Client = *( _QWORD* )(List + (0x8 * i));
				if (!valid(Client)) continue;
				if (( uintptr_t )Client > 0x00007FF000000000) continue;

				Clients.push_back((scimitar::Client * )Client);
			}

			return Clients;
		}
	};

	class Client
	{
	public:

		auto getOwner() -> scimitar::Pawn*
		{
			auto Base = this + 0x1A0;
			if (!valid(Base)) return nullptr;

			auto pawn = *( _QWORD* )(*( _QWORD* )(*( _QWORD* )Base + 8LL) + 8LL);
			if (!valid(pawn)) return nullptr;

			return ( scimitar::Pawn* )pawn;
		}


	};
}