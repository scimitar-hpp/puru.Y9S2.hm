#pragma once

#include <cstddef>

namespace RauchUi
{
    bool TextBox(const char* label, char* buffer, std::size_t size, const char* hint = "");

    template <std::size_t Size>
    bool TextBox(const char* label, char (&buffer)[Size], const char* hint = "")
    {
        return TextBox(label, buffer, Size, hint);
    }

    bool CompactTextBox(const char* id, char* buffer, std::size_t size, const char* hint, float width);

    bool NumberBox(const char* label, int& value, int step = 1);
    bool NumberBox(const char* label, float& value, float step = 0.1f, const char* format = "%.2f");
}
