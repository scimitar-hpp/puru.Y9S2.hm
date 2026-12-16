#include "features.h"


auto puru::dev() -> void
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

	auto R6CharacterComponent = Entity->getR6CharacterComponent();
	if (!valid(R6CharacterComponent)) return;

	auto PhysicsWorld = R6CharacterComponent->getPhysicsWorld();
	if (!valid(PhysicsWorld)) return;

	auto AIComponent = Entity->getAIComponent();
	if (!valid(AIComponent)) return;

	auto EDrvVaulting = AIComponent->resolveAIComponent(scimitar::EMovementComponent::EDrvVaulting);
	if (!valid(EDrvVaulting)) return;

	auto wc = Entity->getWeaponItemComponent();
	if (!valid(wc)) return;

	auto wss = wc->getWeaponShootingSystem();
	if (!valid(wss)) return;

	auto Owner = wc->getOwner();
	if (!valid(Owner)) return;
	
	auto Network = GameManager->getNetwork();
	if (!valid(Network)) return;

	auto NetworkList = Network->getNetworkList();

	if (bPrinted == false)
	{
		for (auto Client : NetworkList)
		{
			if (!valid(Client)) continue;
			if (Client->getOwner() != Pawn) continue;
			printf("Client: %p\n", Client);
		}

		printf("GameManager: %p\n", GameManager);
		printf("Network: %p\n", Network);
		printf("Controller: %p\n", Controller);
		printf("Pawn: %p\n", Pawn);
		bPrinted = true;
	}
}