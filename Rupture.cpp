#include "Rupture.h"

Rupture::Rupture(int potency, int count)
{
	id = EffectId::Rupture;
	this->count = count;
	this->potency = potency;
}

bool Rupture::triggerOnHit(Unit* source, Unit* target)
{
	return consumeCount();
}

void Rupture::combine(Effect* other)
{
	auto* otherEffect = dynamic_cast<Rupture*>(other);
	if (!otherEffect) return;

	potency += otherEffect->getPotency();
	count += otherEffect->getCount();
}
