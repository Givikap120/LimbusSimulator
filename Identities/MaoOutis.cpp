#include "MaoOutis.h"

#include "../Effects/Rupture.h"
#include "../Effects/DeathriteHaste.h"
#include "../Effects/StriderMao.h"
#include "../Effects/Haste.h"

MaoOutis::MaoOutis()
{
	name = "Mao Outis";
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
	dummy->inflictEffect<Rupture>(0, 1); // unopposed
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	inflictEffect<Haste>(1);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

void MaoOutis::useSkill3(Dummy* dummy)
{
	inflictEffect<StriderMao>();

	dummy->inflictEffect<Rupture>(0, 2); // unopposed
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->inflictEffect<DeathriteHaste>(this);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);

	if (currentSpeed >= 10)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
		dummy->inflictEffect<DeathriteHaste>(this);
	}
}

void MaoOutis::useCounter(Dummy* dummy)
{
	inflictEffect<StriderMao>();
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

int MaoOutis::plannedClashes() const
{
	// Only the counter clashes.
	return skills.bottomSkill == SkillId::Skill1 && skills.topSkill == SkillId::Skill1 ? 1 : 0;
}

void MaoOutis::takeTurn(Dummy* dummy)
{
	if (plannedClashes())
		useBottomSkillAsCounter(dummy);
	else if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
