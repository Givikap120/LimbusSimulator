#include "MaoFaust.h"
#include "MaoOutis.h"

#include "../Effects/Rupture.h"
#include "../Effects/DeathriteHaste.h"
#include "../Effects/StriderMao.h"
#include "../Effects/Haste.h"
#include "../Effects/Poise.h"

MaoFaust::MaoFaust()
{
	name = "Mao Faust";
	minSpeedBase = 4;
	maxSpeedBase = 7;
}

void MaoFaust::setupTeam(const std::vector<Identity*>& ids)
{
	outis = nullptr;
	for (auto* id : ids)
	{
		outis = dynamic_cast<MaoOutis*>(id);
		if (outis) break;
	}
}

int MaoFaust::plannedClashes() const
{
	// Regular attack on turns 1-2, then Assist Defense plus a spare counter clash.
	if (turns < 2 || (outis && outis->plannedClashes())) return 1;
	return 2;
}

void MaoFaust::useSkill1(Dummy* dummy)
{
	if (!unopposed) dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	if (currentSpeed >= 10) dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);

}

void MaoFaust::useSkill2(Dummy* dummy)
{
	inflictEffect<Haste>(2);

	if (!unopposed) dummy->inflictEffect<Rupture>(0, 1); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
}

void MaoFaust::useSkill3(Dummy* dummy)
{
	useSkill3(dummy, false);
}

void MaoFaust::useSkill3(Dummy* dummy, bool enhanced)
{
	if (enhanced && currentSpeed >= 10)
		inflictEffect<Poise>(20, std::max(0, 4 - getEffectCount(EffectId::Poise)));

	inflictEffect<StriderMao>();

	if (!unopposed) dummy->inflictEffect<Rupture>(0, 2); // clash win

	dummy->takeAttackAndInflictEffect<Rupture>(this, 0, 1);
	if (enhanced) dummy->inflictEffect<DeathriteFissure>();
	dummy->inflictEffect<DeathriteHaste>(this);

	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);

	if (currentSpeed >= 10)
	{
		dummy->takeAttackAndInflictEffect<Rupture>(this, 3, 0);
		if (enhanced) dummy->inflictEffect<DeathriteFissure>();
		dummy->inflictEffect<DeathriteHaste>(this);
	}
}

void MaoFaust::useCounter(Dummy* dummy)
{
	inflictEffect<StriderMao>();
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
	dummy->takeAttackAndInflictEffect<Rupture>(this, 1, 0);
}

void MaoFaust::takeTurn(Dummy* dummy)
{
	if (turns >= 2)
	{
		// Assist Defense is granted at combat start even if the counter never fires.
		useBottomSkillAsCounter(dummy, 1);
		if (hasClash())
		{
			resolveClash();
			useSkill3(dummy, true);
		}
		return;
	}

	if (!outis && !getEffectCount(EffectId::StriderMao)
		&& skills.bottomSkill != SkillId::Skill3 && skills.topSkill != SkillId::Skill3)
		useBottomSkillAsCounter(dummy);
	else if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}

void MaoFaust::handleTurnEnd()
{
	++turns;
	// Assume 10+ Tianjiu Star's Blade at the end of turn 3 and later.
	if (turns >= 3) inflictEffect<Haste>(1);

	Identity::handleTurnEnd();
}

void MaoFaust::reset()
{
	turns = 0;
	Identity::reset();
}
