#include "features.h"

auto puru::vault_tp() -> void
{
	if (!scimitar::RoundManager::isInRound()) return;

	auto GameManager = scimitar::GameManager::get();
	if (!valid(GameManager)) return;

	auto Controller = GameManager->getLocalController();
	if (!valid(Controller)) return;

	auto Pawn = Controller->getPawn();
	if (!valid(Pawn)) return;

	auto Entity = Pawn->getEntity();
	if (!valid(Entity)) return;

	auto EDrvVaulting = Entity->getEngineDriverVaulting();
	if (!valid(EDrvVaulting)) return;

	scimitar::Entity* ClosestEntity = (scimitar::Entity*)puru::getNearestEntity(1);
	if (!valid(ClosestEntity)) return;

	auto CameraManager = AnvilNext::CameraManager::get();
	if (!valid(CameraManager)) return;

	havok::ubiVector3 TargetOrigin = ClosestEntity->getOrigin();
	havok::ubiVector2 Screen;

	if (Globals->Misc.bVaultTP)
	{
		ID3D11ShaderResourceView* vault_icon = rendering::get_operator_icon("Vault");

		if (CameraManager->worldToScreen(TargetOrigin, Screen))
		{
			havok::ubiVector3 CameraPosition = CameraManager->getViewMatrix().view_translation;

			float dx = TargetOrigin.x - CameraPosition.x;
			float dy = TargetOrigin.y - CameraPosition.y;
			float dz = TargetOrigin.z - CameraPosition.z;

			float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

			float size = 36.0f * (4.0f / distance);

			size = std::clamp(size, 12.0f, 36.0f);

			ImGui::GetBackgroundDrawList()->AddImage(( ImTextureID )vault_icon, ImVec2(Screen.x - size * 0.5f, Screen.y - size * 0.5f), ImVec2(Screen.x + size * 0.5f, Screen.y + size * 0.5f), ImVec2(0, 0));
		}

		if (RauchUi::IsKeyDown(Globals->Keys.VaultTPkey) & 0x1)
		{
			EDrvVaulting->vault(TargetOrigin);
		}
	}
}