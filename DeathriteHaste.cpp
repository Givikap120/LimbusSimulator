#include "DeathriteHaste.h"

#include <algorithm>
#include "Identity.h"
#include "Rupture.h"

DeathriteHaste::DeathriteHaste()
{
	id = EffectId::DeathriteHaste;
	potency = 1;
	count = 3;
}

bool DeathriteHaste::triggerOnHit(Unit* source, Unit* target)
{
	if (source->currentSpeed >= 10)
	{
		target->inflictEffect<Rupture>(0, 1);
		return consumeCount();
	}

	return false;
}

void DeathriteHaste::combine(Effect* other)
{
	auto* otherEffect = dynamic_cast<DeathriteHaste*>(other);
	if (!otherEffect) return;

	count = std::max(count, otherEffect->getCount());
}
