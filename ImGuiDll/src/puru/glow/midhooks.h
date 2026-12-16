#pragma once

#include <safetyhook.hpp>
#include "scimitar.h"
#include"menu.h"

namespace midhooks
{
	bool initialize();
	void shutdown();
}

// FIXME: Should rename to hooks to align with current api.
namespace glow
{
	void on_mid_hook(safetyhook::Context& ctx);
	void on_light_hook(safetyhook::Context& ctx);
}