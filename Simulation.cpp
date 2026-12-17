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
	constexpr int enemyAttacks = 7;
	int available = enemyAttacks;
	for (auto* id : ids)
	{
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

	int64_t totalBreaks = 0;
	int64_t finalCount = 0;
	int64_t finalPotency = 0;

	for (int i = 0; i < batches; ++i)
	{
		dummy.reset();
		for (auto* id : ids) id->reset();
		for (auto* id : ids) id->onEncounterStart(ids);

		for (int j = 0; j < turns; ++j)
			runTurn();

		totalBreaks += dummy.getRuptureBreaks();
		finalCount += dummy.getEffectCount(EffectId::Rupture);
		finalPotency += std::min(dummy.getEffectPotency(EffectId::Rupture), 100);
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

	double runs = batches;
	std::cout << "\nAverage per " << turns << "-turn run\n"
		<< "Rupture Count breaks: " << totalBreaks / runs << '\n'
		<< "Final Rupture stack: Count " << finalCount / runs
		<< ", Potency " << finalPotency / runs << '\n';
}
