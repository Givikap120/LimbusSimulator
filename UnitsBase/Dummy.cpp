#include "Dummy.h"
#include "../Effects/Rupture.h"
#include "Identity.h"

void Dummy::onEffectApplied(EffectId id, int potency, int count, Identity* owner)
{
	if (id != EffectId::Rupture) return;
	if (!attacker)
	{
		// Delayed applications occur outside the attack record.
		if (owner)
		{
			countDelta[owner] += count;
			potencyApplied[owner] += potency;
		}
		return;
	}

	potencyApplied[owner ? owner : attacker] += potency;
	if (!owner || owner == attacker) return;

	// Credit the effect owner once, even when an ally triggers it.
	countDelta[attacker] -= count;
	countDelta[owner] += count;
}

void Dummy::notifyEffectReduced(EffectId effect, int amount)
{
	for (auto* ally : team)
		for (auto& [id, status] : ally->effects)
			status->onEffectReduced(effect, amount);
}

void Dummy::takeAttack(Identity* source, int extraCountLoss)
{
	source->triggerEffectsOnAttack(this);
	// Only a stack already present when the coin lands can proc.
	int count = getEffectCount(EffectId::Rupture);
	if (count > 0) ++ruptureProcs[source];

	triggerEffectsOnHit(source);
	if (extraCountLoss) Rupture::reduce(this, extraCountLoss);

	// Check before the same coin can start a new stack.
	if (count > 0 && getEffectCount(EffectId::Rupture) == 0) ++ruptureBreaks;

	for (auto& [id, effect] : source->effects)
		effect->triggerAfterHit(source, this);
}

void Dummy::startRun(const std::vector<Identity*>& ids)
{
	team = ids;
	countDelta.clear();
	potencyApplied.clear();
	ruptureProcs.clear();
	for (auto* id : ids)
	{
		countDelta[id] = 0;
		potencyApplied[id] = 0;
		ruptureProcs[id] = 0;
	}
}

void Dummy::reset()
{
	resetEffects();
	ruptureBreaks = 0;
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
