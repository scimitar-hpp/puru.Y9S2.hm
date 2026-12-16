#pragma once
#include "math/havok_math.h"
#include "scimitar.h"
#include "menu.h"
#include "AnvilNext.h"
#include "rendering.h"
#include "RauchUi.h"
#include "tweeny.h"
#include "operator_textures.h"
#include <unordered_set>
#include <iostream>
#include <random>
#include <vector>
#include <string>


inline bool bPrinted = false;

namespace puru
{
	auto visuals() -> void;
	auto dev() -> void;
	auto rappel_fly() -> void;
	auto vault_tp() -> void;
	auto third_person() -> void;
	auto display_options() -> void;
	auto fov() -> void;
	auto ragebot() -> void;
	auto aspect_ratio() -> void;
	auto ghosting() -> void;

	auto getNearestEntity(int entity_type) -> scimitar::Entity*;
}

struct puruproc
{

	auto shutdown() -> void
	{
		Globals->Misc.bThirdPerson = false;
		Globals->Visuals.bFov = false;
		Globals->Visuals.bAspectRatio = false;
	}
};

