#include "MaoOutis.h"
#include "../Effects/EgoEffects.h"

#include "../Effects/Rupture.h"
#include "../Effects/DeathriteHaste.h"
#include "../Effects/StriderMao.h"
#include "../Effects/Haste.h"

MaoOutis::MaoOutis(bool useEbonyStem) : useEbonyStem(useEbonyStem)
{
	name = "Mao Outis";
	affinities = { Sin::Sloth, Sin::Gluttony, Sin::Gloom };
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
	if (unopposed) dummy->inflictEffect<Rupture>(0, 1);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	inflictEffect<Haste>(1);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

void MaoOutis::useSkill3(Dummy* dummy)
{
	inflictEffect<StriderMao>();

	if (unopposed) dummy->inflictEffect<Rupture>(0, 2);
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

bool MaoOutis::planEgo()
{
	if (!useEbonyStem || getTurn() < 5 || getEffectCount(EffectId::EbonyStem)) return false;
	return spendResources({ { Sin::Lust, 2 }, { Sin::Gluttony, 3 }, { Sin::Gloom, 1 }, { Sin::Pride, 4 } });
}

bool MaoOutis::usesCounter() const
{
	return skills.bottomSkill == SkillId::Skill1 && skills.topSkill == SkillId::Skill1;
}

int MaoOutis::plannedClashes() const
{
	return getSP() < 45 || (!castingEgo && usesCounter()) ? 1 : 0;
}

void MaoOutis::takeTurn(Dummy* dummy)
{
	if (castingEgo)
	{
		useEgo(20);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 2, 0);
		inflictEffect<EbonyStem>(this, dummy);
		return;
	}

	if (usesCounter())
		useBottomSkillAsCounter(dummy);
	else if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
