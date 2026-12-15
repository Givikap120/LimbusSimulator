#pragma once

#include "Effect.h"

class SerpentArm : public Effect
{
public:
	SerpentArm(int count, bool nextTurn = false);

	static void onSkillUse(Unit* source, Unit* target);
	void combine(Effect* other) override;
	bool triggerOnTurnEnd(Unit* target) override;
};
