#include "../core/core.h"
#include "../addons/addons.h"
#include "colors.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace
{
    using namespace RauchUi;

    constexpr ImVec2 swatch_size{ 18.0f, 10.0f };
    constexpr float picker_width = 180.0f;
    constexpr float picker_height = 120.0f;
    constexpr float bar_height = 6.0f;
    constexpr float knob_radius = 4.5f;

    ImU32 hsv(float h, float s, float v)
    {
        return ImGui::GetColorU32(ImColor::HSV(h, s, v).Value);
    }

    float drag_fraction(ImVec2 pos, float width)
    {
        return std::clamp((ImGui::GetIO().MousePos.x - pos.x) / width, 0.0f, 1.0f);
    }

    void draw_knob(ImDrawList* draw, ImVec2 center)
    {
        draw->AddCircleFilled(center, knob_radius, IM_COL32_WHITE);
        draw->AddCircle(center, knob_radius, IM_COL32(0, 0, 0, 90));
    }

    bool bar(const char* id, float& value, ImVec2 pos)
    {
        ImGui::InvisibleButton(id, { picker_width, knob_radius * 2.0f });
        if (!ImGui::IsItemActive()) return false;

        value = drag_fraction(pos, picker_width);
        return true;
    }

    bool saturation_value_square(float h, float& s, float& v)
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        const ImVec2 max = pos + ImVec2(picker_width, picker_height);

        bool changed = false;
        ImGui::InvisibleButton("##sv", { picker_width, picker_height });
        if (ImGui::IsItemActive())
        {
            s = drag_fraction(pos, picker_width);
            v = 1.0f - std::clamp((ImGui::GetIO().MousePos.y - pos.y) / picker_height, 0.0f, 1.0f);
            changed = true;
        }

        draw->AddRectFilledMultiColor(pos, max, IM_COL32_WHITE, hsv(h, 1.0f, 1.0f), hsv(h, 1.0f, 1.0f), IM_COL32_WHITE);
        draw->AddRectFilledMultiColor(pos, max, IM_COL32_BLACK_TRANS, IM_COL32_BLACK_TRANS, IM_COL32_BLACK, IM_COL32_BLACK);
        draw->AddRect(pos, max, Core::Color(ImGuiCol_Border));

        const ImVec2 cursor{ pos.x + s * picker_width, pos.y + (1.0f - v) * picker_height };
        draw->AddCircleFilled(cursor, knob_radius, hsv(h, s, v));
        draw->AddCircle(cursor, knob_radius, IM_COL32_WHITE, 0, 1.5f);

        return changed;
    }

    bool hue_bar(float& h)
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();
        const ImVec2 pos = ImGui::GetCursorScreenPos();

        const bool changed = bar("##hue", h, pos);
        if (changed) h = std::min(h, 0.9999f);

        const float y = pos.y + knob_radius - bar_height * 0.5f;
        for (int i = 0; i < 6; ++i)
        {
            const float x0 = pos.x + picker_width * i / 6.0f;
            const float x1 = pos.x + picker_width * (i + 1) / 6.0f;
            const ImU32 left = hsv(i / 6.0f, 1.0f, 1.0f);
            const ImU32 right = hsv((i + 1) / 6.0f, 1.0f, 1.0f);
            draw->AddRectFilledMultiColor({ x0, y }, { x1, y + bar_height }, left, right, right, left);
        }

        draw_knob(draw, { pos.x + h * picker_width, pos.y + knob_radius });
        return changed;
    }

    bool alpha_bar(ImVec4& color)
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();
        const ImVec2 pos = ImGui::GetCursorScreenPos();

        const bool changed = bar("##alpha", color.w, pos);

        const float y = pos.y + knob_radius - bar_height * 0.5f;
        const ImVec2 min{ pos.x, y };
        const ImVec2 max{ pos.x + picker_width, y + bar_height };
        const ImU32 opaque = ImGui::GetColorU32({ color.x, color.y, color.z, 1.0f });
        const ImU32 clear = ImGui::GetColorU32({ color.x, color.y, color.z, 0.0f });

        draw->AddRectFilled(min, max, Core::Color(ImGuiCol_FrameBg));
        draw->AddRectFilledMultiColor(min, max, clear, opaque, opaque, clear);
        draw_knob(draw, { pos.x + color.w * picker_width, pos.y + knob_radius });

        return changed;
    }

    bool hex_field(ImVec4& color, float width)
    {
        const ImU32 packed = ImGui::ColorConvertFloat4ToU32(color);

        char hex[9];
        ImFormatString(hex, sizeof(hex), "%02X%02X%02X%02X", packed & 0xFF, (packed >> 8) & 0xFF, (packed >> 16) & 0xFF, (packed >> 24) & 0xFF);

        constexpr ImGuiInputTextFlags flags = ImGuiInputTextFlags_CharsHexadecimal | ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_AutoSelectAll;
        ImGui::SetNextItemWidth(width);
        if (!ImGui::InputText("##hex", hex, sizeof(hex), flags)) return false;

        const std::size_t length = std::strlen(hex);
        if (length != 6 && length != 8) return false;

        unsigned long rgba = std::strtoul(hex, nullptr, 16);
        if (length == 6) rgba = (rgba << 8) | 0xFF;

        color = {
            ((rgba >> 24) & 0xFF) / 255.0f,
            ((rgba >> 16) & 0xFF) / 255.0f,
            ((rgba >> 8) & 0xFF) / 255.0f,
            (rgba & 0xFF) / 255.0f
        };

        return true;
    }

    void preview(const ImVec4& color)
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();
        const float size = ImGui::GetFrameHeight();
        const ImVec2 pos = ImGui::GetCursorScreenPos();
        const ImVec2 max = pos + ImVec2(size, size);

        ImGui::Dummy({ size, size });
        draw->AddRectFilled(pos, max, Core::Color(ImGuiCol_FrameBg), 3.0f);
        draw->AddRectFilled(pos, max, ImGui::GetColorU32(color), 3.0f);
        draw->AddRect(pos, max, Core::Color(ImGuiCol_Border), 3.0f);
    }

    bool picker(ImVec4& color)
    {
        ImGuiStorage* storage = ImGui::GetStateStorage();
        const ImGuiID hue_id = ImGui::GetID("##hue_state");

        float h, s, v;
        ImGui::ColorConvertRGBtoHSV(color.x, color.y, color.z, h, s, v);
        if (s <= 0.0f || v <= 0.0f) h = storage->GetFloat(hue_id, h);

        const bool square_changed = saturation_value_square(h, s, v);
        const bool hue_changed = hue_bar(h);
        const bool alpha_changed = alpha_bar(color);

        if (square_changed || hue_changed) ImGui::ColorConvertHSVtoRGB(h, s, v, color.x, color.y, color.z);

        storage->SetFloat(hue_id, h);

        preview(color);
        ImGui::SameLine();
        const bool hex_changed = hex_field(color, picker_width - ImGui::GetFrameHeight() - ImGui::GetStyle().ItemSpacing.x);

        return square_changed || hue_changed || alpha_changed || hex_changed;
    }
}

bool RauchUi::ColorButton(const char* id, ImVec4& color)
{
    ImGui::PushID(id);

    if (ImGui::InvisibleButton("##swatch", { swatch_size.x, Core::CheckboxSize })) ImGui::OpenPopup("##picker");

    const ImVec2 center = (ImGui::GetItemRectMin() + ImGui::GetItemRectMax()) * 0.5f;
    const ImVec2 min = center - swatch_size * 0.5f;
    const ImVec2 max = center + swatch_size * 0.5f;

    ImDrawList* draw = ImGui::GetWindowDrawList();
    draw->AddRectFilled(min, max, ImGui::GetColorU32(color), 2.0f);
    draw->AddRect(min, max, Core::Color(ImGuiCol_Border), 2.0f);

    bool changed = false;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 10.0f, 10.0f });
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 8.0f, 8.0f });

    if (ImGui::BeginPopup("##picker"))
    {
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { 10.0f, 7.0f });
        changed = picker(color);
        ImGui::PopStyleVar();
        ImGui::EndPopup();
    }

    ImGui::PopStyleVar(2);

    ImGui::PopID();
    return changed;
}

bool RauchUi::ColorPicker(const char* label, ImVec4& color)
{
    Core::FieldLabel(label);
    return DrawAddons(label, { Swatch(color) });
}
