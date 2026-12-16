#pragma once

#include "../addons/addons.h"

namespace RauchUi
{
    bool Checkbox(const char* label, bool& value, Addons addons = {});

    template <typename... Rest>
    bool Checkbox(const char* label, bool& value, const Addon& first, Rest&&... rest)
    {
        return Checkbox(label, value, Addons{ first, Addon(std::forward<Rest>(rest))... });
    }

    bool Radio(const char* label, int& value, int option);
}
