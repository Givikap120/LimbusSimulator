#include "DeathriteHaste.h"
#include "../UnitsBase/Unit.h"
#include "Rupture.h"

DeathriteHaste::DeathriteHaste(Identity* owner) : owner(owner)
{
	id = EffectId::DeathriteHaste;
	potency = 1;
	count = 3;
}

void DeathriteHaste::combine(Effect* other)
{
	// Transfer the remaining procs without replenishing them.
	owner = static_cast<DeathriteHaste*>(other)->owner;
}

bool DeathriteHaste::triggerBeforeHit(Unit* source, Unit* target)
{
	if (source->currentSpeed < 10 || source->usingCounter || !target->getEffectCount(EffectId::Rupture))
		return false;

	target->inflictEffectFrom<Rupture>(owner, 0, 1);
	return consumeCount();
}

DeathriteFissure::DeathriteFissure()
{
	id = EffectId::DeathriteFissure;
	potency = 1;
	count = 3;
}

bool DeathriteFissure::triggerBeforeHit(Unit* source, Unit* target)
{
	if (!target->getEffectCount(EffectId::Rupture)) return false;

	if (bindNextTurn >= 2) --count;
	else ++bindNextTurn;

	return consumeCount();
}

bool DeathriteFissure::triggerOnTurnEnd(Unit* target)
{
	bindNextTurn = 0;
	return false;
}
