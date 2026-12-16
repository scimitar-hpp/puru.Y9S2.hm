#pragma once

#include <imgui.h>

#include <functional>

namespace RauchUi
{
    using Content = std::function<void()>;

    void Begin(const char* title, ImVec2 size = { 525.0f, 536.0f });
    void End();

    void Tab(const char* label, const Content& content);
    void SubTab(const char* label, const Content& content);
    void Column(const Content& content);
    void Panel(const char* title, const Content& content);
    bool Footer(const char* text, const char* button = nullptr);

    void Text(const char* text);
    void Separator(const char* label);
    void Tooltip(const char* text);
}
