#include "HeishouEffects.h"
#include "../Identities/MaoOutis.h"
#include "../Identities/SiGregor.h"
#include "../Identities/SiRodion.h"
#include "Rupture.h"
#include "Poise.h"

UnrelentingStorm::UnrelentingStorm()
{
	id = EffectId::UnrelentingStorm;
	count = 1;
}

void UnrelentingStorm::combine(Effect* other)
{
	count = std::min(2, count + other->getCount());
}

HeishouBolus::HeishouBolus(Heishou* ally)
{
	id = EffectId::HeishouBolus;
	outis = dynamic_cast<MaoOutis*>(ally) != nullptr;
	gregor = dynamic_cast<SiGregor*>(ally) != nullptr;
	rodion = dynamic_cast<SiRodion*>(ally) != nullptr;
}

void HeishouBolus::combine(Effect* other)
{
	auto* bonus = static_cast<HeishouBolus*>(other);
	outis |= bonus->outis;
	gregor |= bonus->gregor;
	rodion |= bonus->rodion;
}

void HeishouBolus::afterHit(Unit* source, Unit* target, bool unopposed, bool triggered)
{
	if (outis && unopposed && !countUsed)
	{
		target->inflictEffect<Rupture>(0, 1);
		countUsed = true;
	}

	if (gregor && triggered && !poiseUsed)
	{
		source->inflictEffect<Poise>(0, 1);
		poiseUsed = true;
	}

	if (rodion && source->criticalHit && crits < 3)
	{
		target->inflictEffect<Rupture>(1, 0);
		++crits;
	}
}

bool HeishouBolus::triggerOnTurnEnd(Unit* target)
{
	countUsed = poiseUsed = false;
	crits = 0;
	return false;
}
