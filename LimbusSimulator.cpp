#include <iostream>

#include "Simulation.h"

#include "MaoFaust.h"
#include "MaoRyoshu.h"
#include "MaoOutis.h"
#include "SiGregor.h"
#include "SiRodion.h"

int main()
{
	// RandomUtils::setSeed(42);
	auto ids = std::vector<std::unique_ptr<Identity>>{};

	ids.emplace_back(std::make_unique<MaoFaust>());
	ids.emplace_back(std::make_unique<MaoRyoshu>());
	ids.emplace_back(std::make_unique<MaoOutis>());

	ids.emplace_back(std::make_unique<SiGregor>());
	ids.emplace_back(std::make_unique<SiRodion>());

	Simulation sim(std::move(ids));
	sim.run(10, 10000);

	return 0;
}
