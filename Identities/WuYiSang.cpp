#include "WuYiSang.h"
#include "XiChunIshmael.h"

#include "../Effects/DimensionShredder.h"
#include "../Effects/Haste.h"
#include "../Effects/Rupture.h"
#include "../Effects/WuEffects.h"

WuYiSang::WuYiSang(int passiveFromTurn) : passiveFromTurn(passiveFromTurn)
{
	name = "Wu Yi Sang";
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void WuYiSang::setupTeam(const std::vector<Identity*>& ids)
{
	ishmael = nullptr;
	for (auto* id : ids)
	{
		ishmael = dynamic_cast<XiChunIshmael*>(id);
		if (ishmael) break;
	}
}

void WuYiSang::reset()
{
	Identity::reset();
	turn = 0;
	inflictEffect<Linebreaker>();
	linebreaker = static_cast<Linebreaker*>(effects.at(EffectId::Linebreaker).get());
}

void WuYiSang::handleTurnStart()
{
	if (++turn == passiveFromTurn) inflictEffect<RamblingMan>();
	Identity::handleTurnStart();
}

void WuYiSang::startAttack(Dummy* dummy)
{
	linebreaker->startAttack(currentSpeed >= dummy->currentSpeed + 2,
		!unopposed && getEffectCount(EffectId::StriderWu) > 0);
}

void WuYiSang::useSkill1(Dummy* dummy)
{
	startAttack(dummy);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 2, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
}

void WuYiSang::useSkill2(Dummy* dummy)
{
	inflictEffect<Haste>(2);
	startAttack(dummy);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 2);
	dummy->takeAttack(this);
	linebreaker->tremorBurst();

	if (dummy->getEffectCount(EffectId::DeathriteHaste)
		|| dummy->getEffectCount(EffectId::DeathriteFissure)
		|| dummy->getEffectCount(EffectId::DeathriteVenom))
		dummy->inflictEffect<Rupture>(3, 0);
}

void WuYiSang::useSkill3(Dummy* dummy)
{
	// Check before use. Exalted Command calls the base skill.
	bool enhanced = !unopposed && linebreaker->trySpend();
	inflictEffect<StriderWu>();

	if (!enhanced)
	{
		startAttack(dummy);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 2, 0);
		dummy->takeAttack(this);
		dummy->takeAttack(this);
		linebreaker->tremorBurst();
		return;
	}

	// Enhanced S3 cannot build Linebreaker.
	dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 2);
	dummy->takeAttack(this);
	dummy->takeAttack(this);

	if (ishmael) ishmael->assistWithCrimsonSpring(dummy, this);
}

void WuYiSang::useCounter(Dummy* dummy)
{
	inflictEffect<StriderWu>();
}

void WuYiSang::takeTurn(Dummy* dummy)
{
	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
