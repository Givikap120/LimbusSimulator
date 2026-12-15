#pragma once

#include "../UnitsBase/Heishou.h"

class MaoOutis :
    public Heishou
{
	bool usesCounter() const;

protected:

	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	MaoOutis();

	int plannedClashes() const override;
	void takeTurn(Dummy* dummy) override;
};
