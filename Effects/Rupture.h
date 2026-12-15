#pragma once
#include "Effect.h"

class Rupture :
    public Effect
{
public:
	Rupture(int potency, int count);

	void onFirstApplication() override;
	bool triggerOnHit(Unit* source, Unit* target) override;
	void combine(Effect* other) override;
};
