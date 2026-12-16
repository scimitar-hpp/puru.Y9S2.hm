

#include <imgui.h>	
#include"rendering.h"


auto RGBtoU32(int r, int g, int b) -> ImU32
{
	float fr = (float)r / 255.0f;
	float fg = (float)g / 255.0f;
	float fb = (float)b / 255.0f;
	return ImGui::GetColorU32(ImVec4(fr, fg, fb, 1));
}

auto rendering::draw_skeleton(const ImVec2& point1, const ImVec2& point2, const ImVec4& colour, float thickness) -> void
{
	ImU32 colournew = RGBtoU32(colour.x * 255, colour.y * 255, colour.z * 255);

	ImDrawList* drawlist = ImGui::GetBackgroundDrawList();
	drawlist->AddLine(point1, point2, colournew, thickness);
}

static auto tag_text(char(&out)[ 96 ], float distance, const char* name) -> void
{
	sprintf_s(out, "%dm %s", (int)std::lround(distance), name);
}

rendering::Rect rendering::player_tag(const ImVec2& pos, float distance, const char* name)
{
	char text[ 96 ];
	tag_text(text, distance, name);

	const ImVec2 size = ImGui::CalcTextSize(text);
	const ImVec2 t1(pos.x - size.x * 0.5f, pos.y - size.y - 8.f);
	return { t1, ImVec2(t1.x + size.x + 8.f, t1.y + size.y + 4.f) };
}

auto outlined_text(ImDrawList* bg, const ImVec2& pos, ImU32 black, ImU32 color, const char* text) -> void
{

	bg->AddText({ pos.x - 1, pos.y }, black, text);
	bg->AddText({ pos.x + 1, pos.y }, black, text);
	bg->AddText({ pos.x, pos.y - 1 }, black, text);
	bg->AddText({ pos.x, pos.y + 1 }, black, text);
	bg->AddText(pos, color, text);
}

auto vec4_to_u32(const ImVec4& c) -> ImU32
{

	return IM_COL32(static_cast<int>(c.x * 255.f), static_cast<int>(c.y * 255.f), static_cast<int>(c.z * 255.f), static_cast<int>(c.w * 255.f));
}

auto rendering::draw_simple_skeleton(const ImVec2& p1, const ImVec2& p2, const ImVec4& color, float thickness) -> void
{

	ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
	const ImU32 col = vec4_to_u32(color);
	draw_list->AddLine(p1, p2, col, thickness);
}

auto rendering::draw_outlined_skeleton(const ImVec2& p1, const ImVec2& p2, const ImVec4& color, float thickness) -> void
{

	ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
	draw_list->AddLine(p1, p2, IM_COL32(0, 0, 0, 255), thickness + 1.f);
	draw_list->AddLine(p1, p2, vec4_to_u32(color), thickness);
}

auto rendering::draw_bounding_box(const ImVec2& top_left, const ImVec2& bottom_right, const ImVec4& color, float thickness) -> void
{

	ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
	draw_list->AddRect(top_left, bottom_right, vec4_to_u32(color), 0.f, 0, thickness);
}

auto rendering::gadget_category_colour(const char* gadget_name) -> ImVec4
{

	if (!gadget_name)
	{
		return ImVec4(0.f, 0.5f, 1.f, 1.f);
	}

	auto eq = [gadget_name](const char* name)
		{
			return std::strcmp(gadget_name, name) == 0;
		};

	if (eq("Claymore") || eq("Cluster Charge") || eq("Nitro Cell") || eq("Gu") || eq("Frag Grenade") || eq("Impact") || eq("Trax") || eq("Goyo") || eq("Ela Mine") || eq("Razorbloom") || eq("F-NATT") || eq("LV Explosive Lance") || eq("Mozzie Pest") || eq("Assurya Laser Gate") ||
		eq("Zoto Canister") || eq("Airjab"))
	{
		return ImVec4(1.f, 0.f, 0.f, 1.f);
	}

	if (eq("Breach Charge") || eq("Thermite Breach") || eq("SELMA") || eq("X-Kairos") || eq("Hard Breach Device") || eq("Mag-NET") || eq("BU-GI"))
	{
		return ImVec4(0.f, 0.f, 1.f, 1.f);
	}

	if (eq("Drone") || eq("Shock Drone") || eq("Bulletproof Cam") || eq("Black Eye") || eq("Yokai Drone") || eq("Prisma") || eq("EE-ONE-D") || eq("Evil Eye") || eq("Argus Camera") || eq("Observation Blocker") || eq("Kludge Drone") || eq("Proximity Alarm"))
	{
		return ImVec4(1.f, 1.f, 1.f, 1.f);
	}

	if (eq("Shield") || eq("CCE Shield") || eq("Blitz Shield"))
	{
		return ImVec4(1.f, 0.f, 1.f, 1.f);
	}

	if (eq("Kiba Barrier"))
	{
		return ImVec4(0.6f, 0.f, 1.f, 1.f);
	}

	return ImVec4(0.f, 0.5f, 1.f, 1.f);
}

//auto rendering::draw_gadget_icon(const ImVec2& screen_pos, const ubiVector3& position, const char* gadget_name, const ImVec4& category_colour) -> void
//{
//	auto CameraManager = havok::CameraManager::get();
//	if (!valid(CameraManager)) return;
//
//	ubiVector3 CameraPosition = CameraManager->getViewMatrix().view_translation;
//
//	float dx = position.x - CameraPosition.x;
//	float dy = position.y - CameraPosition.y;
//	float dz = position.z - CameraPosition.z;
//
//	float Distance = sqrtf(dx * dx + dy * dy + dz * dz);
//
//	float Scale = Globals->Testing.fVaultMaxScale - (Distance / Globals->Testing.fVaultScaleDistance);
//	Scale = std::clamp(Scale, Globals->Testing.fVaultMinScale, Globals->Testing.fVaultMaxScale);
//	Scale *= Globals->Testing.fGadgetScale;
//
//	ID3D11ShaderResourceView* icon = get_gadget_icon(gadget_name);
//	if (!icon) return;
//
//	float IconSize = 18.f * Scale;
//	float IconHalf = IconSize * 0.5f;
//
//	float PlaceholderSize = 30.f * Scale;
//	float PlaceholderHalf = PlaceholderSize * 0.5f;
//
//	ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
//
//	if (ID3D11ShaderResourceView* placeholder = get_gadget_placeholder_icon())
//	{
//		draw_list->AddImage(
//			(ImTextureID)(intptr_t)placeholder,
//			ImVec2(screen_pos.x - PlaceholderHalf, screen_pos.y - PlaceholderHalf),
//			ImVec2(screen_pos.x + PlaceholderHalf, screen_pos.y + PlaceholderHalf),
//			ImVec2(0.f, 0.f),
//			ImVec2(1.f, 1.f),
//			vec4_to_u32(category_colour)
//		);
//	}
//
//	draw_list->AddImage(
//		(ImTextureID)(intptr_t)icon,
//		ImVec2(screen_pos.x - IconHalf, screen_pos.y - IconHalf),
//		ImVec2(screen_pos.x + IconHalf, screen_pos.y + IconHalf),
//		ImVec2(0.f, 0.f),
//		ImVec2(1.f, 1.f),
//		IM_COL32(255, 255, 255, 255)
//	);
//}

auto rendering::draw_rappel_icon(const ImVec2& screen_pos, const ImVec4& colour) -> void
{

	ID3D11ShaderResourceView* icon = get_rappel_icon();

	if (!icon)
	{
		ImGui::GetBackgroundDrawList()->AddCircleFilled(screen_pos, 4.f, vec4_to_u32(colour));
		return;
	}

	const float half_x = 14.f;
	const float half_y = 7.f;
	ImGui::GetBackgroundDrawList()->AddImage(reinterpret_cast<ImTextureID>(icon), ImVec2(screen_pos.x - half_x, screen_pos.y - half_y), ImVec2(screen_pos.x + half_x, screen_pos.y + half_y), ImVec2(0.f, 0.f), ImVec2(1.f, 1.f), vec4_to_u32(colour));
}

auto rendering::draw_player_tags(const ImVec2& position, float health, float max_health, float distance_meters, const char* username, const char* operatorname, const ImVec4& name_bg, const ImVec4& distance_bg, const void* key) -> void
{
	if (!username)
		username = "";

	if (!operatorname)
		operatorname = "";

	const float health_percentage = std::clamp(max_health > 0.f ? health / max_health : 0.f, 0.f, 1.f);

	static std::unordered_map<std::uintptr_t, float> animated_health;

	const auto anim_key = key ? reinterpret_cast<std::uintptr_t>(key) : std::hash<std::string>{}(username);
	auto [entry, inserted] = animated_health.try_emplace(anim_key, health_percentage);

	float& anim_health = entry->second;

	if (health_percentage < anim_health)
		anim_health = health_percentage;
	else
		anim_health += (health_percentage - anim_health) * (std::min)(ImGui::GetIO().DeltaTime * 6.f, 1.f);

	const std::string distance_str = std::to_string(static_cast<int>(std::round(distance_meters))) + "m ";
	const std::string full = distance_str + username;

	const ImVec2 full_size = ImGui::CalcTextSize(full.c_str());
	const ImVec2 distance_size = ImGui::CalcTextSize(distance_str.c_str());

	const float tag_width = full_size.x + 25.f;
	const float tag_height = full_size.y + 1.f;
	const float tag_x = position.x - (tag_width * 0.5f);
	const float tag_y = position.y - 25.f;

	const ImVec2 tag_top_left(tag_x, tag_y);
	const ImVec2 tag_bottom_right(tag_x + tag_width, tag_y + tag_height);
	const float split_x = tag_x + distance_size.x + 5.f;

	ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

	draw_list->AddRectFilled(tag_top_left, ImVec2(split_x, tag_bottom_right.y), ImGui::ColorConvertFloat4ToU32(distance_bg));
	draw_list->AddRectFilled(ImVec2(split_x, tag_top_left.y), tag_bottom_right, ImGui::ColorConvertFloat4ToU32(name_bg));

	const float text_x = tag_x + 6.f;
	const float text_y = tag_y + 2.f;

	outlined_text(draw_list, ImVec2(text_x, text_y), IM_COL32_BLACK, IM_COL32_WHITE, distance_str.c_str());
	outlined_text(draw_list, ImVec2(text_x + distance_size.x + 7.f, text_y), IM_COL32_BLACK, IM_COL32_WHITE, username);

	if (max_health > 0.0f)
	{
		const ImVec2 health_bar_pos(tag_x, tag_bottom_right.y + 3.f);
		const ImVec2 health_bar_size(tag_width, 1.f);

		const ImU32 health_color = IM_COL32((1.f - anim_health) * 255, 255 * anim_health * 0.9f, 0, 255);

		for (float glow = 1.3f; glow > 0.0f; glow -= 0.5f)
		{
			const float alpha = (glow / 1.3f) * 80.f;
			const ImU32 glow_col = (health_color & 0x00FFFFFF) | (static_cast<int>(alpha) << 24);

			draw_list->AddRectFilled(ImVec2(health_bar_pos.x - glow, health_bar_pos.y - glow), ImVec2(health_bar_pos.x + health_bar_size.x * anim_health + glow, health_bar_pos.y + health_bar_size.y + glow), glow_col);
		}

		draw_list->AddRectFilled(health_bar_pos, ImVec2(health_bar_pos.x + health_bar_size.x, health_bar_pos.y + health_bar_size.y), IM_COL32(0, 0, 0, 255));
		draw_list->AddRectFilled(health_bar_pos, ImVec2(health_bar_pos.x + health_bar_size.x * anim_health, health_bar_pos.y + health_bar_size.y), health_color);
	}

	if (ID3D11ShaderResourceView* icon = get_operator_icon(operatorname))
	{
		draw_list->AddImage((ImTextureID)(intptr_t)icon, ImVec2(tag_x - 24.f, tag_y - 3.3f), ImVec2(tag_x, tag_y + 20.7f), ImVec2(0.f, 0.f), ImVec2(1.f, 1.f), IM_COL32(255, 255, 255, 255));
	}
}