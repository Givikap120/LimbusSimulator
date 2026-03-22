#include "Identity.h"

void Identity::initSpeed()
{
	int hasteAmount = getEffectPotency(EffectId::Haste);
	int speedRoll = RandomUtils::getInt(minSpeedBase, maxSpeedBase);
	currentSpeed = speedRoll + hasteAmount;
}

void Identity::useSkill(SkillId skillId, Dummy* dummy)
{
	switch (skillId)
	{
	case SkillId::Skill1:
		useSkill1(dummy);
		++skill1used;
		break;
	case SkillId::Skill2:
		useSkill2(dummy);
		++skill2used;
		break;
	case SkillId::Skill3:
		useSkill3(dummy);
		++skill3used;
		break;
	}
}

void Identity::useTopSkill(Dummy* dummy)
{
	useSkill(skills.topSkill, dummy);
	skills.removeTopSkill();
}

void Identity::useBottomSkill(Dummy* dummy)
{
	useSkill(skills.bottomSkill, dummy);
	skills.removeBottomSkill();
}

void Identity::useBottomSkillAsCounter(Dummy* dummy)
{
	useCounter(dummy);
	++counterUsed;
	skills.removeBottomSkill();
}

void Identity::reset()
{
	resetEffects();
}

void Identity::handleTurnStart()
{
	handleEffectTurnStart();
	initSpeed();
}

void Identity::handleTurnEnd()
{
	handleEffectTurnEnd();
}
