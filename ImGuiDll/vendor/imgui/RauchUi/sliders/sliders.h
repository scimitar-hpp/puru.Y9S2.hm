#pragma once

namespace RauchUi
{
    bool Slider(const char* label, float& value, float min, float max, const char* format = "%.1f");
    bool Slider(const char* label, int& value, int min, int max);
    void ProgressBar(const char* label, float fraction);

    bool CompactSlider(const char* id, float& value, float min, float max, float width, const char* format = "%.1f");
    bool CompactSlider(const char* id, int& value, int min, int max, float width);
}
