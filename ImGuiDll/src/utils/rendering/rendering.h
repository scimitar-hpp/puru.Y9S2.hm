#pragma once

#include <imgui.h>
#include <stdio.h>
#include <cmath>

#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <iomanip>
#include <optional>
#include <print>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <d3d11.h>
#include <Psapi.h>
#include <TlHelp32.h>

#include "rappel_icon_data.h"
#include "operator_icons_data.h"
#include "operator_textures.h"
#include "gadget_textures.h"
#include "texture_loader.h"
#include "features.h"

namespace rendering
{
	struct Rect
	{
		ImVec2 t1, br;
	};

	Rect player_tag(const ImVec2& pos, float distance, const char* name);
	auto draw_skeleton(const ImVec2& point1, const ImVec2& point2, const ImVec4& colour, float thickness) -> void;

	auto draw_simple_skeleton(const ImVec2& p1, const ImVec2& p2, const ImVec4& color, float thickness) -> void;
	auto draw_outlined_skeleton(const ImVec2& p1, const ImVec2& p2, const ImVec4& color, float thickness) -> void;
	auto draw_bounding_box(const ImVec2& top_left, const ImVec2& bottom_right, const ImVec4& color, float thickness) -> void;
	auto gadget_category_colour(const char* gadget_name) -> ImVec4;
	auto draw_gadget_icon(const ImVec2& screen_pos, const havok::ubiVector3& position, const char* gadget_name, const ImVec4& category_colour) -> void;
	auto draw_rappel_icon(const ImVec2& screen_pos, const ImVec4& colour) -> void;
	auto draw_player_tags(const ImVec2& position, float health, float max_health, float distance_meters, const char* username, const char* operatorname, const ImVec4& name_bg, const ImVec4& distance_bg, const void* key = nullptr) -> void;
	auto draw_snap_label(__int64 entity, const char* label) -> void;
}