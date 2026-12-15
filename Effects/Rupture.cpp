#include "Rupture.h"
#include <algorithm>

Rupture::Rupture(int potency, int count)
{
	id = EffectId::Rupture;
	this->count = count;
	this->potency = potency;
}

void Rupture::onFirstApplication()
{
	potency = std::max(potency, 1);
	count = std::max(count, 1);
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
