#pragma once

#include "../UnitsBase/Heishou.h"

class MaoOutis :
    public Heishou
{
	bool useEbonyStem;
	bool planEgo() override;
	bool usesCounter() const;

protected:

	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	explicit MaoOutis(bool useEbonyStem = false);

	int plannedClashes() const override;
	void takeTurn(Dummy* dummy) override;
};
