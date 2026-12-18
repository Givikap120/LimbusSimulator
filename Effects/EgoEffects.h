#pragma once

#include "Effect.h"

class Dummy;

class EbonyStem : public Effect
{
	Identity* owner;
	Dummy* enemy;
	int pending = 0;

public:
	EbonyStem(Identity* owner, Dummy* enemy);
	void triggerAfterHit(Unit* source, Unit* target) override;
	void triggerOnTurnStart(Unit* source) override;
};

class Hollow : public Effect
{
	int blackWings = 0;
	int spent = 0;

public:
	Hollow();
	void triggerOnTurnStart(Unit* source) override;
	void cast(Identity* source, Dummy* target);
};
