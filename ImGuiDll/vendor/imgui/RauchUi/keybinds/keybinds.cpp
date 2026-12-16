#include "../core/core.h"
#include "keybinds.h"

#include <algorithm>

#include <imgui.h>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

ImGuiKey ImGui_ImplWin32_KeyEventToImGuiKey(WPARAM wParam, LPARAM lParam);

namespace
{
    constexpr float box_width = 90.0f;

    ImGuiID waiting_id = 0;

    bool is_bindable(ImGuiKey key)
    {
        return key < ImGuiKey_ReservedForModCtrl || key > ImGuiKey_ReservedForModSuper;
    }

    bool capture_key(ImGuiKey& key)
    {
        for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; ++k)
        {
            const ImGuiKey candidate = static_cast<ImGuiKey>(k);
            if (!is_bindable(candidate) || !ImGui::IsKeyPressed(candidate, false)) continue;

            key = candidate == ImGuiKey_Escape ? ImGuiKey_None : candidate;
            return true;
        }

        return false;
    }
}

bool RauchUi::Keybind(const char* label, ImGuiKey& key)
{
    ImGui::AlignTextToFramePadding();
    Core::FieldLabel(label);

    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(ImGui::GetContentRegionAvail().x - box_width, 0.0f));

    return KeyButton(label, key, { box_width, ImGui::GetFrameHeight() });
}

bool RauchUi::KeyButton(const char* label, ImGuiKey& key, ImVec2 size)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    const ImGuiID id = window->GetID(label);
    const ImVec2 pos = window->DC.CursorPos;
    const ImRect box(pos, pos + size);

    ImGui::ItemSize(box);
    if (!ImGui::ItemAdd(box, id)) return false;

    bool hovered, held;
    const bool pressed = ImGui::ButtonBehavior(box, id, &hovered, &held);
    bool changed = false;

    if (pressed)
    {
        waiting_id = id;
    }
    else if (waiting_id == id && capture_key(key))
    {
        waiting_id = 0;
        changed = true;
        ImGui::MarkItemEdited(id);
    }

    const bool waiting = waiting_id == id;
    const char* name = waiting ? "..." : KeyName(key);
    const ImVec2 name_size = ImGui::CalcTextSize(name);
    const ImVec2 name_pos{ std::max(box.GetCenter().x - name_size.x * 0.5f, box.Min.x + 4.0f), box.GetCenter().y - name_size.y * 0.5f };
    const ImVec4 clip{ box.Min.x + 2.0f, box.Min.y, box.Max.x - 2.0f, box.Max.y };

    ImDrawList* draw = window->DrawList;
    draw->AddRectFilled(box.Min, box.Max, Core::Color(hovered ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg), 3.0f);
    draw->AddRect(box.Min, box.Max, waiting ? Core::Accent() : Core::Color(ImGuiCol_Border), 3.0f);
    draw->AddText(ImGui::GetFont(), ImGui::GetFontSize(), name_pos, waiting ? Core::Accent() : Core::Color(ImGuiCol_TextDisabled), name, nullptr, 0.0f, &clip);

    return changed;
}

bool RauchUi::IsBinding()
{
    return waiting_id != 0;
}

const char* RauchUi::KeyName(ImGuiKey key)
{
    return key == ImGuiKey_None ? "None" : ImGui::GetKeyName(key);
}

bool game_focused()
{
    DWORD process_id = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process_id);
    return process_id == GetCurrentProcessId();
}

int RauchUi::VirtualKey(ImGuiKey key)
{
    switch (key)
    {
    case ImGuiKey_None:
        return 0;
    case ImGuiKey_MouseLeft:
        return VK_LBUTTON;
    case ImGuiKey_MouseRight:
        return VK_RBUTTON;
    case ImGuiKey_MouseMiddle:
        return VK_MBUTTON;
    case ImGuiKey_MouseX1:
        return VK_XBUTTON1;
    case ImGuiKey_MouseX2:
        return VK_XBUTTON2;
    default:
        break;
    }

    for (int vk = 1; vk < 256; ++vk)
    {
        if (ImGui_ImplWin32_KeyEventToImGuiKey(vk, 0) == key)
            return vk;
    }

    return 0;
}


bool RauchUi::IsKeyDown(ImGuiKey key)
{
    const int vk = RauchUi::VirtualKey(key);
    return vk != 0 && !IsBinding() && game_focused() && (GetAsyncKeyState(vk) & 0x8000);
}
