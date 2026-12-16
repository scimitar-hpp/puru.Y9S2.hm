#include "../core/core.h"
#include "../colors/colors.h"
#include "../inputs/inputs.h"
#include "../keybinds/keybinds.h"
#include "../sliders/sliders.h"
#include "../style/style.h"
#include "addons.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace
{
    using namespace RauchUi;

    constexpr float gear_size = 14.0f;
    constexpr float gear_popup_width = 220.0f;
    constexpr float gear_tilt = std::numbers::pi_v<float> / 8.0f;
    constexpr float gear_tilt_speed = 14.0f;

    float animate_tilt(bool tilted)
    {
        ImGuiStorage* storage = ImGui::GetStateStorage();
        const ImGuiID id = ImGui::GetID("##gear_tilt");
        const float target = tilted ? gear_tilt : 0.0f;
        const float t = std::min(ImGui::GetIO().DeltaTime * gear_tilt_speed, 1.0f);
        const float rotation = ImLerp(storage->GetFloat(id, 0.0f), target, t);
        storage->SetFloat(id, rotation);
        return rotation;
    }

    void fade_header(const char* title)
    {
        Core::FieldLabel(title);

        const float left = ImGui::GetCursorScreenPos().x;
        const float right = left + ImGui::GetContentRegionAvail().x;
        const float y = std::floor(ImGui::GetCursorScreenPos().y - ImGui::GetStyle().ItemSpacing.y * 0.5f);

        const ImVec4 accent = AccentColor;
        const ImU32 solid = ImGui::GetColorU32({ accent.x, accent.y, accent.z, accent.w * 0.7f });
        const ImU32 clear = ImGui::GetColorU32({ accent.x, accent.y, accent.z, 0.0f });

        ImGui::GetWindowDrawList()->AddRectFilledMultiColor({ left, y }, { right, y + 1.0f }, solid, clear, clear, solid);
    }

    void draw_gear(ImDrawList* draw, ImVec2 center, ImU32 color, float rotation)
    {
        for (int i = 0; i < 8; ++i)
        {
            const float angle = rotation + i * std::numbers::pi_v<float> / 4.0f;
            const ImVec2 direction{ std::cos(angle), std::sin(angle) };
            draw->AddLine(center + direction * 4.0f, center + direction * 6.5f, color, 2.0f);
        }

        draw->AddCircle(center, 4.0f, color, 12, 2.0f);
    }
}

RauchUi::Addon::Addon(float width, std::function<bool(const char* label)> draw) : width(width), draw(std::move(draw))
{
}

RauchUi::Addon::Addon(ImVec4& color) : Addon(Swatch(color))
{
}

bool RauchUi::DrawAddons(const char* label, Addons addons)
{
    if (addons.size() == 0) return false;

    const float spacing = ImGui::GetStyle().ItemInnerSpacing.x * 2.0f;

    float total_width = spacing * (addons.size() - 1);
    for (const Addon& addon : addons) total_width += addon.width;

    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(ImGui::GetContentRegionAvail().x - total_width, 0.0f));

    ImGui::PushID(label);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { 6.0f, 1.0f });

    bool changed = false;
    int index = 0;

    for (const Addon& addon : addons)
    {
        if (index > 0) ImGui::SameLine(0.0f, spacing);

        ImGui::PushID(index++);
        changed |= addon.draw(label);
        ImGui::PopID();
    }

    ImGui::PopStyleVar();
    ImGui::PopID();

    return changed;
}

void RauchUi::Label(const char* text, Addons addons)
{
    Core::FieldLabel(text);
    DrawAddons(text, addons);
}

RauchUi::Addon RauchUi::Gear(Content content)
{
    return { gear_size, [content = std::move(content)](const char* label)
    {
        if (ImGui::InvisibleButton("##gear", { gear_size, gear_size })) ImGui::OpenPopup("##gear_popup");

        const ImVec2 center = (ImGui::GetItemRectMin() + ImGui::GetItemRectMax()) * 0.5f;
        const bool hovered = ImGui::IsItemHovered();
        const bool open = ImGui::IsPopupOpen("##gear_popup");
        const ImU32 color = open ? Core::Accent() : Core::Color(hovered ? ImGuiCol_Text : ImGuiCol_TextDisabled);
        draw_gear(ImGui::GetWindowDrawList(), center, color, animate_tilt(hovered || open));

        ImGui::SetNextWindowSizeConstraints({ gear_popup_width, 0.0f }, { gear_popup_width, FLT_MAX });
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 10.0f, 8.0f });

        if (ImGui::BeginPopup("##gear_popup"))
        {
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { 10.0f, 7.0f });
            fade_header(label);
            content();
            ImGui::PopStyleVar();
            ImGui::EndPopup();
        }

        ImGui::PopStyleVar();
        return false;
    } };
}

RauchUi::Addon RauchUi::Swatch(ImVec4& color)
{
    return { 18.0f, [&color](const char*)

 {

return ColorButton("##swatch", color);
} };
}

RauchUi::Addon RauchUi::MiniSlider(float& value, float min, float max, float width)
{
    return { width, [&value, min, max, width](const char*)
 {
return CompactSlider("##slider", value, min, max, width);
} };
}

RauchUi::Addon RauchUi::MiniSlider(int& value, int min, int max, float width)
{
    return { width, [&value, min, max, width](const char*)
 {
return CompactSlider("##slider", value, min, max, width);
} };
}

RauchUi::Addon RauchUi::MiniTextBox(char* buffer, std::size_t size, const char* hint, float width)
{
    return { width, [buffer, size, hint, width](const char*)
 {
return CompactTextBox("##text", buffer, size, hint, width);
} };
}

RauchUi::Addon RauchUi::MiniKeybind(ImGuiKey& key, float width)
{
    return { width, [&key, width](const char*)
 {
return KeyButton("##key", key, { width, ImGui::GetFrameHeight() });
} };
}

RauchUi::Addon RauchUi::MiniDropdown(int& selected, Items items, float width)
{
    return { width, [&selected, items, width](const char*)
 {
return CompactDropdown("##dropdown", selected, items, width);
} };
}

RauchUi::Addon RauchUi::MiniDropdown(int& selected, ItemList items, float width)
{
    return MiniDropdown(selected, Items(items.begin(), items.size()), width);
}
