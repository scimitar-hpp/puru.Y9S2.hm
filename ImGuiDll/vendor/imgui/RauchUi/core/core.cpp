#include "core.h"

#include "../style/style.h"

ImU32 RauchUi::Core::Color(ImGuiCol idx)
{
    return ImGui::GetColorU32(idx);
}

ImU32 RauchUi::Core::Accent()
{
    return ImGui::GetColorU32(AccentColor);
}

const char* RauchUi::Core::LabelEnd(const char* label)
{
    return ImGui::FindRenderedTextEnd(label);
}

void RauchUi::Core::DrawLabel(ImDrawList* draw, ImVec2 pos, ImU32 color, const char* label)
{
    draw->AddText(pos, color, label, LabelEnd(label));
}

void RauchUi::Core::FieldLabel(const char* label)
{
    if (LabelEnd(label) != label) ImGui::TextUnformatted(label, LabelEnd(label));
}

void RauchUi::Core::Header(const char* title)
{
    FieldLabel(title);

    const ImVec2 window_pos = ImGui::GetWindowPos();
    const float y = ImGui::GetCursorScreenPos().y - ImGui::GetStyle().ItemSpacing.y * 0.5f;
    ImGui::GetWindowDrawList()->AddLine({ window_pos.x, y }, { window_pos.x + ImGui::GetWindowWidth(), y }, Color(ImGuiCol_Border));
}

void RauchUi::Core::DrawTrack(ImDrawList* draw, const ImRect& track, float fraction)
{
    const float fill_x = track.Min.x + track.GetWidth() * fraction;
    draw->AddRectFilled(track.Min, track.Max, Color(ImGuiCol_Border), 2.0f);
    draw->AddRectFilled(track.Min, { fill_x, track.Max.y }, Accent(), 2.0f);
}
