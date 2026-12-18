#include <algorithm>
#include "XiChunIshmael.h"
#include "WuYiSang.h"

#include "../Effects/Poise.h"
#include "../Effects/Rupture.h"

XiChunIshmael::XiChunIshmael(bool hasTearsOfTheTarnishedBloodEgo, double probabilityOfHigherOffenceLevel)
	: hasTearsOfTheTarnishedBloodEgo(hasTearsOfTheTarnishedBloodEgo),
	probabilityOfHigherOffenceLevel(probabilityOfHigherOffenceLevel)
{
	name = "Xi Chun Ishmael";
	affinities = { Sin::Gloom, Sin::Gluttony, Sin::Envy };
	counterAffinity = Sin::Gloom;
	minSpeedBase = 3;
	maxSpeedBase = 7;
}

void XiChunIshmael::onEncounterStart(const std::vector<Identity*>& ids)
{
	if (!hasTearsOfTheTarnishedBloodEgo) return;

	// Crying Tears: break ties randomly among the lowest-SP allies.
	auto allies = ids;
	RandomUtils::shuffleVector(allies);
	std::stable_sort(allies.begin(), allies.end(), [](Identity* a, Identity* b) {
		return a->getSP() < b->getSP();
	});

	for (size_t i = 0; i < 3 && i < allies.size(); ++i)
		allies[i]->changeSP(15);
}

void XiChunIshmael::setupTeam(const std::vector<Identity*>& ids)
{
	hasWuYiSang = std::any_of(ids.begin(), ids.end(), [](Identity* id) {
		return dynamic_cast<WuYiSang*>(id) != nullptr;
	});
}

void XiChunIshmael::handleTurnStart()
{
	resolveUses = 0;
	loyaltyUses = 0;
	assisted = false;
	Identity::handleTurnStart();
}

void XiChunIshmael::assistWithCrimsonSpring(Dummy* dummy, Identity* caller)
{
	if (assisted) return;
	assisted = true;
	dummy->stopAttackRecord(caller);
	dummy->startAttackRecord(this);

	assisting = true;
	if (hasTearsOfTheTarnishedBloodEgo) inflictEffect<Poise>(2, 2);
	useSkill3(dummy);
	assisting = false;

	dummy->stopAttackRecord(this);
	dummy->startAttackRecord(caller);
}

void XiChunIshmael::inflictRupture(Dummy* dummy, int potency, int count)
{
	// Rupture-breathing Resolve: assume 5 Gluttony owned.
	if (!assisting && hasHigherOffenceLevel && resolveUses < 2)
	{
		if (potency > 0) ++potency;
		else ++count;
		++resolveUses;
	}

	dummy->inflictEffect<Rupture>(potency, count);

	if (hasWuYiSang && loyaltyUses < 2)
	{
		inflictEffect<Poise>(3, 0);
		++loyaltyUses;
	}
}

void XiChunIshmael::useSkill1(Dummy* dummy)
{
	inflictEffect<Poise>(3, 2); // clash win

	dummy->takeAttack(this);
	inflictRupture(dummy, 0, 1);
	dummy->takeAttack(this);
	inflictRupture(dummy, 2, 0);
}

void XiChunIshmael::useSkill2(Dummy* dummy)
{
	for (int i = 0; i < 2; ++i)
	{
		dummy->takeAttack(this);
		inflictRupture(dummy, 0, 1);
	}

	dummy->takeAttack(this);
	int potency = std::min(5, dummy->getEffectPotency(EffectId::Rupture));
	int count = std::min(3, dummy->getEffectCount(EffectId::Rupture));
	if (potency) inflictEffect<Poise>(potency, 0);
	if (count && rollHeads()) inflictEffect<Poise>(0, count);

	dummy->takeAttack(this);
}

void XiChunIshmael::useSkill3(Dummy* dummy)
{
	if (!assisting) inflictEffect<Poise>(4, 0); // clash win

	dummy->takeAttack(this);
	inflictRupture(dummy, 5, 0);
	if (criticalHit)
	{
		inflictRupture(dummy, 0, 1);
		inflictEffect<Poise>(2, 1);
	}
}

void XiChunIshmael::useCounter(Dummy* dummy)
{
	// Successful evade, no backups in this scenario.
	inflictEffect<Poise>(0, 1);
	inflictEffect<Poise>(2, 0);
}

void XiChunIshmael::takeTurn(Dummy* dummy)
{
	hasHigherOffenceLevel = RandomUtils::getDouble(0.0, 1.0) < probabilityOfHigherOffenceLevel;
	if (hasTearsOfTheTarnishedBloodEgo) inflictEffect<Poise>(2, 2);

	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
