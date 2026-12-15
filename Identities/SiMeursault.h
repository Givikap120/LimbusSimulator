#pragma once

#include "../UnitsBase/Heishou.h"

class SiMeursault : public Heishou
{
	std::vector<Identity*> siAllies;
	void useMortalFlurry(Dummy* dummy);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	SiMeursault();
	void setupTeam(const std::vector<Identity*>& ids) override;
	void takeTurn(Dummy* dummy) override;
	void handleTurnEnd() override;
	void reset() override;
};
