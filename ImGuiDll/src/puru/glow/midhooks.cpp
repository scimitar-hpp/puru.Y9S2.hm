#include "midhooks.h"
#include "scimitar.h"

namespace
{
	safetyhook::MidHook glow_hook;
	safetyhook::MidHook light_hook;
}

namespace midhooks
{
	bool initialize()
	{
		glow_hook = safetyhook::create_mid(
			( void* )(image + 0x1F13B6C),
			glow::on_mid_hook
		);

		light_hook = safetyhook::create_mid(
			( void* )(image + 0x62815F4),
			glow::on_light_hook
		);

		return ( bool )glow_hook;
	}

	void shutdown()
	{
		glow_hook.reset();
		light_hook.reset();
	}
}