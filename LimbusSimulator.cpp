#include <iostream>

#include "Simulation.h"

#include "Identities/MaoFaust.h"
#include "Identities/MaoRyoshu.h"
#include "Identities/MaoOutis.h"
#include "Identities/WuYiSang.h"
#include "Identities/DrifterSinclair.h"
#include "Identities/LordHongLu.h"
#include "Identities/XiChunIshmael.h"
#include "Identities/SiMeursault.h"

int main()
{
	// RandomUtils::setSeed(42);
	auto ids = std::vector<std::unique_ptr<Identity>>{};

	ids.emplace_back(std::make_unique<MaoFaust>());
	ids.emplace_back(std::make_unique<MaoRyoshu>());
	ids.emplace_back(std::make_unique<MaoOutis>());

	ids.emplace_back(std::make_unique<SiMeursault>());
	ids.emplace_back(std::make_unique<DrifterSinclair>());

	ids.emplace_back(std::make_unique<LordHongLu>());

	ids.emplace_back(std::make_unique<XiChunIshmael>());

	Simulation sim(std::move(ids));
	sim.run(30, 10000);

	return 0;
}
