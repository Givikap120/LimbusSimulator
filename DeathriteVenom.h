#pragma once

#include "Effect.h"

class DeathriteVenom : public Effect
{
public:
	DeathriteVenom();

	static void reduce(Unit* target, int amount);
	bool triggerBeforeHit(Unit* source, Unit* target) override;
};
