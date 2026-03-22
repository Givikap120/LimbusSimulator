#include "MaoOutis.h"

#include "Rupture.h"
#include "DeathriteHaste.h"
#include "StriderMao.h"
#include "Haste.h"

MaoOutis::MaoOutis()
{
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void MaoOutis::useSkill1(Dummy* dummy)
{
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	if (currentSpeed >= 10) dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);

}

void MaoOutis::useSkill2(Dummy* dummy)
{
	inflictEffect<Haste>(1);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	dummy->inflictEffect<Rupture>(0, 1); // unopposed
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

void MaoOutis::useSkill3(Dummy* dummy)
{
	inflictEffect<StriderMao>();

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->inflictEffect<Rupture>(0, 2); // unopposed
	dummy->inflictEffect<DeathriteHaste>();

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);

	if (currentSpeed >= 10)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
		dummy->inflictEffect<DeathriteHaste>();
	}
}

void MaoOutis::useCounter(Dummy* dummy)
{
	inflictEffect<StriderMao>();
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

void MaoOutis::takeTurn(Dummy* dummy)
{
	if (getEffectCount(EffectId::StriderMao) <= 1)
	{
		if (skills.bottomSkill == SkillId::Skill3)
		{
			if (currentSpeed >= 10) useBottomSkill(dummy);
			else useBottomSkillAsCounter(dummy);
		}
		else useBottomSkillAsCounter(dummy);
	}

	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}