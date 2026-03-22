#include "Simulation.h"

#include <iostream>

std::vector<Identity*> Simulation::getIds()
{
	std::vector<Identity*> ids;

	for (auto& id : idsStorage)
		ids.push_back(id.get());

	return ids;
}

void Simulation::runTurn()
{
	std::vector<Identity*> ids = getIds();

	for (auto& id : ids)
		id->handleTurnStart();
	dummy.handleEffectTurnStart();

	std::sort(ids.begin(), ids.end(), [](Identity* a, Identity* b) {
		return a->currentSpeed > b->currentSpeed;
		});

	for (auto& id : ids)
	{
		dummy.startAttackRecord(id);
		id->takeTurn(&dummy);
		dummy.stopAttackRecord(id);
	}

	for (auto& id : ids)
		id->handleTurnEnd();
	dummy.handleEffectTurnEnd();
}

void Simulation::run(int turns, int batches)
{
	for (int i = 0; i < batches; ++i)
	{
		for (int j = 0; j < turns; ++j)
		{
			runTurn();
		}

		dummy.reset();

		for (auto& id : getIds())
			id->resetEffects();
	}

	std::cout << "Total Rupture count delta: " << dummy.getTurnRuptureCount() << '\n';
	std::cout << "Average Rupture count per turn: " << static_cast<double>(dummy.getTurnRuptureCount()) / (turns * batches) << '\n';
}
