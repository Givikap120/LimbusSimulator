#pragma once

#include "Effect.h"

class Shadowskulk : public Effect
{
	int gained = 0;
	void gain(int amount);

public:
	Shadowskulk();
	void onEffectReduced(EffectId effect, int amount) override;
	void combatEnd(Unit* source);
	void spend();
};
