#pragma once

#include "../dropdowns/dropdowns.h"
#include "../layout/layout.h"

#include <imgui.h>

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <utility>

namespace RauchUi
{
    struct Addon
    {
        float width = 0.0f;
        std::function<bool(const char* label)> draw;

        Addon(float width, std::function<bool(const char* label)> draw);
        Addon(ImVec4& color);
    };

    using Addons = std::initializer_list<Addon>;

    bool DrawAddons(const char* label, Addons addons);

    void Label(const char* text, Addons addons = {});

    template <typename... Rest>
    void Label(const char* text, const Addon& first, Rest&&... rest)
    {
        Label(text, Addons{ first, Addon(std::forward<Rest>(rest))... });
    }

    Addon Gear(Content content);
    Addon Swatch(ImVec4& color);
    Addon MiniSlider(float& value, float min, float max, float width = 70.0f);
    Addon MiniSlider(int& value, int min, int max, float width = 70.0f);
    Addon MiniTextBox(char* buffer, std::size_t size, const char* hint = "", float width = 90.0f);
    Addon MiniKeybind(ImGuiKey& key, float width = 60.0f);
    Addon MiniDropdown(int& selected, Items items, float width = 90.0f);
    Addon MiniDropdown(int& selected, ItemList items, float width = 90.0f);

    template <std::size_t Size>
    Addon MiniTextBox(char (&buffer)[Size], const char* hint = "", float width = 90.0f)
    {
        return MiniTextBox(buffer, Size, hint, width);
    }
}
