#pragma once
#include "Effect.h"
class Haste :
    public Effect
{
public:
	Haste(int potency);

	bool triggerOnTurnEnd(Unit* target) override;
	void combine(Effect* other) override;
};

