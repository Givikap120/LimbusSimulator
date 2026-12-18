#include "MaoRyoshu.h"

#include "../Effects/Rupture.h"
#include "../Effects/DeathriteHaste.h"
#include "../Effects/StriderMao.h"
#include "../Effects/Haste.h"

MaoRyoshu::MaoRyoshu()
{
	name = "Mao Ryoshu";
	affinities = { Sin::Lust, Sin::Gluttony, Sin::Pride };
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void MaoRyoshu::useSkill1(Dummy* dummy)
{
	dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	if (currentSpeed >= 10) dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);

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

	if (!unopposed) dummy->inflictEffect<Rupture>(0, 2); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	dummy->inflictEffect<DeathriteHaste>(this);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);

	if (currentSpeed >= 10)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);
		dummy->inflictEffect<DeathriteHaste>(this);
	}
}

void MaoRyoshu::useCounter(Dummy* dummy)
{
	inflictEffect<StriderMao>();
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

void MaoRyoshu::takeTurn(Dummy* dummy)
{
	if (!getEffectCount(EffectId::StriderMao) && skills.bottomSkill != SkillId::Skill3
		&& !(skills.topSkill == SkillId::Skill3 && currentSpeed >= 10))
	{
		useBottomSkillAsCounter(dummy);
		return;
	}

	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
