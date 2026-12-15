#pragma once

#include "Effect.h"

class DeathriteHaste : public Effect
{
	Identity* owner;

public:
	DeathriteHaste(Identity* owner);
	void combine(Effect* other) override;
	bool triggerBeforeHit(Unit* source, Unit* target) override;
};

class DeathriteFissure : public Effect
{
	int bindNextTurn = 0;

public:
	DeathriteFissure();
	bool triggerBeforeHit(Unit* source, Unit* target) override;
	bool triggerOnTurnEnd(Unit* target) override;
};
