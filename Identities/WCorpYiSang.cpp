#include "WCorpYiSang.h"

#include "../Effects/Charge.h"
#include "../Effects/DimensionShredder.h"
#include "../Effects/Haste.h"
#include "../Effects/Rupture.h"

WCorpYiSang::WCorpYiSang(int passiveFromTurn) : passiveFromTurn(passiveFromTurn)
{
	name = "W Corp Yi Sang";
	affinities = { Sin::Sloth, Sin::Gluttony, Sin::Gloom };
	counterAffinity = Sin::Gloom;
	minSpeedBase = 3;
	maxSpeedBase = 7;
}

bool WCorpYiSang::planEgo()
{
	if (passiveFromTurn <= 0 || getTurn() < passiveFromTurn - 1) return false;
	if (getEffectCount(EffectId::RamblingMan)) return false;
	return spendResources({ { Sin::Sloth, 3 }, { Sin::Gluttony, 3 } });
}

void WCorpYiSang::handleTurnEnd()
{
	// Emptied Thought, before Charge decays.
	int haste = std::min(3, getEffectCount(EffectId::Charge) / 5);
	if (haste) inflictEffect<Haste>(haste);
	Identity::handleTurnEnd();
}

void WCorpYiSang::useSkill1(Dummy* dummy)
{
	inflictEffect<Charge>(2);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 2, 0);
	inflictEffect<Charge>(2);
}

void WCorpYiSang::useSkill2(Dummy* dummy)
{
	inflictEffect<Charge>(7);

	dummy->takeAttack(this); // Bind cannot slow the stationary dummy further.
	dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);
	if (getEffectCount(EffectId::Charge) >= 10)
		dummy->inflictEffect<Rupture>(3, 2);
}

void WCorpYiSang::useSkill3(Dummy* dummy)
{
	int charge = getEffectCount(EffectId::Charge);
	int spent = charge >= 15 ? 15 : charge >= 10 ? 10 : 0;
	if (spent) Charge::spend(this, spent);
	if (spent == 15) dummy->inflictEffect<Rupture>(0, 3);

	for (int i = 0; i < 2; ++i)
	{
		dummy->takeAttack(this);
		if (rollHeads())
			dummy->inflictEffect<Rupture>(1, 0);
	}

	dummy->takeAttack(this);
	if (spent) dummy->inflictEffect<Rupture>(3 * (spent / 5), 0);
	if (spent == 15) dummy->inflictEffect<DimensionalRift>(this, 2);
}

void WCorpYiSang::useCounter(Dummy* dummy)
{
	// Evade is not selected in this rotation.
}

void WCorpYiSang::takeTurn(Dummy* dummy)
{
	if (castingEgo)
	{
		useEgo(25);
		RamblingMan::cast(this, dummy);
		return;
	}

	int charge = getEffectCount(EffectId::Charge);
	auto priority = [charge](SkillId skill)
	{
		if (skill == SkillId::Skill3) return charge >= 15 ? 4 : 0;
		if (skill == SkillId::Skill2) return charge >= 3 ? 3 : 1;
		return 2;
	};

	if (priority(skills.bottomSkill) >= priority(skills.topSkill)) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
