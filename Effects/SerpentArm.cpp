#include "SerpentArm.h"
#include "Poise.h"
#include "../UnitsBase/Unit.h"
#include <algorithm>

SerpentArm::SerpentArm(int count, bool nextTurn)
{
	id = EffectId::SerpentArm;
	potency = 1;
	this->count = count;
	this->nextTurn = nextTurn;
}

void SerpentArm::onSkillUse(Unit* source, Unit* target)
{
	if (source->getEffectCount(EffectId::SerpentArm) && target->getEffectCount(EffectId::Rupture))
		source->inflictEffect<Poise>(5, 0);
}

void SerpentArm::combine(Effect* other)
{
	count = std::min(3, count + other->getCount());
}

bool SerpentArm::triggerOnTurnEnd(Unit* target)
{
	target->inflictEffect<Poise>(3, 2, true);
	return consumeCount();
}
