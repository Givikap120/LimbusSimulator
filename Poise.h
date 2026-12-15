#pragma once

#include "Effect.h"

class Poise : public Effect
{
public:
	Poise(int potency, int count, bool nextTurn = false);

	void onFirstApplication() override;
	void combine(Effect* other) override;
	bool triggerOnAttack(Unit* source, Unit* target) override;
	bool triggerOnTurnEnd(Unit* target) override;

	static bool spendForReuse(Unit* source);
};
