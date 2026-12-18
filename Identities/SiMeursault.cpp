#include "SiMeursault.h"
#include "../Effects/EgoEffects.h"

#include "SiGregor.h"
#include "SiRodion.h"
#include "../Effects/DeathriteVenom.h"
#include "../Effects/Poise.h"
#include "../Effects/Rupture.h"
#include "../Effects/SerpentArm.h"
#include "../Effects/Shadowskulk.h"

SiMeursault::SiMeursault(bool useHollow) : useHollow(useHollow)
{
	name = "Si Meursault";
	affinities = { Sin::Envy, Sin::Gluttony, Sin::Pride };
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void SiMeursault::setupTeam(const std::vector<Identity*>& ids)
{
	siAllies.clear();
	for (auto* ally : ids)
	{
		if (dynamic_cast<SiRodion*>(ally) || dynamic_cast<SiGregor*>(ally))
			siAllies.push_back(ally);
		if (siAllies.size() == 2) break;
	}
}

void SiMeursault::useSkill1(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	inflictEffect<Poise>(0, 2);
	for (auto* ally : siAllies) ally->inflictEffect<Poise>(0, 2);

	dummy->inflictEffect<Rupture>(0, 1); // clash win
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	if (criticalHit) DeathriteVenom::reduce(dummy, 1);
}

void SiMeursault::useSkill2(Dummy* dummy)
{
	SerpentArm::onSkillUse(this, dummy);
	inflictEffect<Poise>(0, 3);
	dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 2, 0);

	for (int i = 0; i < 2; ++i)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
		dummy->inflictEffect<DeathriteVenom>();
		inflictEffect<SerpentArm>(1);
		if (criticalHit) DeathriteVenom::reduce(dummy, 1);
		if (i == 1 || !Poise::spendForReuse(this)) break;
	}
}

void SiMeursault::useSkill3(Dummy* dummy)
{
	bool enhanced = !unopposed && getEffectCount(EffectId::Shadowskulk) >= 15;
	SerpentArm::onSkillUse(this, dummy);
	inflictEffect<Poise>(0, 3);
	inflictEffect<SerpentArm>(3);
	if (!unopposed) dummy->inflictEffect<Rupture>(0, 1);

	if (enhanced)
	{
		useMortalFlurry(dummy);
		return;
	}

	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	inflictEffect<Poise>(2, 0);
	dummy->takeAttack(this);
	inflictEffect<Poise>(2, 0);

	dummy->takeAttack(this);
	if (criticalHit) DeathriteVenom::reduce(dummy, 1);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	DeathriteVenom::reduce(dummy, 1);
	dummy->inflictEffect<DeathriteVenom>();
	if (criticalHit) DeathriteVenom::reduce(dummy, 1);
}

void SiMeursault::useMortalFlurry(Dummy* dummy)
{
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 2);
	inflictEffect<Poise>(2, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 4, 0);

	dummy->takeAttack(this);
	DeathriteVenom::reduce(dummy, 1);
	dummy->inflictEffect<DeathriteVenom>();
	if (criticalHit) DeathriteVenom::reduce(dummy, 1);

	for (int i = 0; i < 2; ++i)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
		if (criticalHit) DeathriteVenom::reduce(dummy, 1);
	}

	static_cast<Shadowskulk*>(effects.at(EffectId::Shadowskulk).get())->spend();
}

void SiMeursault::useCounter(Dummy* dummy)
{
	inflictEffect<SerpentArm>(3, true);
	inflictEffect<Poise>(4, 2);
}

bool SiMeursault::planEgo()
{
	return useHollow && getEffectCount(EffectId::Hollow) == 5;
}

void SiMeursault::takeTurn(Dummy* dummy)
{
	if (castingEgo)
	{
		useEgo(20);
		static_cast<Hollow*>(effects.at(EffectId::Hollow).get())->cast(this, dummy);
		return;
	}

	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}

void SiMeursault::handleTurnEnd()
{
	// Combat End precedes the normal turn-end Poise loss.
	static_cast<Shadowskulk*>(effects.at(EffectId::Shadowskulk).get())->combatEnd(this);
	Identity::handleTurnEnd();
}

void SiMeursault::reset()
{
	Identity::reset();
	inflictEffect<Shadowskulk>();
	if (useHollow) inflictEffect<Hollow>();
}
