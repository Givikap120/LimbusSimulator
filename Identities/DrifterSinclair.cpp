#include "DrifterSinclair.h"

#include "../Effects/Haste.h"
#include "../Effects/Poise.h"
#include "../Effects/Rupture.h"
#include "../Effects/Swig.h"

DrifterSinclair::DrifterSinclair()
{
	name = "Drifter Sinclair";
	affinities = { Sin::Lust, Sin::Gluttony, Sin::Pride };
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void DrifterSinclair::discard(SkillId skill)
{
	switch (skill)
	{
	case SkillId::Skill1:
		inflictEffect<Poise>(2, 0);
		swig->gain(this, 3);
		break;
	case SkillId::Skill2:
		swig->gain(this, 4);
		inflictEffect<Haste>(1);
		break;
	case SkillId::Skill3:
		swig->gain(this, 6);
		break;
	default:
		break;
	}
}

void DrifterSinclair::useSkill1(Dummy* dummy)
{
	inflictEffect<Poise>(0, 1);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 2);
	dummy->takeAttack(this);
	inflictEffect<Poise>(2, 0);
}

void DrifterSinclair::useSkill2(Dummy* dummy)
{
	inflictEffect<Poise>(2, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 2);
	dummy->takeAttack(this);
	inflictEffect<Poise>(2, 0);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	if (swig->getCount() >= 4)
		dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
}

void DrifterSinclair::useSkill3(Dummy* dummy)
{
	if (!swig->hasHaze())
	{
		inflictEffect<Poise>(3, 0);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 2);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
		dummy->takeAttack(this);
		inflictEffect<Poise>(2, 0);
		return;
	}

	if (swig->hasRipples())
	{
		// Plastered Sleep, Unrestrained Ripples
		inflictEffect<Poise>(6, 0);
		inflictEffect<Haste>(2);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 4);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 5, 0);
		dummy->takeAttack(this);
	}
	else
	{
		// Ultimate True Decapitation Deathblow
		inflictEffect<Poise>(4, 0);
		dummy->takeAttackAndInflictEffect<Rupture>(this, 5, 3);
	}

	swig->finishEnhancedSkill(this);
}

void DrifterSinclair::useCounter(Dummy* dummy)
{
	// Successful evade
	discard(skills.topSkill);
	skills.removeTopSkill();
	inflictEffect<Haste>(1);
}

void DrifterSinclair::takeTurn(Dummy* dummy)
{
	bool bottom = skills.bottomSkill >= skills.topSkill;
	SkillId selected = bottom ? skills.bottomSkill : skills.topSkill;

	// Only the regular attacks discard the other visible card.
	if (selected != SkillId::Skill3 || !swig->hasHaze())
	{
		discard(bottom ? skills.topSkill : skills.bottomSkill);
		if (bottom) skills.removeTopSkill();
		else skills.removeBottomSkill();
		useBottomSkill(dummy);
	}
	else if (bottom) useBottomSkill(dummy);
	else useTopSkill(dummy);
}

void DrifterSinclair::handleTurnEnd()
{
	swig->combatEnd(this);
	Identity::handleTurnEnd();
}

void DrifterSinclair::reset()
{
	Identity::reset();
	inflictEffect<Swig>();
	swig = static_cast<Swig*>(effects.at(EffectId::Swig).get());
}
