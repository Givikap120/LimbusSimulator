#include "LordHongLu.h"

#include "../UnitsBase/Heishou.h"
#include "../Effects/HeishouEffects.h"
#include "../Effects/Poise.h"
#include "../Effects/Rupture.h"

LordHongLu::LordHongLu()
{
	name = "Lord Hong Lu";
	affinities = { Sin::Gloom, Sin::Gluttony, Sin::Pride };
	minSpeedBase = 4;
	maxSpeedBase = 8;
}

void LordHongLu::setupTeam(const std::vector<Identity*>& ids)
{
	pack.clear();
	for (auto* id : ids)
	{
		if (auto* ally = dynamic_cast<Heishou*>(id))
			pack.push_back(ally);
	}

	// Leash-holder of All Heishou
	int stacks = static_cast<int>(pack.size());
	affinities = { Sin::Gloom, Sin::Gluttony, Sin::Pride };
	minSpeedBase = 4 + std::min(2, stacks / 2);
	maxSpeedBase = 8 + std::min(5, stacks);
}

Heishou* LordHongLu::selectAlly() const
{
	Heishou* selected = nullptr;
	for (auto* ally : pack)
	{
		if (!selected || ally->getEffectCount(EffectId::UnrelentingStorm)
			< selected->getEffectCount(EffectId::UnrelentingStorm))
			selected = ally;
	}
	return selected;
}

void LordHongLu::hit(Dummy* dummy, bool unopposed)
{
	bool triggered = dummy->getEffectCount(EffectId::Rupture) > 0;
	dummy->takeAttack(this);

	auto it = effects.find(EffectId::HeishouBolus);
	if (it != effects.end())
		static_cast<HeishouBolus*>(it->second.get())->afterHit(this, dummy, unopposed, triggered);
}

void LordHongLu::useSkill1(Dummy* dummy)
{
	hit(dummy);
	inflictEffect<Poise>(0, 3);

	hit(dummy);
	dummy->inflictEffect<Rupture>(0, 2);
}

void LordHongLu::useSkill2(Dummy* dummy)
{
	inflictEffect<Poise>(3, 0);

	hit(dummy);
	dummy->inflictEffect<Rupture>(0, 1);

	hit(dummy);
	inflictEffect<Poise>(0, 2);

	hit(dummy);
	dummy->inflictEffect<Rupture>(1, 0);
	hit(dummy);
	dummy->inflictEffect<Rupture>(2, 0);
}

void LordHongLu::useSkill3(Dummy* dummy)
{
	inflictEffect<Poise>(5, 3);
	hit(dummy);

	auto* ally = selectAlly();
	if (!ally)
	{
		// Lonesome Stand
		for (int i = 0; i < 3; ++i)
		{
			hit(dummy, true);
			dummy->inflictEffect<Rupture>(1, 0);
		}
		return;
	}

	ally->inflictEffect<UnrelentingStorm>();
	ally->assistWithSkill3(dummy, this);

	// I Carve the Path of a Lord
	hit(dummy, true);
	dummy->inflictEffect<Rupture>(0, 1);
	hit(dummy, true);
	dummy->inflictEffect<Rupture>(2, 0);
	inflictEffect<HeishouBolus>(ally);
}

void LordHongLu::useCounter(Dummy* dummy)
{
	hit(dummy);
}

void LordHongLu::takeTurn(Dummy* dummy)
{
	if (skills.bottomSkill >= skills.topSkill) useBottomSkill(dummy);
	else useTopSkill(dummy);
}
