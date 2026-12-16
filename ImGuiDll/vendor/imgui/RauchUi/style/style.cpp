#include "../core/core.h"
#include "style.h"

namespace
{
    ImVec4 gray(float value, float alpha = 1.0f)
    {
        return { value, value, value, alpha };
    }
}

void RauchUi::ApplyStyle()
{
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowPadding = { 8.0f, 8.0f };
    style.WindowRounding = 4.0f;
    style.WindowBorderSize = 1.0f;
    style.ChildRounding = 3.0f;
    style.ChildBorderSize = 1.0f;
    style.PopupRounding = 3.0f;
    style.PopupBorderSize = 1.0f;
    style.FramePadding = { 10.0f, 7.0f };
    style.FrameRounding = 3.0f;
    style.FrameBorderSize = 1.0f;
    style.ItemSpacing = { 8.0f, 8.0f };
    style.ItemInnerSpacing = { 4.0f, 4.0f };
    style.ScrollbarSize = 6.0f;
    style.ScrollbarRounding = 3.0f;
    style.GrabRounding = 3.0f;

    const ImVec4& accent = AccentColor;
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = gray(0.86f);
    colors[ImGuiCol_TextDisabled] = gray(0.45f);
    colors[ImGuiCol_WindowBg] = gray(0.04f);
    colors[ImGuiCol_ChildBg] = gray(0.07f);
    colors[ImGuiCol_PopupBg] = gray(0.07f);
    colors[ImGuiCol_Border] = gray(0.13f);
    colors[ImGuiCol_FrameBg] = gray(0.09f);
    colors[ImGuiCol_FrameBgHovered] = gray(0.11f);
    colors[ImGuiCol_FrameBgActive] = gray(0.13f);
    colors[ImGuiCol_Header] = gray(0.12f);
    colors[ImGuiCol_HeaderHovered] = gray(0.15f);
    colors[ImGuiCol_HeaderActive] = gray(0.18f);
    colors[ImGuiCol_Button] = gray(0.09f);
    colors[ImGuiCol_ButtonHovered] = gray(0.12f);
    colors[ImGuiCol_ButtonActive] = gray(0.15f);
    colors[ImGuiCol_Separator] = gray(0.13f);
    colors[ImGuiCol_ScrollbarBg] = gray(0.0f, 0.0f);
    colors[ImGuiCol_ScrollbarGrab] = gray(0.18f);
    colors[ImGuiCol_ScrollbarGrabHovered] = gray(0.22f);
    colors[ImGuiCol_ScrollbarGrabActive] = gray(0.26f);
    colors[ImGuiCol_CheckMark] = accent;
    colors[ImGuiCol_SliderGrab] = accent;
    colors[ImGuiCol_SliderGrabActive] = accent;
    colors[ImGuiCol_TextSelectedBg] = { accent.x, accent.y, accent.z, 0.35f };
    colors[ImGuiCol_NavCursor] = accent;
}
