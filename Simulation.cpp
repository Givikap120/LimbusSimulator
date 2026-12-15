#include "Simulation.h"

#include <iomanip>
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

	std::stable_sort(ids.begin(), ids.end(), [](Identity* a, Identity* b) {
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
	auto ids = getIds();
	dummy.startRun(ids);
	for (auto* id : ids) id->setupTeam(ids);
	if (turns <= 0 || batches <= 0 || ids.empty()) return;

	for (int i = 0; i < batches; ++i)
	{
		dummy.reset();
		for (auto* id : ids) id->reset();

		for (int j = 0; j < turns; ++j)
			runTurn();
	}

	double totalTurns = static_cast<double>(turns) * batches;
	std::cout << "Average Rupture contribution per turn\n";
	std::cout << std::fixed << std::setprecision(2);

	for (auto* id : ids)
		std::cout << id->getName() << ": Count " << dummy.getCountDelta(id) / totalTurns
			<< ", Potency " << dummy.getPotencyApplied(id) / totalTurns
			<< ", Procs " << dummy.getRuptureProcs(id) / totalTurns << '\n';
}
