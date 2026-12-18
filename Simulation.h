#pragma once

#include <vector>
#include <memory>

#include "UnitsBase/Identity.h"
#include "UnitsBase/Dummy.h"

class Simulation
{
	std::vector<std::unique_ptr<Identity>> idsStorage;
	Dummy dummy;

	Resources startingResources;
	Resources resources;
	std::vector<Identity*> getIds();

	void runTurn(int turn);

public:
	Simulation(std::vector<std::unique_ptr<Identity>> ids, Resources initial = {})
		: idsStorage(std::move(ids)), startingResources(std::move(initial))
	{
	}

	const Resources& getResources() const { return resources; }
	const Dummy& getDummy() const { return dummy; }
	void run(int turns, int batches);
};
