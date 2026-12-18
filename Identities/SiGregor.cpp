#include "SiGregor.h"

#include "../Effects/Rupture.h"
#include "../Effects/Poise.h"
#include "../Effects/SerpentArm.h"
#include "../Effects/DeathriteVenom.h"

SiGregor::SiGregor()
{
	name = "Si Gregor";
	affinities = { Sin::Pride, Sin::Gluttony, Sin::Envy };
	minSpeedBase = 3;
	maxSpeedBase = 7;
}

void SiGregor::useSkill1(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	inflictEffect<Poise>(0, 2);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	if (criticalHit && getEffectCount(EffectId::SerpentArm))
		dummy->inflictEffect<Rupture>(0, 1);
}

void SiGregor::useSkill2(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	dummy->inflictEffect<Rupture>(0, 2); // clash win
	inflictEffect<Poise>(0, 2);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);

	for (int i = 0; i < 2; ++i)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 2, 0);
		dummy->inflictEffect<DeathriteVenom>();
		if (criticalHit) inflictEffect<SerpentArm>(1);
		if (i == 1 || !Poise::spendForReuse(this)) break;
	}
}

void SiGregor::useSkill3(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	inflictEffect<SerpentArm>(3);
	if (!unopposed && dummy->getEffectPotency(EffectId::Rupture) >= 5)
		inflictEffect<Poise>(5, 0);

	dummy->takeAttack(this);
	DeathriteVenom::reduce(dummy, 2);
	if (criticalHit)
	{
		DeathriteVenom::reduce(dummy, 3);
		dummy->inflictEffect<Rupture>(0, 2);
	}
	dummy->inflictEffect<DeathriteVenom>();
}

void SiGregor::useCounter(Dummy* dummy)
{
	// Si defense is a guard.
	inflictEffect<SerpentArm>(3, true);
}

void SiGregor::takeTurn(Dummy* dummy)
{
	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
