#pragma once

#include <vector>
#include <memory>

#include "UnitsBase/Identity.h"
#include "UnitsBase/Dummy.h"

class Simulation
{
	std::vector<std::unique_ptr<Identity>> idsStorage;
	Dummy dummy;

    std::vector<Identity*> getIds();

	void runTurn();

public:
	Simulation(std::vector<std::unique_ptr<Identity>> ids)
		: idsStorage(std::move(ids))
	{
	}

	const Dummy& getDummy() const { return dummy; }
	void run(int turns, int batches);
};
