#pragma once

#include <initializer_list>
#include <span>

namespace RauchUi
{
    using Items = std::span<const char* const>;
    using ItemList = std::initializer_list<const char*>;

    bool Dropdown(const char* label, int& selected, Items items);
    bool Dropdown(const char* label, int& selected, ItemList items);

    bool CompactDropdown(const char* id, int& selected, Items items, float width);

    bool MultiDropdown(const char* label, std::span<bool> selected, Items items);
    bool MultiDropdown(const char* label, std::span<bool> selected, ItemList items);

    bool ListBox(const char* label, int& selected, Items items, int visible_items = 4);
    bool ListBox(const char* label, int& selected, ItemList items, int visible_items = 4);
}
