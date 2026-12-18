#include "DimensionShredder.h"
#include "Charge.h"
#include "Rupture.h"
#include "../UnitsBase/Identity.h"

RamblingMan::RamblingMan()
{
	id = EffectId::RamblingMan;
	count = 1;
	nextTurn = true;
}

void RamblingMan::cast(Identity* source, Dummy* dummy)
{
	int charge = source->getEffectCount(EffectId::Charge);
	if (charge) Charge::spend(source, charge);

	dummy->takeAttack(source, 5);
	if (charge) dummy->inflictEffect<DimensionalRift>(source, 5);
	source->inflictEffect<RamblingMan>();
}

void RamblingMan::triggerOnTurnStart(Unit* source)
{
	hits = 0;
	// The dummy deals no damage.
	source->inflictEffect<Charge>(4);
}

void RamblingMan::triggerAfterHit(Unit* source, Unit* target)
{
	if (source->currentSpeed <= target->currentSpeed || hits >= 3) return;

	target->inflictEffect<Rupture>(0, 1);
	++hits;
}

DimensionalRift::DimensionalRift(Identity* owner, int amount)
{
	id = EffectId::DimensionalRift;
	potency = amount;
	count = 1;
	contributions[owner] = amount;
}

void DimensionalRift::combine(Effect* other)
{
	auto* rift = static_cast<DimensionalRift*>(other);
	potency += rift->potency;
	for (auto& [owner, amount] : rift->contributions)
		contributions[owner] += amount;
}

bool DimensionalRift::triggerOnTurnEnd(Unit* target)
{
	for (auto& [owner, amount] : contributions)
		target->inflictEffectFrom<Rupture>(owner, 0, amount);

	return true;
}
