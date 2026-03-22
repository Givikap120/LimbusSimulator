#include <iostream>

#include "Simulation.h"

#include "MaoFaust.h"
#include "MaoRyoshu.h"
#include "MaoOutis.h"

int main()
{
	auto ids = std::vector<std::unique_ptr<Identity>>{};

	//ids.emplace_back(std::make_unique<MaoFaust>());
	//ids.emplace_back(std::make_unique<MaoRyoshu>());
	ids.emplace_back(std::make_unique<MaoOutis>());

	Simulation sim(std::move(ids));
	sim.run(10, 100);

	return 0;
}