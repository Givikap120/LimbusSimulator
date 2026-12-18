#include "SiRodion.h"

#include "../Effects/Rupture.h"
#include "../Effects/Poise.h"
#include "../Effects/SerpentArm.h"
#include "../Effects/DeathriteVenom.h"

SiRodion::SiRodion()
{
	name = "Si Rodion";
	affinities = { Sin::Envy, Sin::Gluttony, Sin::Gloom };
	minSpeedBase = 3;
	maxSpeedBase = 7;
}

void SiRodion::useSkill1(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	inflictEffect<Poise>(0, 2);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	if (criticalHit && getEffectCount(EffectId::SerpentArm))
		dummy->inflictEffect<Rupture>(2, 0);
}

void SiRodion::useSkill2(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	dummy->inflictEffect<Rupture>(0, 2); // clash win
	inflictEffect<Poise>(0, 2);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);

	for (int i = 0; i < 2; ++i)
	{
		dummy->takeAttack(this);
		dummy->inflictEffect<DeathriteVenom>();
		if (criticalHit) inflictEffect<SerpentArm>(1);
		if (i == 1 || !Poise::spendForReuse(this)) break;
	}
}

void SiRodion::useSkill3(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	inflictEffect<SerpentArm>(3);
	if (!unopposed) dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttack(this);
	inflictEffect<Poise>(0, 2);
	dummy->takeAttack(this);
	inflictEffect<Poise>(2, 0);

	for (int i = 0; i < 3; ++i)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
		if (!criticalHit) break;
		DeathriteVenom::reduce(dummy, 1);
	}
}

void SiRodion::useCounter(Dummy* dummy)
{
	// Si defense is a guard.
	inflictEffect<SerpentArm>(3, true);
}

void SiRodion::takeTurn(Dummy* dummy)
{
	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
