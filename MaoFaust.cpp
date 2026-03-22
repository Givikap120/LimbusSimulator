#include "MaoFaust.h"

#include "Rupture.h"
#include "DeathriteHaste.h"
#include "StriderMao.h"
#include "Haste.h"

MaoFaust::MaoFaust()
{
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void MaoFaust::useSkill1(Dummy* dummy)
{
	dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	if (currentSpeed >= 10) dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);

}

void MaoFaust::useSkill2(Dummy* dummy)
{
	inflictEffect<Haste>(2);

	dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
}

void MaoFaust::useSkill3(Dummy* dummy)
{
	inflictEffect<StriderMao>();

	dummy->inflictEffect<Rupture>(0, 2); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	dummy->inflictEffect<DeathriteHaste>();

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);

	if (currentSpeed >= 10)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);
		dummy->inflictEffect<DeathriteHaste>();
	}
}

void MaoFaust::useCounter(Dummy* dummy)
{
	bool hasEnoughDeathriteHaste = dummy->getEffectCount(EffectId::DeathriteHaste) >= 2;
	bool hasStriderMao = getEffectCount(EffectId::StriderMao) > 0;
	bool canUsePassive = turns >= 2;

	// Determine if should be unopposed or not
	if (hasEnoughDeathriteHaste || (!hasStriderMao && !canUsePassive))
	{
		inflictEffect<StriderMao>();
		dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	}

	if (canUsePassive) useSkill3(dummy);
}

void MaoFaust::takeTurn(Dummy* dummy)
{
	if (skills.bottomSkill == SkillId::Skill3)
	{
		if (currentSpeed >= 10) useBottomSkill(dummy);
		else useBottomSkillAsCounter(dummy);
	}

	else useBottomSkillAsCounter(dummy);

	++turns;
}

void MaoFaust::reset()
{
	turns = 0;
	Identity::reset();
}
