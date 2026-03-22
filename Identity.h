#pragma once

#include "Unit.h"
#include "Dummy.h"
#include "RandomUtils.h"
#include "SkillRotation.h"

class Identity : public Unit
{
	int skill1used = 0;
	int skill2used = 0;
	int skill3used = 0;
	int counterUsed = 0;

protected:
	int minSpeedBase = 0;
	int maxSpeedBase = 0;

	void initSpeed();

	virtual void useSkill1(Dummy* dummy) = 0;
	virtual void useSkill2(Dummy* dummy) = 0;
	virtual void useSkill3(Dummy* dummy) = 0;
	virtual void useCounter(Dummy* dummy) = 0;

	void useSkill(SkillId skillId, Dummy* dummy);

	void useTopSkill(Dummy* dummy);
	void useBottomSkill(Dummy* dummy);
	void useBottomSkillAsCounter(Dummy* dummy);

public:
	SkillRotation skills;

	virtual void reset();

	void handleTurnStart();
	void handleTurnEnd();

	virtual void takeTurn(Dummy* dummy) = 0;
	
	virtual ~Identity() = default;
};

