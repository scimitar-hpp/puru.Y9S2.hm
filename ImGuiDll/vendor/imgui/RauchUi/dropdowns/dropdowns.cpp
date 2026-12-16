#include "../core/core.h"
#include "dropdowns.h"

#include <algorithm>
#include <string>

namespace
{
    using namespace RauchUi;

    Items to_items(ItemList items)
    {
        return { items.begin(), items.size() };
    }

    void draw_arrows(ImVec2 pos, float width)
    {
        ImDrawList* draw = ImGui::GetWindowDrawList();
        const ImVec2 arrow_pos{ pos.x + width - 18.0f, pos.y + ImGui::GetFrameHeight() * 0.5f };
        ImGui::RenderArrow(draw, arrow_pos - ImVec2(0.0f, 7.0f), Core::Color(ImGuiCol_TextDisabled), ImGuiDir_Up, 0.5f);
        ImGui::RenderArrow(draw, arrow_pos + ImVec2(0.0f, 1.0f), Core::Color(ImGuiCol_TextDisabled), ImGuiDir_Down, 0.5f);
    }
}

bool RauchUi::Dropdown(const char* label, int& selected, Items items)
{
    if (items.empty()) return false;

    selected = std::clamp(selected, 0, static_cast<int>(items.size()) - 1);

    Core::FieldLabel(label);
    ImGui::PushID(label);

    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const float width = ImGui::GetContentRegionAvail().x;
    bool changed = false;

    ImGui::SetNextItemWidth(width);

    if (ImGui::BeginCombo("##combo", items[selected], ImGuiComboFlags_NoArrowButton))
    {
        for (int i = 0; i < static_cast<int>(items.size()); ++i)
        {
            ImGui::PushID(i);

            if (ImGui::Selectable(items[i], i == selected) && i != selected)
            {
                selected = i;
                changed = true;
            }

            ImGui::PopID();
        }

        ImGui::EndCombo();
    }

    draw_arrows(pos, width);

    ImGui::PopID();
    return changed;
}

bool RauchUi::Dropdown(const char* label, int& selected, ItemList items)
{
    return Dropdown(label, selected, to_items(items));
}

bool RauchUi::CompactDropdown(const char* id, int& selected, Items items, float width)
{
    if (items.empty()) return false;

    selected = std::clamp(selected, 0, static_cast<int>(items.size()) - 1);

    const ImVec2 pos = ImGui::GetCursorScreenPos();
    bool changed = false;

    ImGui::SetNextItemWidth(width);
    if (ImGui::BeginCombo(id, items[selected], ImGuiComboFlags_NoArrowButton))
    {
        for (int i = 0; i < static_cast<int>(items.size()); ++i)
        {
            ImGui::PushID(i);

            if (ImGui::Selectable(items[i], i == selected) && i != selected)
            {
                selected = i;
                changed = true;
            }

            ImGui::PopID();
        }

        ImGui::EndCombo();
    }

    const ImVec2 arrow_pos{ pos.x + width - 12.0f, pos.y + ImGui::GetFrameHeight() * 0.5f - 2.0f };
    ImGui::RenderArrow(ImGui::GetWindowDrawList(), arrow_pos, Core::Color(ImGuiCol_TextDisabled), ImGuiDir_Down, 0.4f);

    return changed;
}

bool RauchUi::MultiDropdown(const char* label, std::span<bool> selected, Items items)
{
    const std::size_t count = std::min(selected.size(), items.size());

    std::string preview;
    for (std::size_t i = 0; i < count; ++i)
    {
        if (!selected[i]) continue;

        if (!preview.empty()) preview += ", ";

        preview += items[i];
    }

    if (preview.empty()) preview = "None";

    Core::FieldLabel(label);
    ImGui::PushID(label);

    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const float width = ImGui::GetContentRegionAvail().x;
    bool changed = false;

    ImGui::SetNextItemWidth(width);
    if (ImGui::BeginCombo("##combo", preview.c_str(), ImGuiComboFlags_NoArrowButton))
    {
        for (std::size_t i = 0; i < count; ++i)
        {
            ImGui::PushID(static_cast<int>(i));

            if (ImGui::Selectable(items[i], selected[i], ImGuiSelectableFlags_NoAutoClosePopups))
            {
                selected[i] = !selected[i];
                changed = true;
            }

            ImGui::PopID();
        }

        ImGui::EndCombo();
    }

    draw_arrows(pos, width);

    ImGui::PopID();
    return changed;
}

bool RauchUi::MultiDropdown(const char* label, std::span<bool> selected, ItemList items)
{
    return MultiDropdown(label, selected, to_items(items));
}

bool RauchUi::ListBox(const char* label, int& selected, Items items, int visible_items)
{
    Core::FieldLabel(label);
    ImGui::PushID(label);

    const float height = std::max(visible_items, 1) * ImGui::GetTextLineHeightWithSpacing() + ImGui::GetStyle().FramePadding.y * 2.0f;
    bool changed = false;

    if (ImGui::BeginListBox("##list", { -FLT_MIN, height }))
    {
        for (int i = 0; i < static_cast<int>(items.size()); ++i)
        {
            ImGui::PushID(i);

            if (ImGui::Selectable(items[i], i == selected) && i != selected)
            {
                selected = i;
                changed = true;
            }

            ImGui::PopID();
        }

        ImGui::EndListBox();
    }

    ImGui::PopID();
    return changed;
}

bool RauchUi::ListBox(const char* label, int& selected, ItemList items, int visible_items)
{
    return ListBox(label, selected, to_items(items), visible_items);
}
