#include "DeathriteVenom.h"
#include "../UnitsBase/Unit.h"

DeathriteVenom::DeathriteVenom()
{
	id = EffectId::DeathriteVenom;
	count = 5;
	potency = 1;
}

void DeathriteVenom::reduce(Unit* target, int amount)
{
	auto it = target->effects.find(EffectId::DeathriteVenom);
	if (it == target->effects.end()) return;

	auto* venom = static_cast<DeathriteVenom*>(it->second.get());
	if (amount > venom->count) amount = venom->count;
	target->notifyEffectReduced(EffectId::DeathriteVenom, amount);
	venom->count -= amount;
	if (venom->count <= 0) target->effects.erase(it);
}

bool DeathriteVenom::triggerBeforeHit(Unit* source, Unit* target)
{
	if (!source->criticalHit || !target->getEffectCount(EffectId::Rupture)) return false;

	target->notifyEffectReduced(id, 1);
	return consumeCount();
}
