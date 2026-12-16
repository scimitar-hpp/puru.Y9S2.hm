#include "midhooks.h"
#include "menu.h"

auto glow::on_light_hook(safetyhook::Context& ctx) -> void
{
	if (!Globals->Visuals.bBetterLight) return;
	ctx.rip = image + 0x6281900;
}