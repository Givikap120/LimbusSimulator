#pragma once

#include "../UnitsBase/Heishou.h"

class SiMeursault : public Heishou
{
	bool useHollow;
	bool planEgo() override;
	std::vector<Identity*> siAllies;
	void useMortalFlurry(Dummy* dummy);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	explicit SiMeursault(bool useHollow = true);
	void setupTeam(const std::vector<Identity*>& ids) override;
	void takeTurn(Dummy* dummy) override;
	void handleTurnEnd() override;
	void reset() override;
};
