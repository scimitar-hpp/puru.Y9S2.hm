#include "../core/core.h"
#include "notifications.h"

#include <algorithm>
#include <mutex>
#include <vector>

namespace
{
    using RauchUi::Notify::Type;

    constexpr float width = 300.0f;
    constexpr float margin = 16.0f;
    constexpr float spacing = 8.0f;
    constexpr float padding = 12.0f;
    constexpr float badge_radius = 9.0f;
    constexpr float fade_time = 0.25f;
    constexpr std::size_t max_visible = 8;
    constexpr std::size_t max_queued = 32;

    struct Notification
    {
        Type type;
        std::string title;
        std::string message;
        float duration;
        double created = -1.0;
        float y = -1.0f;
    };

    std::mutex mutex;
    std::vector<Notification> notifications;

    ImVec4 type_color(Type type)
    {
        switch (type)
        {
        case Type::Success:
            return { 0.30f, 0.78f, 0.47f, 1.0f };
        case Type::Warning:
            return { 0.95f, 0.69f, 0.25f, 1.0f };
        case Type::Error:
            return { 0.91f, 0.33f, 0.33f, 1.0f };
        default:
            return { 0.38f, 0.62f, 0.95f, 1.0f };
        }
    }

    ImU32 with_alpha(ImVec4 color, float alpha)
    {
        color.w *= alpha;
        return ImGui::GetColorU32(color);
    }

    ImU32 style_color(ImGuiCol idx, float alpha)
    {
        return with_alpha(ImGui::GetStyleColorVec4(idx), alpha);
    }

    float ease_out(float t)
    {
        const float inverse = 1.0f - t;
        return 1.0f - inverse * inverse * inverse;
    }

    void draw_badge(ImDrawList* draw, ImVec2 center, Type type, float alpha)
    {
        const ImU32 white = with_alpha({ 1.0f, 1.0f, 1.0f, 1.0f }, alpha);
        draw->AddCircleFilled(center, badge_radius, with_alpha(type_color(type), alpha));

        switch (type)
        {
        case Type::Success:
            ImGui::RenderCheckMark(draw, center - ImVec2(4.0f, 4.0f), white, 8.0f);
            break;
        case Type::Error:
            draw->AddLine(center - ImVec2(3.5f, 3.5f), center + ImVec2(3.5f, 3.5f), white, 1.5f);
            draw->AddLine(center + ImVec2(-3.5f, 3.5f), center + ImVec2(3.5f, -3.5f), white, 1.5f);
            break;
        case Type::Warning:
            draw->AddLine(center - ImVec2(0.0f, 4.5f), center + ImVec2(0.0f, 1.0f), white, 1.5f);
            draw->AddCircleFilled(center + ImVec2(0.0f, 4.0f), 1.0f, white);
            break;
        default:
            draw->AddCircleFilled(center - ImVec2(0.0f, 4.0f), 1.0f, white);
            draw->AddLine(center - ImVec2(0.0f, 1.5f), center + ImVec2(0.0f, 4.5f), white, 1.5f);
            break;
        }
    }
}

void RauchUi::Notify::Push(Type type, std::string title, std::string message, float duration)
{
    std::scoped_lock lock(mutex);

    if (notifications.size() >= max_queued) notifications.erase(notifications.begin());

    notifications.push_back({ type, std::move(title), std::move(message), std::max(duration, fade_time * 2.0f) });
}

void RauchUi::Notify::Render()
{
    std::scoped_lock lock(mutex);

    const double now = ImGui::GetTime();
    std::erase_if(notifications, [now](const Notification& n) { return n.created >= 0.0 && now - n.created >= n.duration; });

    const ImGuiIO& io = ImGui::GetIO();
    ImDrawList* draw = ImGui::GetForegroundDrawList();
    ImFont* font = ImGui::GetFont();
    const float font_size = ImGui::GetFontSize();
    const float text_x = padding * 2.0f + badge_radius * 2.0f;
    const float wrap_width = width - text_x - padding;
    const float smoothing = std::min(io.DeltaTime * 14.0f, 1.0f);

    float top = margin;

    for (std::size_t i = 0; i < std::min(notifications.size(), max_visible); ++i)
    {
        Notification& n = notifications[i];

        if (n.created < 0.0) n.created = now;

        const float age = static_cast<float>(now - n.created);
        const float remaining = n.duration - age;
        const float alpha = std::clamp(std::min(age, remaining) / fade_time, 0.0f, 1.0f);
        const float slide = (1.0f - ease_out(std::clamp(age / fade_time, 0.0f, 1.0f))) * (width + margin);

        const ImVec2 title_size = ImGui::CalcTextSize(n.title.c_str());
        const ImVec2 message_size = n.message.empty() ? ImVec2() : ImGui::CalcTextSize(n.message.c_str(), nullptr, false, wrap_width);
        const float height = padding * 2.0f + std::max(title_size.y + (n.message.empty() ? 0.0f : message_size.y + 4.0f), badge_radius * 2.0f);

        const float target_y = top;
        n.y = n.y < 0.0f ? target_y : ImLerp(n.y, target_y, smoothing);
        top = target_y + height + spacing;

        const ImVec2 min{ io.DisplaySize.x - margin - width + slide, n.y };
        const ImVec2 max{ min.x + width, min.y + height };
        const ImVec4 accent = type_color(n.type);

        draw->AddRectFilled(min, max, style_color(ImGuiCol_PopupBg, alpha * 0.97f), 4.0f);
        draw->AddRect(min, max, style_color(ImGuiCol_Border, alpha), 4.0f);
        draw->AddRectFilled(min, { min.x + 3.0f, max.y }, with_alpha(accent, alpha), 4.0f, ImDrawFlags_RoundCornersLeft);

        draw_badge(draw, { min.x + padding + badge_radius, min.y + padding + badge_radius }, n.type, alpha);

        const ImVec2 title_pos{ min.x + text_x, min.y + padding };
        draw->AddText(title_pos, style_color(ImGuiCol_Text, alpha), n.title.c_str());

        if (!n.message.empty())
        {
            draw->AddText(font, font_size, { title_pos.x, title_pos.y + title_size.y + 4.0f }, style_color(ImGuiCol_TextDisabled, alpha), n.message.c_str(), nullptr, wrap_width);
        }

        const float progress = std::clamp(remaining / n.duration, 0.0f, 1.0f);
        draw->AddRectFilled({ min.x + 3.0f, max.y - 2.0f }, { min.x + 3.0f + (width - 3.0f) * progress, max.y }, with_alpha(accent, alpha * 0.8f));
    }
}

void RauchUi::Notify::Info(std::string title, std::string message, float duration)
{
    Push(Type::Info, std::move(title), std::move(message), duration);
}

void RauchUi::Notify::Success(std::string title, std::string message, float duration)
{
    Push(Type::Success, std::move(title), std::move(message), duration);
}

void RauchUi::Notify::Warning(std::string title, std::string message, float duration)
{
    Push(Type::Warning, std::move(title), std::move(message), duration);
}

void RauchUi::Notify::Error(std::string title, std::string message, float duration)
{
    Push(Type::Error, std::move(title), std::move(message), duration);
}
