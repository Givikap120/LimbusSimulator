#include "Swig.h"
#include "Haste.h"
#include "Poise.h"
#include "../UnitsBase/Unit.h"
#include <algorithm>

Swig::Swig()
{
	id = EffectId::Swig;
}

void Swig::gain(Unit* source, int amount)
{
	if (count == 12) return;
	count = std::min(12, count + amount);
	source->inflictEffect<Poise>(0, 1);
}

void Swig::triggerOnTurnStart(Unit* source)
{
	if (count >= 8 && !haze)
	{
		count -= 8;
		haze = true;
	}
}

void Swig::combatEnd(Unit* source)
{
	if (count >= 2) source->inflictEffect<Poise>(0, std::min(4, count / 2));
}

bool Swig::triggerOnTurnEnd(Unit* source)
{
	if (count >= 2) source->inflictEffect<Haste>(std::min(3, count / 2));
	return false;
}

void Swig::finishEnhancedSkill(Unit* source)
{
	haze = false;
	if (ripples)
	{
		ripples = false;
		return;
	}

	source->effects.erase(EffectId::Haste);
	if (!gainedRipples)
	{
		ripples = true;
		gainedRipples = true;
	}
}
