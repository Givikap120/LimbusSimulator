#pragma once

#include "../UnitsBase/Heishou.h"

class MaoOutis;

class MaoFaust : public Heishou
{
	const MaoOutis* outis = nullptr;
	int turns = 0;
	void useSkill3(Dummy* dummy, bool enhanced);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	MaoFaust();

	void setupTeam(const std::vector<Identity*>& ids) override;
	int plannedClashes() const override;
	void takeTurn(Dummy* dummy) override;
	void handleTurnEnd() override;
	void reset() override;
};
