#pragma once

#include "../UnitsBase/Identity.h"

class WCorpYiSang : public Identity
{
	int passiveFromTurn;

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	explicit WCorpYiSang(int passiveFromTurn = 4);
	bool planEgo() override;
	void handleTurnEnd() override;
	void takeTurn(Dummy* dummy) override;
};
