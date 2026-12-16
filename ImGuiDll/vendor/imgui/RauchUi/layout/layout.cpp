#include "../core/core.h"
#include "../style/style.h"
#include "layout.h"

#include <algorithm>
#include <cmath>

namespace
{
    using namespace RauchUi;

    constexpr float padding = 8.0f;
    constexpr float footer_height = 26.0f;
    constexpr float title_gap = 48.0f;

    struct
    {
        ImVec2 size;
        bool visible = false;

        float tab_x = 0.0f;
        int tab_index = 0;
        int selected_tab = 0;
        const char* tab_label = nullptr;
        Content tab_content;

        int sub_tab_index = 0;
        Content sub_tab_content;

        int column_index = 0;
        bool in_column = false;
        float column_width = 0.0f;
        float row_bottom = 0.0f;
        ImVec2 column_start;
    } state;

    void horizontal_line(float y)
    {
        const ImVec2 window_pos = ImGui::GetWindowPos();
        ImGui::GetWindowDrawList()->AddLine({ window_pos.x, window_pos.y + y }, { window_pos.x + state.size.x, window_pos.y + y }, Core::Color(ImGuiCol_Border));
    }

    void reset_columns()
    {
        state.column_index = 0;
        state.row_bottom = 0.0f;
    }

    void flush_columns()
    {
        if (state.column_index == 0)
            return;

        ImGui::SetCursorPos({ state.column_start.x, state.row_bottom });
        reset_columns();
    }

    bool tab_button(const char* label, bool selected)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        const ImGuiID id = window->GetID(label);
        const ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        const ImVec2 pos = window->DC.CursorPos;
        const ImRect bb(pos, pos + ImVec2(label_size.x + 30.0f, Core::BarHeight));

        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        const bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

        ImDrawList* draw = window->DrawList;
        const float center_y = bb.GetCenter().y;
        const ImU32 text_color = selected || hovered ? Core::Color(ImGuiCol_Text) : Core::Color(ImGuiCol_TextDisabled);

        draw->AddCircle({ bb.Min.x + 10.0f, center_y }, 4.0f, selected ? Core::Accent() : Core::Color(ImGuiCol_TextDisabled), 0, 1.5f);
        Core::DrawLabel(draw, { bb.Min.x + 20.0f, center_y - label_size.y * 0.5f }, text_color, label);

        if (selected) draw->AddRectFilled({ bb.Min.x, bb.Max.y - 2.0f }, bb.Max, Core::Accent());

        return pressed;
    }

    bool text_button(const char* label, bool selected)
    {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        const ImGuiID id = window->GetID(label);
        const ImVec2 inner_padding{ 10.0f, 5.0f };
        const ImVec2 label_size = ImGui::CalcTextSize(label, nullptr, true);
        const ImVec2 pos = window->DC.CursorPos;
        const ImRect bb(pos, pos + label_size + inner_padding * 2.0f);

        ImGui::ItemSize(bb);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        const bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

        ImDrawList* draw = window->DrawList;

        if (selected)
        {
            draw->AddRectFilled(bb.Min, bb.Max, Core::Color(ImGuiCol_FrameBg), 3.0f);
            draw->AddRect(bb.Min, bb.Max, Core::Color(ImGuiCol_Border), 3.0f);
        }

        Core::DrawLabel(draw, bb.Min + inner_padding, selected || hovered ? Core::Color(ImGuiCol_Text) : Core::Color(ImGuiCol_TextDisabled), label);

        return pressed;
    }

    void run_page()
    {
        ImGui::PushID(state.tab_label);

        reset_columns();
        state.sub_tab_index = 0;
        state.sub_tab_content = nullptr;

        state.tab_content();

        if (state.sub_tab_content)
        {
            reset_columns();
            state.sub_tab_content();
        }

        ImGui::PopID();
    }
}

void RauchUi::Begin(const char* title, ImVec2 size)
{
    ApplyStyle();

    state.size = size;
    state.tab_index = 0;
    state.tab_label = nullptr;
    state.tab_content = nullptr;

    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

    ImGui::SetNextWindowSize(size);
    state.visible = ImGui::Begin(title, nullptr, flags);
    if (!state.visible) return;

    horizontal_line(Core::BarHeight);

    ImGui::SetCursorPos({ padding + 4.0f, (Core::BarHeight - ImGui::GetTextLineHeight()) * 0.5f });
    Core::FieldLabel(title);

    state.tab_x = padding + 4.0f + ImGui::CalcTextSize(title, nullptr, true).x + title_gap;
}

void RauchUi::End()
{
    if (state.visible)
    {
        if (!state.tab_content && state.tab_index > 0) state.selected_tab = 0;

        ImGui::SetCursorPos({ 0.0f, Core::BarHeight + 1.0f });

        ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(0, 0, 0, 0));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { padding, padding });
        const ImVec2 page_size{ state.size.x, state.size.y - Core::BarHeight - footer_height - 2.0f };
        const bool page_visible = ImGui::BeginChild("##page", page_size, ImGuiChildFlags_AlwaysUseWindowPadding);
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();

        if (page_visible && state.tab_content) run_page();

        ImGui::EndChild();
    }

    ImGui::End();

    state.tab_content = nullptr;
    state.sub_tab_content = nullptr;
}

void RauchUi::Tab(const char* label, const Content& content)
{
    if (!state.visible) return;

    ImGui::SetCursorPos({ state.tab_x, 0.0f });

    ImGui::PushID("##tabs");
    if (tab_button(label, state.tab_index == state.selected_tab)) state.selected_tab = state.tab_index;

    ImGui::PopID();

    state.tab_x = ImGui::GetItemRectMax().x - ImGui::GetWindowPos().x;

    if (state.tab_index == state.selected_tab)
    {
        state.tab_label = label;
        state.tab_content = content;
    }

    ++state.tab_index;
}

void RauchUi::SubTab(const char* label, const Content& content)
{
    ImGuiStorage* storage = ImGui::GetStateStorage();
    const ImGuiID key = ImGui::GetID("##selected_sub_tab");
    int selected = storage->GetInt(key, 0);

    if (state.sub_tab_index > 0) ImGui::SameLine(0.0f, 4.0f);

    ImGui::PushID("##sub_tabs");

    if (text_button(label, state.sub_tab_index == selected))
    {
        selected = state.sub_tab_index;
        storage->SetInt(key, selected);
    }

    ImGui::PopID();

    if (state.sub_tab_index == selected) state.sub_tab_content = content;

    ++state.sub_tab_index;
}

void RauchUi::Column(const Content& content)
{
    const float spacing = ImGui::GetStyle().ItemSpacing.x;

    if (state.column_index % 2 == 0)
    {
        if (state.column_index > 0) ImGui::SetCursorPos({ state.column_start.x, state.row_bottom });

        state.column_start = ImGui::GetCursorPos();
        state.column_width = std::floor((ImGui::GetContentRegionAvail().x - spacing) * 0.5f);
    }
    else
    {
        ImGui::SetCursorPos({ state.column_start.x + state.column_width + spacing, state.column_start.y });
    }

    state.in_column = true;
    ImGui::BeginGroup();
    content();
    ImGui::EndGroup();
    state.in_column = false;

    state.row_bottom = std::max(state.row_bottom, ImGui::GetCursorPosY());
    ++state.column_index;
}

void RauchUi::Panel(const char* title, const Content& content)
{
    if (!state.in_column) flush_columns();

    const float width = state.in_column ? state.column_width : ImGui::GetContentRegionAvail().x;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 10.0f, 8.0f });
    const bool visible = ImGui::BeginChild(title, { width, 0.0f }, ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
    ImGui::PopStyleVar();

    if (visible)
    {
        Core::Header(title);
        content();
    }

    ImGui::EndChild();
}

bool RauchUi::Footer(const char* text, const char* button)
{
    if (!state.visible) return false;

    const float y = state.size.y - footer_height;
    horizontal_line(y);

    if (text)
    {
        ImGui::SetCursorPos({ padding + 4.0f, y + (footer_height - ImGui::GetTextLineHeight()) * 0.5f });
        ImGui::TextDisabled("%s", text);
    }

    if (!button) return false;

    const float button_width = ImGui::CalcTextSize(button, nullptr, true).x + 20.0f;
    ImGui::SetCursorPos({ state.size.x - button_width - padding, y + 2.0f });

    ImGui::PushID("##footer");
    const bool pressed = text_button(button, false);
    ImGui::PopID();

    return pressed;
}

void RauchUi::Text(const char* text)
{
    ImGui::TextUnformatted(text);
}

void RauchUi::Separator(const char* label)
{
    ImGui::PushStyleColor(ImGuiCol_Text, Core::Color(ImGuiCol_TextDisabled));
    Core::FieldLabel(label);
    ImGui::PopStyleColor();

    const ImVec2 min = ImGui::GetItemRectMin();
    const ImVec2 max = ImGui::GetItemRectMax();
    const float right = ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x;
    const float y = std::floor((min.y + max.y) * 0.5f);

    if (max.x + 8.0f < right) ImGui::GetWindowDrawList()->AddLine({ max.x + 8.0f, y }, { right, y }, Core::Color(ImGuiCol_Border));
}

void RauchUi::Tooltip(const char* text)
{
    ImGui::SetItemTooltip("%s", text);
}
