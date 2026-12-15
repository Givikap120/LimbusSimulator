#include <iostream>

#include "Simulation.h"

#include "Identities/MaoFaust.h"
#include "Identities/MaoRyoshu.h"
#include "Identities/MaoOutis.h"
#include "Identities/SiMeursault.h"
#include "Identities/SiRodion.h"
#include "Identities/LordHongLu.h"
#include "Identities/WCorpYiSang.h"

int main()
{
	// RandomUtils::setSeed(42);
	auto ids = std::vector<std::unique_ptr<Identity>>{};

	ids.emplace_back(std::make_unique<MaoFaust>());
	ids.emplace_back(std::make_unique<MaoRyoshu>());
	ids.emplace_back(std::make_unique<MaoOutis>());

	ids.emplace_back(std::make_unique<SiMeursault>());
	ids.emplace_back(std::make_unique<SiRodion>());

	ids.emplace_back(std::make_unique<LordHongLu>());

	ids.emplace_back(std::make_unique<WCorpYiSang>(4));

	Simulation sim(std::move(ids));
	sim.run(30, 10000);

	return 0;
}
