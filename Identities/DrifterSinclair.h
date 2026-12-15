#pragma once

#include "../UnitsBase/Identity.h"

class Swig;

class DrifterSinclair : public Identity
{
	Swig* swig = nullptr;

	void discard(SkillId skill);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	DrifterSinclair();
	bool canYieldClash() const override { return true; }
	void takeTurn(Dummy* dummy) override;
	void handleTurnEnd() override;
	void reset() override;
};
