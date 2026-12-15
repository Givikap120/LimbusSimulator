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

	// Reserve enemy attacks before sorting so speed cannot change who clashes.
	int available = 7;
	for (auto* id : ids)
	{
		if (id->canYieldClash()) continue;
		int clashes = std::min(available, id->plannedClashes());
		id->assignClashes(clashes);
		available -= clashes;
	}
	for (auto* id : ids)
	{
		if (!id->canYieldClash()) continue;
		int clashes = std::min(available, id->plannedClashes());
		id->assignClashes(clashes);
		available -= clashes;
	}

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
		for (auto* id : ids) id->onEncounterStart(ids);

		for (int j = 0; j < turns; ++j)
			runTurn();
	}

	double totalTurns = static_cast<double>(turns) * batches;
	std::cout << "Average Rupture contribution per turn\n";
	std::cout << std::fixed << std::setprecision(2);

	int64_t totalCount = 0;
	int64_t totalPotency = 0;
	int64_t totalProcs = 0;

	auto printRow = [totalTurns](const char* name, int64_t count, int64_t potency, int64_t procs)
	{
		std::cout << name << ": Count " << count / totalTurns
			<< ", Potency " << potency / totalTurns
			<< ", Procs " << procs / totalTurns << '\n';
	};

	for (auto* id : ids)
	{
		auto count = dummy.getCountDelta(id);
		auto potency = dummy.getPotencyApplied(id);
		auto procs = dummy.getRuptureProcs(id);

		totalCount += count;
		totalPotency += potency;
		totalProcs += procs;
		printRow(id->getName(), count, potency, procs);
	}

	printRow("Total", totalCount, totalPotency, totalProcs);
}
