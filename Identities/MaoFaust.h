#pragma once

#include "../UnitsBase/Heishou.h"

class MaoFaust : public Heishou
{
	int turns = 0;
	void useSkill3(Dummy* dummy, bool enhanced);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	MaoFaust();

	int plannedClashes() const override { return turns >= 2 ? 2 : 1; }
	void takeTurn(Dummy* dummy) override;
	void handleTurnEnd() override;
	void reset() override;
};
