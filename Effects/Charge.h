#pragma once

#include "Effect.h"

class Charge : public Effect
{
public:
	Charge(int count);
	void combine(Effect* other) override;
	bool triggerOnTurnEnd(Unit* target) override;
	static void spend(Unit* source, int amount);
};
