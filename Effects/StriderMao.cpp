#include "StriderMao.h"

#include <algorithm>
#include "Haste.h"
#include "../UnitsBase/Unit.h"

StriderMao::StriderMao()
{
	id = EffectId::StriderMao;
	potency = 1;
	count = 3;
	nextTurn = false;
}

bool StriderMao::triggerOnTurnEnd(Unit* target)
{
	if (count > 0)
	{
		target->inflictEffect<Haste>(5);
	}

	return consumeCount();
}

void StriderMao::combine(Effect* other)
{
	auto* otherEffect = dynamic_cast<StriderMao*>(other);
	if (!otherEffect) return;

	count = std::min(3, count + otherEffect->getCount());
}
