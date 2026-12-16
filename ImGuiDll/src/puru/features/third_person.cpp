#include "features.h"

auto puru::third_person() -> void // FIXME-OPT: This is really complicated, it works but may want to rethink the flow of this.
{
	if (!scimitar::RoundManager::isInRound()) return;

	auto RenderManager = *( _QWORD* )(image + 0x08FEA288);
	auto CameraManager = *( _QWORD* )(image + 0x8318818);

	static bool WasPressed = false;
	bool Pressed = RauchUi::IsKeyDown(Globals->Keys.ThirdPersonkey);

	if (Pressed && !WasPressed)
	{
		Globals->Misc.bThirdPerson = !Globals->Misc.bThirdPerson;
	}

	WasPressed = Pressed;

	auto GameManager = scimitar::GameManager::get();
	if (!valid(GameManager)) return;

	auto Controller = GameManager->getLocalController();
	if (!valid(Controller)) return;

	auto Pawn = Controller->getPawn();
	if (!valid(Pawn)) return;

	auto Entity = Pawn->getEntity();
	if (!valid(Entity)) return;

	auto AIComponent = Entity->getAIComponent();
	if (!valid(AIComponent)) return;

	auto EDrvLeaning = AIComponent->resolveAIComponent(scimitar::EMovementComponent::EDrvLeaning);
	auto EDrvSprinting = AIComponent->resolveAIComponent(scimitar::EMovementComponent::EDrvSprinting);

	int Lean = 0;
	bool IsSprinting = false;

	IsSprinting = *( bool* )(( _QWORD )EDrvSprinting + 0x120);
	Lean = *( int* )(( _QWORD )EDrvLeaning + 0x70);

	auto RenderOptions = *( _QWORD* )(RenderManager + 0x20);
	if (!valid(RenderOptions)) return;

	auto Camera = ( havok::ubiVector3* )(CameraManager + 0x20);
	bool Active = Globals->Misc.bThirdPerson; 

	static bool WasActive = false;
	static bool WasSprinting = false;
	static int WasLean = -1;
	static float WasDistance = -1.f;
	static float WasTopDistance = 1.f;

	static auto Toggled = std::chrono::steady_clock::now();
	static auto Tween = tweeny::from(0.f, 0.f, 0.f).to(0.f, 0.f, 0.f).during(1u).build();

	float Distance = -Globals->Misc.fBackDistance;
	float TopDistance = Globals->Misc.fTopDistance;

	if (Active != WasActive || (Active && (Lean != WasLean || IsSprinting != WasSprinting || Distance != WasDistance || TopDistance != WasTopDistance)))
	{
		WasActive = Active;
		WasLean = Lean;
		WasSprinting = IsSprinting;
		WasDistance = Distance;
		WasTopDistance = TopDistance;

		Toggled = std::chrono::steady_clock::now();

		float LeanX = 0.f;

		if (Lean == 1)
		{
			LeanX = -0.3f;
		}
		else if (Lean == 2)
		{
			LeanX = 0.3f;
		}

		float TargetY = Active ? Distance : 0.f;
		float TargetZ = Active && !IsSprinting && Lean == 0 ? TopDistance : 0.f;

		Tween = tweeny::from(Camera->x, Camera->y, Camera->z).to(Active ? LeanX : 0.f, TargetY, TargetZ).via(tweeny::easing::cubicOut).during(550u).build();
	}

	auto [x, y, z] = Tween.seek(( uint32_t )std::chrono::duration_cast< std::chrono::milliseconds >(std::chrono::steady_clock::now() - Toggled).count());

	*Camera = { x, y, z };
	*( bool* )(RenderOptions + 0x42C) = Active || y < -0.2f;
}