#pragma once

#include <imgui.h>

namespace RauchUi
{
    bool ColorPicker(const char* label, ImVec4& color);
    bool ColorButton(const char* id, ImVec4& color);
}
