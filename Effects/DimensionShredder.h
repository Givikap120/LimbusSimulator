#pragma once

#include "Effect.h"
#include <unordered_map>

class RamblingMan : public Effect
{
	int hits = 0;

public:
	RamblingMan();
	void triggerOnTurnStart(Unit* source) override;
	void triggerAfterHit(Unit* source, Unit* target) override;
};

class DimensionalRift : public Effect
{
	std::unordered_map<Identity*, int> contributions;

public:
	DimensionalRift(Identity* owner, int amount);
	void combine(Effect* other) override;
	bool triggerOnTurnEnd(Unit* target) override;
};
