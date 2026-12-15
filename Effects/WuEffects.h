#pragma once

#include "Effect.h"

class StriderWu : public Effect
{
public:
	StriderWu();
	void combine(Effect* other) override;
	bool triggerOnTurnEnd(Unit* target) override;
};

class Linebreaker : public Effect
{
	int gains = 0;
	int bursts = 0;

	void gain();

public:
	Linebreaker();
	void triggerOnTurnStart(Unit* target) override;
	bool trySpend();
	void startAttack(bool faster, bool wonWithStrider);
	void tremorBurst();
};
