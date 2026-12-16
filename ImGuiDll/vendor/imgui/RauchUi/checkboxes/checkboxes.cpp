#include "../core/core.h"
#include "checkboxes.h"

#include <algorithm>

namespace
{
    using namespace RauchUi;

    struct Toggle
    {
        bool pressed = false;
        bool hovered = false;
        ImVec2 pos;
        ImVec2 label_size;
    };

    bool add_toggle(const char* label, Toggle& toggle)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        const ImGuiID id = window->GetID(label);
        toggle.label_size = ImGui::CalcTextSize(label, nullptr, true);
        toggle.pos = window->DC.CursorPos;
        const ImRect bb(toggle.pos, toggle.pos + ImVec2(Core::CheckboxSize + 8.0f + toggle.label_size.x, std::max(Core::CheckboxSize, toggle.label_size.y)));

        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool held;
        toggle.pressed = ImGui::ButtonBehavior(bb, id, &toggle.hovered, &held);
        return true;
    }

    void draw_toggle_label(const Toggle& toggle, const char* label, bool active)
    {
        const ImVec2 text_pos{ toggle.pos.x + Core::CheckboxSize + 8.0f, toggle.pos.y + (Core::CheckboxSize - toggle.label_size.y) * 0.5f };
        const ImU32 color = active || toggle.hovered ? Core::Color(ImGuiCol_Text) : Core::Color(ImGuiCol_TextDisabled);
        Core::DrawLabel(ImGui::GetWindowDrawList(), text_pos, color, label);
    }
}

bool RauchUi::Checkbox(const char* label, bool& value, Addons addons)
{
    Toggle toggle;
    if (!add_toggle(label, toggle)) return false;

    if (toggle.pressed)
    {
        value = !value;
        ImGui::MarkItemEdited(ImGui::GetItemID());
    }

    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImRect box(toggle.pos, toggle.pos + ImVec2(Core::CheckboxSize, Core::CheckboxSize));

    if (value)
    {
        draw->AddRectFilled(box.Min, box.Max, Core::Accent(), 2.0f);
        ImGui::RenderCheckMark(draw, box.Min + ImVec2(3.0f, 3.0f), IM_COL32_WHITE, Core::CheckboxSize - 6.0f);
    }
    else
    {
        draw->AddRectFilled(box.Min, box.Max, Core::Color(toggle.hovered ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg), 2.0f);
        draw->AddRect(box.Min, box.Max, Core::Color(ImGuiCol_Border), 2.0f);
    }

    draw_toggle_label(toggle, label, value);

    const bool addons_changed = DrawAddons(label, addons);
    return toggle.pressed || addons_changed;
}

bool RauchUi::Radio(const char* label, int& value, int option)
{
    Toggle toggle;
    if (!add_toggle(label, toggle)) return false;

    const bool changed = toggle.pressed && value != option;
    if (changed)
    {
        value = option;
        ImGui::MarkItemEdited(ImGui::GetItemID());
    }

    const bool active = value == option;
    const float radius = Core::CheckboxSize * 0.5f;
    const ImVec2 center = toggle.pos + ImVec2(radius, radius);

    ImDrawList* draw = ImGui::GetWindowDrawList();

    if (active)
    {
        draw->AddCircleFilled(center, radius, Core::Accent());
        draw->AddCircleFilled(center, radius * 0.4f, IM_COL32_WHITE);
    }
    else
    {
        draw->AddCircleFilled(center, radius, Core::Color(toggle.hovered ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg));
        draw->AddCircle(center, radius, Core::Color(ImGuiCol_Border));
    }

    draw_toggle_label(toggle, label, active);

    return changed;
}
