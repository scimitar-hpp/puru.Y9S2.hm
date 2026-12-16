#include "../core/core.h"
#include "sliders.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float knob_radius = 3.5f;
}

bool RauchUi::Slider(const char* label, float& value, float min, float max, const char* format)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems || max <= min) return false;

    const ImGuiID id = window->GetID(label);
    const float width = std::max(ImGui::GetContentRegionAvail().x, knob_radius * 4.0f);
    const float text_height = ImGui::GetTextLineHeight();
    const ImVec2 pos = window->DC.CursorPos;
    const ImRect bb(pos, pos + ImVec2(width, text_height + 14.0f));

    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, id)) return false;

    bool hovered, held;
    ImGui::ButtonBehavior(bb, id, &hovered, &held);

    const ImRect track(pos + ImVec2(knob_radius, text_height + 7.0f), pos + ImVec2(width - knob_radius, text_height + 10.0f));

    bool changed = false;

    if (held)
    {
        const float t = std::clamp((ImGui::GetIO().MousePos.x - track.Min.x) / track.GetWidth(), 0.0f, 1.0f);
        const float next = min + t * (max - min);

        if (next != value)
        {
            value = next;
            changed = true;
            ImGui::MarkItemEdited(id);
        }
    }

    const float fraction = std::isfinite(value) ? std::clamp((value - min) / (max - min), 0.0f, 1.0f) : 0.0f;

    char value_text[32];
    ImFormatString(value_text, sizeof(value_text), format, value);
    const float value_width = ImGui::CalcTextSize(value_text).x;

    ImDrawList* draw = window->DrawList;
    Core::DrawLabel(draw, pos, Core::Color(ImGuiCol_Text), label);
    draw->AddText({ bb.Max.x - value_width, pos.y }, Core::Color(ImGuiCol_TextDisabled), value_text);
    Core::DrawTrack(draw, track, fraction);
    draw->AddCircleFilled({ track.Min.x + track.GetWidth() * fraction, track.GetCenter().y }, knob_radius, IM_COL32_WHITE);

    return changed;
}

bool RauchUi::Slider(const char* label, int& value, int min, int max)
{
    float temp = static_cast<float>(value);
    if (!Slider(label, temp, static_cast<float>(min), static_cast<float>(max), "%.0f")) return false;

    const int next = static_cast<int>(std::lround(temp));
    if (next == value) return false;

    value = next;
    return true;
}

bool RauchUi::CompactSlider(const char* id, float& value, float min, float max, float width, const char* format)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems || max <= min) return false;

    const ImGuiID item_id = window->GetID(id);
    const ImVec2 pos = window->DC.CursorPos;
    const ImRect bb(pos, pos + ImVec2(std::max(width, knob_radius * 4.0f), ImGui::GetFrameHeight()));

    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, item_id)) return false;

    bool hovered, held;
    ImGui::ButtonBehavior(bb, item_id, &hovered, &held);

    const float center_y = bb.GetCenter().y;
    const ImRect track({ bb.Min.x + knob_radius, center_y - 1.5f }, { bb.Max.x - knob_radius, center_y + 1.5f });

    bool changed = false;

    if (held)
    {
        const float t = std::clamp((ImGui::GetIO().MousePos.x - track.Min.x) / track.GetWidth(), 0.0f, 1.0f);
        const float next = min + t * (max - min);
        if (next != value)
        {
            value = next;
            changed = true;
            ImGui::MarkItemEdited(item_id);
        }
    }

    if (hovered || held) ImGui::SetTooltip(format, value);

    const float fraction = std::isfinite(value) ? std::clamp((value - min) / (max - min), 0.0f, 1.0f) : 0.0f;

    ImDrawList* draw = window->DrawList;
    Core::DrawTrack(draw, track, fraction);
    draw->AddCircleFilled({ track.Min.x + track.GetWidth() * fraction, center_y }, knob_radius, IM_COL32_WHITE);

    return changed;
}

bool RauchUi::CompactSlider(const char* id, int& value, int min, int max, float width)
{
    float temp = static_cast<float>(value);
    if (!CompactSlider(id, temp, static_cast<float>(min), static_cast<float>(max), width, "%.0f")) return false;

    const int next = static_cast<int>(std::lround(temp));
    if (next == value) return false;

    value = next;
    return true;
}

void RauchUi::ProgressBar(const char* label, float fraction)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return;

    fraction = std::isfinite(fraction) ? std::clamp(fraction, 0.0f, 1.0f) : 0.0f;

    const float width = ImGui::GetContentRegionAvail().x;
    const float text_height = ImGui::GetTextLineHeight();
    const ImVec2 pos = window->DC.CursorPos;
    const ImRect bb(pos, pos + ImVec2(width, text_height + 10.0f));

    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, 0)) return;

    char value_text[16];
    ImFormatString(value_text, sizeof(value_text), "%d%%", static_cast<int>(fraction * 100.0f + 0.5f));
    const float value_width = ImGui::CalcTextSize(value_text).x;

    ImDrawList* draw = window->DrawList;
    Core::DrawLabel(draw, pos, Core::Color(ImGuiCol_Text), label);
    draw->AddText({ bb.Max.x - value_width, pos.y }, Core::Color(ImGuiCol_TextDisabled), value_text);
    Core::DrawTrack(draw, ImRect(pos + ImVec2(0.0f, text_height + 6.0f), pos + ImVec2(width, text_height + 9.0f)), fraction);
}
