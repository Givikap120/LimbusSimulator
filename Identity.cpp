#include "Identity.h"

void Identity::initSpeed()
{
	int hasteAmount = getEffectPotency(EffectId::Haste);
	currentSpeed = RandomUtils::getInt(minSpeedBase, maxSpeedBase);
	currentSpeed += hasteAmount;
}

void Identity::useSkill(SkillId skillId, Dummy* dummy)
{
	switch (skillId)
	{
	case SkillId::SkillNone:
		break;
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
	usingCounter = true;
	useCounter(dummy);
	usingCounter = false;
	++counterUsed;
	skills.removeBottomSkill();
}

void Identity::reset()
{
	resetEffects();
	currentSpeed = 0;
	skills = SkillRotation();
	skill1used = skill2used = skill3used = counterUsed = 0;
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
