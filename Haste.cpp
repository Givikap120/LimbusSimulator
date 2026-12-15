#include "Haste.h"

#include <algorithm>

Haste::Haste(int potency)
{
	id = EffectId::Haste;
	this->potency = std::min(10, potency);
	nextTurn = true;
}

bool Haste::triggerOnTurnEnd(Unit* target)
{
	return true;
}

void Haste::combine(Effect* other)
{
	auto* otherEffect = dynamic_cast<Haste*>(other);
	if (!otherEffect) return;

	potency = std::min(10, potency + otherEffect->getPotency());
}
