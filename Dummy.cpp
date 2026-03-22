#include "Dummy.h"
#include "Identity.h"

void Dummy::takeAttack(Identity* source)
{
	source->triggerEffectsOnAttack(this);
	triggerEffectsOnHit(source);
}

void Dummy::reset()
{
	resetEffects();
}

void Dummy::startAttackRecord(Identity* id)
{
	beforeAttackRuptureCount = getEffectCount(EffectId::Rupture);
}

void Dummy::stopAttackRecord(Identity* id)
{
	int ruptureDelta = getEffectCount(EffectId::Rupture) - beforeAttackRuptureCount;

	turnRuptureCount += ruptureDelta;
	turnRuptureCountById[id] += ruptureDelta;
}
