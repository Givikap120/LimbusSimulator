#include "MaoRyoshu.h"

#include "Rupture.h"
#include "DeathriteHaste.h"
#include "StriderMao.h"
#include "Haste.h"

MaoRyoshu::MaoRyoshu()
{
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void MaoRyoshu::useSkill1(Dummy* dummy)
{
	dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	if (currentSpeed >= 10) dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);

}

void MaoRyoshu::useSkill2(Dummy* dummy)
{
	inflictEffect<Haste>(2);

	dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	if (currentSpeed >= 10) dummy->inflictEffect<Rupture>(0, 1);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
}

void MaoRyoshu::useSkill3(Dummy* dummy)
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

void MaoRyoshu::useCounter(Dummy* dummy)
{
	inflictEffect<StriderMao>();
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

void MaoRyoshu::takeTurn(Dummy* dummy)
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