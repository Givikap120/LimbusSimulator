#include "EgoEffects.h"
#include "Charge.h"
#include "Poise.h"
#include "Rupture.h"
#include "../UnitsBase/Identity.h"

EbonyStem::EbonyStem(Identity* owner, Dummy* enemy) : owner(owner), enemy(enemy)
{
	id = EffectId::EbonyStem;
	count = 1;
	nextTurn = true;
}

void EbonyStem::triggerAfterHit(Unit* source, Unit* target)
{
	if (owner->rollHeads()) ++pending;
}

void EbonyStem::triggerOnTurnStart(Unit* source)
{
	if (pending) enemy->inflictEffectFrom<Rupture>(owner, 0, pending);
	pending = 0;
}

Hollow::Hollow()
{
	id = EffectId::Hollow;
}

void Hollow::triggerOnTurnStart(Unit* source)
{
	count = std::min(5, count + 1);
	if (!blackWings) return;

	blackWings = std::min(12, blackWings + 1);
	if (blackWings >= 4) source->inflictEffect<Charge>(blackWings / 4);
}

void Hollow::cast(Identity* source, Dummy* target)
{
	source->inflictEffect<Poise>(0, 3);
	source->inflictEffect<Charge>(5);

	// Five Ashen Bullets cover the first coin and four reuses.
	while (count > 0)
	{
		--count;
		target->takeAttack(source);
		if (blackWings && ++spent == 3)
		{
			source->changeSP(5);
			spent = 0;
		}
	}
	target->takeAttack(source);
	blackWings = std::min(12, blackWings + 2);
}
