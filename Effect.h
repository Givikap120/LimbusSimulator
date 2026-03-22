#pragma once

class Identity;
class Unit;

enum class EffectId
{
	None,
	Rupture,
	Haste,
	StriderMao,
	DeathriteHaste
};

class Effect
{
protected:
	EffectId id = EffectId::None;
	int potency{}, count{};
	bool nextTurn = false;

	bool consumeCount();

public:

	virtual bool triggerOnHit(Unit* source, Unit* target) { return false; }
	virtual bool triggerOnAttack(Unit* source, Unit* target) { return false; }
	virtual bool triggerOnTurnEnd(Unit* target) { return false;  }
	virtual void combine(Effect* other) {}

	EffectId getId() const { return id; }
	int getCount() const { return count; }
	int getPotency() const { return potency; }
	bool isNextTurn() const { return nextTurn; }

	virtual ~Effect() = default;
};



