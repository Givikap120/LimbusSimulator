#include "Poise.h"
#include "../UnitsBase/Unit.h"
#include "../RandomUtils.h"

Poise::Poise(int potency, int count, bool nextTurn)
{
	id = EffectId::Poise;
	this->potency = potency;
	this->count = count;
	this->nextTurn = nextTurn;
}

void Poise::onFirstApplication()
{
	potency = std::max(1, potency);
	count = std::max(1, count);
}

void Poise::combine(Effect* other)
{
	potency = std::min(99, potency + other->getPotency());
	count = std::min(99, count + other->getCount());
}

bool Poise::triggerOnAttack(Unit* source, Unit* target)
{
	source->criticalHit = RandomUtils::getInt(1, 100) <= 5 * potency;
	return source->criticalHit && consumeCount();
}

bool Poise::triggerOnTurnEnd(Unit* target)
{
	return consumeCount();
}

bool Poise::spendForReuse(Unit* source)
{
	if (source->getEffectPotency(EffectId::Poise) < 30) return false;

	auto* poise = static_cast<Poise*>(source->effects.at(EffectId::Poise).get());
	poise->potency -= 10;
	return true;
}
