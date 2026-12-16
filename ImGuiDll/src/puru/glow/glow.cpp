
#include "midhooks.h"
#include "menu.h"

namespace glow
{
    auto on_mid_hook(safetyhook::Context& ctx) -> void
    {
        if (ctx.r15 == 0)
        {
            if (!Globals->Glow.bEnable1) return;
            DWORD Near = std::bit_cast< DWORD >(0.f);
            DWORD Far = std::bit_cast< DWORD >(Globals->Glow.fRange1);
            DWORD Width = std::bit_cast< DWORD >(Globals->Glow.fWidth1 * 2);

            ctx.r10 = std::bit_cast< DWORD >(Globals->Glow.fAmmount1 * 255.f * 10.f);
            ctx.r8 = std::bit_cast< DWORD >(Globals->Glow.fDensity1 * 255.f * 10.f);

            ctx.xmm4.f32[0] = Globals->Glow.Colour1.w;
            ctx.xmm3.f32[0] = Globals->Glow.Colour1.x;
            ctx.xmm2.f32[0] = Globals->Glow.Colour1.y;
            ctx.xmm1.f32[0] = Globals->Glow.Colour1.z;

            *( _DWORD* )(ctx.rsp + 0x60) = Near;
            *( _DWORD* )(ctx.rsp + 0xA0) = std::rotr(Far, 0x17);

            ctx.r11 = ( DWORD )(_byteswap_ulong(Width & 0xFF0000FF) | (Width & 0x00FFFF00));

            float Falloff = Globals->Glow.iFalloff1;

            ctx.r12 = std::bit_cast< DWORD >(Falloff);
        }
        else if (ctx.r15 == 1)
        {
            if (!Globals->Glow.bEnable2) return;
            DWORD Near = std::bit_cast< DWORD >(0.f);
            DWORD Far = std::bit_cast< DWORD >(Globals->Glow.fRange2);
            DWORD Width = std::bit_cast< DWORD >(Globals->Glow.fWidth2 * 255.f * 10.f);

            ctx.r10 = std::bit_cast< DWORD >(Globals->Glow.fAmmount2 * 255.f * 1000.f);
            ctx.r8 = std::bit_cast< DWORD >(Globals->Glow.fDensity2 * 255.f * 100.f);

            ctx.xmm4.f32[0] = Globals->Glow.Colour2.w;
            ctx.xmm3.f32[0] = Globals->Glow.Colour2.x;
            ctx.xmm2.f32[0] = Globals->Glow.Colour2.y;
            ctx.xmm1.f32[0] = Globals->Glow.Colour2.z;

            *( _DWORD* )(ctx.rsp + 0x60) = Near;
            *( _DWORD* )(ctx.rsp + 0xA0) = std::rotr(Far, 0x17);

            ctx.r11 - ( DWORD )(_byteswap_ulong(Width & 0xFF0000FF) | (Width & 0x00FFFF00));

            float Falloff = Globals->Glow.iFalloff2;

            ctx.r12 = std::bit_cast< DWORD >(Falloff);
        }
    }
}
