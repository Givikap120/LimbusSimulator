#include "Identity.h"

void Identity::beginTurn(int number, Resources& pool)
{
	turn = number;
	resources = &pool;
	handleTurnStart();
	castingEgo = planEgo();
}

bool Identity::spendResources(const Resources& cost)
{
	for (auto [sin, amount] : cost)
		if ((*resources)[sin] < amount) return false;

	for (auto [sin, amount] : cost)
		(*resources)[sin] -= amount;
	return true;
}

void Identity::useEgo(int spCost)
{
	changeSP(-spCost);
	resolveClash();
	skills.removeBottomSkill();
}

void Identity::changeSP(int amount)
{
	sp = std::clamp(sp + amount, -45, 45);
}

bool Identity::rollHeads() const
{
	return RandomUtils::getInt(1, 100) <= 50 + sp;
}

void Identity::resolveClash()
{
	unopposed = !hasClash();
	if (unopposed) return;

	// Each assigned clash is won in one exchange, before attack coins roll.
	--remainingClashes;
	changeSP(10);
}

void Identity::initSpeed()
{
	int hasteAmount = getEffectPotency(EffectId::Haste);
	currentSpeed = RandomUtils::getInt(minSpeedBase, maxSpeedBase);
	currentSpeed += hasteAmount;
}

void Identity::useSkill(SkillId skillId, Dummy* dummy)
{
	if (skillId == SkillId::SkillNone) return;
	resolveClash();
	++(*resources)[affinities[static_cast<int>(skillId) - 1]];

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

void Identity::useBottomSkillAsCounter(Dummy* dummy, int reservedClashes)
{
	// A counter still occupies the card when no attack targets it.
	if (remainingClashes > reservedClashes)
	{
		usingCounter = true;
		resolveClash();
		++(*resources)[counterAffinity];
		useCounter(dummy);
		usingCounter = false;
		++counterUsed;
	}
	skills.removeBottomSkill();
}

void Identity::reset()
{
	resetEffects();
	turn = 0;
	castingEgo = false;
	sp = 0;
	unopposed = false;
	remainingClashes = 0;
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
