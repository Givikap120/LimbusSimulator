#include "Haste.h"

#include <algorithm>

Haste::Haste(int potency)
{
	id = EffectId::Haste;
	this->potency = potency;
	nextTurn = true;
}

bool Haste::triggerOnTurnEnd(Unit* target)
{
	if (nextTurn)
	{
		nextTurn = false;
		return false;
	}

	return true;
}

void Haste::combine(Effect* other)
{
	auto* otherEffect = dynamic_cast<Haste*>(other);
	if (!otherEffect) return;

	potency = std::max(potency, otherEffect->getPotency());
}
