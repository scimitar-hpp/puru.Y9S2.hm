#pragma once

#include <imgui.h>

namespace RauchUi
{
    bool Keybind(const char* label, ImGuiKey& key);
    bool KeyButton(const char* id, ImGuiKey& key, ImVec2 size);
    bool IsBinding();
    const char* KeyName(ImGuiKey key);


    int VirtualKey(ImGuiKey key);
    bool IsKeyDown(ImGuiKey key);
}
