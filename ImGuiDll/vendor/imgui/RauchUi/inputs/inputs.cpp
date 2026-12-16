#include "../core/core.h"
#include "inputs.h"

bool RauchUi::TextBox(const char* label, char* buffer, std::size_t size, const char* hint)
{
    if (!buffer || size == 0) return false;

    Core::FieldLabel(label);
    ImGui::PushID(label);
    ImGui::SetNextItemWidth(-FLT_MIN);
    const bool changed = ImGui::InputTextWithHint("##input", hint, buffer, size);
    ImGui::PopID();
    return changed;
}

bool RauchUi::CompactTextBox(const char* id, char* buffer, std::size_t size, const char* hint, float width)
{
    if (!buffer || size == 0) return false;

    ImGui::SetNextItemWidth(width);
    return ImGui::InputTextWithHint(id, hint, buffer, size);
}

bool RauchUi::NumberBox(const char* label, int& value, int step)
{
    Core::FieldLabel(label);
    ImGui::PushID(label);
    ImGui::SetNextItemWidth(-FLT_MIN);
    const bool changed = ImGui::InputInt("##input", &value, step, step * 10);
    ImGui::PopID();
    return changed;
}

bool RauchUi::NumberBox(const char* label, float& value, float step, const char* format)
{
    Core::FieldLabel(label);
    ImGui::PushID(label);
    ImGui::SetNextItemWidth(-FLT_MIN);
    const bool changed = ImGui::InputFloat("##input", &value, step, step * 10.0f, format);
    ImGui::PopID();
    return changed;
}
