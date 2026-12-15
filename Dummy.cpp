#include "Dummy.h"
#include "Identity.h"

void Dummy::onEffectApplied(EffectId id, int potency, int count, Identity* owner)
{
	if (id != EffectId::Rupture || !attacker) return;

	potencyApplied[owner ? owner : attacker] += potency;
	if (!owner || owner == attacker) return;

	// Credit the effect owner once, even when an ally triggers it.
	countDelta[attacker] -= count;
	countDelta[owner] += count;
}

void Dummy::takeAttack(Identity* source)
{
	source->triggerEffectsOnAttack(this);
	triggerEffectsOnHit(source);
}

void Dummy::startRun(const std::vector<Identity*>& ids)
{
	countDelta.clear();
	potencyApplied.clear();
	for (auto* id : ids)
	{
		countDelta[id] = 0;
		potencyApplied[id] = 0;
	}
}

void Dummy::reset()
{
	resetEffects();
	attacker = nullptr;
}

void Dummy::startAttackRecord(Identity* id)
{
	attacker = id;
	beforeCount = getEffectCount(EffectId::Rupture);
}

void Dummy::stopAttackRecord(Identity* id)
{
	countDelta[id] += getEffectCount(EffectId::Rupture) - beforeCount;
	attacker = nullptr;
}
