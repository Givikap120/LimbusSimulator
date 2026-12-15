#pragma once

#include "Effect.h"

class Heishou;

class UnrelentingStorm : public Effect
{
public:
	UnrelentingStorm();
	void combine(Effect* other) override;
};

class HeishouBolus : public Effect
{
	bool outis = false;
	bool gregor = false;
	bool rodion = false;
	bool countUsed = false;
	bool poiseUsed = false;
	int crits = 0;

public:
	HeishouBolus(Heishou* ally);
	void combine(Effect* other) override;
	void afterHit(Unit* source, Unit* target, bool unopposed, bool triggered);
	bool triggerOnTurnEnd(Unit* target) override;
};
