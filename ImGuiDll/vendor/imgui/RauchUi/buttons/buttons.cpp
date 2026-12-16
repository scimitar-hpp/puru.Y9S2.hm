#include "../core/core.h"
#include "buttons.h"

#include <algorithm>

bool RauchUi::Button(const char* label)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    const ImGuiID id = window->GetID(label);
    const ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
    const ImVec2 pos = window->DC.CursorPos;
    const ImRect bb(pos, pos + ImVec2(std::max(ImGui::GetContentRegionAvail().x, label_size.x), ImGui::GetFrameHeight()));

    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, id)) return false;

    bool hovered, held;
    const bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

    const ImGuiCol background = held ? ImGuiCol_FrameBgActive : hovered ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg;

    ImDrawList* draw = window->DrawList;
    draw->AddRectFilled(bb.Min, bb.Max, Core::Color(background), 3.0f);
    draw->AddRect(bb.Min, bb.Max, held || hovered ? Core::Accent() : Core::Color(ImGuiCol_Border), 3.0f);
    Core::DrawLabel(draw, bb.GetCenter() - label_size * 0.5f, Core::Color(ImGuiCol_Text), label);

    return pressed;
}
