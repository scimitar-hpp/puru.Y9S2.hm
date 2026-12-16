#pragma once

#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif

#include <imgui.h>
#include <imgui_internal.h>

namespace RauchUi::Core
{
    inline constexpr float CheckboxSize = 14.0f;
    inline constexpr float BarHeight = 32.0f;

    ImU32 Color(ImGuiCol idx);
    ImU32 Accent();

    const char* LabelEnd(const char* label);
    void DrawLabel(ImDrawList* draw, ImVec2 pos, ImU32 color, const char* label);
    void FieldLabel(const char* label);
    void Header(const char* title);
    void DrawTrack(ImDrawList* draw, const ImRect& track, float fraction);
}
