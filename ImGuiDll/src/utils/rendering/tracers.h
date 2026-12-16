#pragma once

#include "features.h"

struct Tracer
{
    ubiVector3 world_start;
    ubiVector3 world_end;

    ImU32 color;
    float thickness;

    std::chrono::steady_clock::time_point start_time;
};

inline std::vector<Tracer> active_tracers;

inline auto add_tracer(ubiVector3 start_pos, ubiVector3 end_pos, float thickness, bool enable) -> void
{
    if (!enable)
        return;

    Tracer tracer{};

    tracer.world_start = start_pos;
    tracer.world_end = end_pos;
    tracer.color = IM_COL32(255, 255, 255, 255);
    tracer.thickness = thickness;
    tracer.start_time = std::chrono::steady_clock::now();

    active_tracers.push_back(tracer);

    if (active_tracers.size() > 50)
        active_tracers.erase(active_tracers.begin());
}

inline auto render_tracers() -> void
{
    auto now = std::chrono::steady_clock::now();

    auto draw = ImGui::GetBackgroundDrawList();

    for (int i = 0; i < active_tracers.size(); i++)
    {
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - active_tracers[ i ].start_time
        ).count();

        if (elapsed >= 2000)
        {
            active_tracers.erase(active_tracers.begin() + i);
            i--;
            continue;
        }

        auto direction = active_tracers[ i ].world_end - active_tracers[ i ].world_start;

        auto distance = direction.Length();

        if (distance <= 0.001f)
            continue;

        direction.Normalize();

        auto alpha = 255 - (int)(255.f * ((float)elapsed / 2000.f));

        auto color = IM_COL32(255, 255, 255, alpha);

        auto num = (int)(distance / 0.1f);

        for (int j = 0; j <= num; j++)
        {
            auto pos = active_tracers[ i ].world_start + direction * (0.1f * j);

            ubiVector2 screen_pos;

            if (!havok::CameraManager::get()->world_to_screen(pos, screen_pos))
                continue;

            draw->AddCircleFilled(
                ImVec2(screen_pos.x, screen_pos.y),
                active_tracers[ i ].thickness,
                color
            );
        }
    }
}