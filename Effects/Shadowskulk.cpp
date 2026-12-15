#include "Shadowskulk.h"
#include "../UnitsBase/Unit.h"
#include <algorithm>

Shadowskulk::Shadowskulk()
{
	id = EffectId::Shadowskulk;
}

void Shadowskulk::gain(int amount)
{
	int added = std::min({ amount, 10 - gained, 20 - count });
	count += added;
	gained += added;
}

void Shadowskulk::onEffectReduced(EffectId effect, int amount)
{
	if (effect == EffectId::DeathriteVenom) gain(amount);
}

void Shadowskulk::combatEnd(Unit* source)
{
	gain(std::min(3, source->getEffectCount(EffectId::Poise)));
	gained = 0;
}

void Shadowskulk::spend()
{
	count -= 15;
}
