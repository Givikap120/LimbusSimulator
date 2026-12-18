#pragma once

class Identity;
class Unit;

enum class EffectId
{
	None,
	DeathriteHaste,
	DeathriteFissure,
	Rupture,
	Haste,
	StriderMao,
	Poise,
	SerpentArm,
	DeathriteVenom,
	UnrelentingStorm,
	HeishouBolus,
	Charge,
	DimensionalRift,
	RamblingMan,
	EbonyStem,
	Hollow,
	Shadowskulk,
	StriderWu,
	Linebreaker,
	Swig
};

class Effect
{
protected:
	EffectId id = EffectId::None;
	int potency{}, count{};
	bool nextTurn = false;

	bool consumeCount();

public:

	virtual void onEffectReduced(EffectId effect, int amount) {}
	virtual void onFirstApplication() {}
	void activate() { nextTurn = false; }
	virtual void triggerOnTurnStart(Unit* target) {}
	virtual void triggerAfterHit(Unit* source, Unit* target) {}
	virtual bool triggerBeforeHit(Unit* source, Unit* target) { return false; }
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
