#include "WuEffects.h"
#include "Haste.h"
#include "../UnitsBase/Unit.h"

StriderWu::StriderWu()
{
	id = EffectId::StriderWu;
	count = 3;
}

void StriderWu::combine(Effect* other)
{
	count = 3;
}

bool StriderWu::triggerOnTurnEnd(Unit* target)
{
	target->inflictEffect<Haste>(2);
	return consumeCount();
}

Linebreaker::Linebreaker()
{
	id = EffectId::Linebreaker;
}

void Linebreaker::triggerOnTurnStart(Unit* target)
{
	gains = 0;
}

void Linebreaker::gain()
{
	if (count >= 5 || gains >= 3) return;
	++count;
	++gains;
}

bool Linebreaker::trySpend()
{
	if (count < 5) return false;
	count = 0;
	return true;
}

void Linebreaker::startAttack(bool faster, bool wonWithStrider)
{
	if (faster) gain();
	if (wonWithStrider) gain();
}

void Linebreaker::tremorBurst()
{
	if (++bursts == 2)
	{
		bursts = 0;
		gain();
	}
}
