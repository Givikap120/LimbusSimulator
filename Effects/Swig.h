#pragma once

#include "Effect.h"

class Swig : public Effect
{
	bool haze = false;
	bool ripples = false;
	bool gainedRipples = false;

public:
	Swig();
	void gain(Unit* source, int amount);
	void triggerOnTurnStart(Unit* source) override;
	void combatEnd(Unit* source);
	bool triggerOnTurnEnd(Unit* source) override;

	bool hasHaze() const { return haze; }
	bool hasRipples() const { return ripples; }
	void finishEnhancedSkill(Unit* source);
};
