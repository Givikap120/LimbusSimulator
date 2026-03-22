#include "StriderMao.h"

#include "Haste.h"
#include "Unit.h"

StriderMao::StriderMao()
{
	id = EffectId::StriderMao;
	potency = 1;
	count = 3;
	nextTurn = true;
}

bool StriderMao::triggerOnTurnEnd(Unit* target)
{
	if (nextTurn)
	{
		nextTurn = false;
		return false;
	}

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

	count = std::max(potency, otherEffect->getCount());
}
