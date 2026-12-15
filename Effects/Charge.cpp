#include "Charge.h"
#include "../UnitsBase/Unit.h"
#include <algorithm>

Charge::Charge(int count)
{
	id = EffectId::Charge;
	potency = 1;
	this->count = std::min(20, count);
}

void Charge::combine(Effect* other)
{
	count = std::min(20, count + other->getCount());
}

bool Charge::triggerOnTurnEnd(Unit* target)
{
	return consumeCount();
}

void Charge::spend(Unit* source, int amount)
{
	auto it = source->effects.find(EffectId::Charge);
	if (it == source->effects.end()) return;

	auto* charge = static_cast<Charge*>(it->second.get());
	charge->count -= amount;
	if (charge->count <= 0) source->effects.erase(it);
}
