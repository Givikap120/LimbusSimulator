#pragma once
#include "Effect.h"

class StriderMao : public Effect
{
public:
	StriderMao();

	bool triggerOnTurnEnd(Unit* target) override;
	void combine(Effect* other) override;
};

