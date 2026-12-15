#pragma once

#include <unordered_map>
#include <utility>
#include <memory>
#include "../Effects/Effect.h"

class Unit
{
	using EffectMap = std::unordered_map<EffectId, std::unique_ptr<Effect>>;

protected:
	virtual void onEffectApplied(EffectId id, int potency, int count, Identity* owner) {}

public:
	virtual void notifyEffectReduced(EffectId effect, int amount) {}
	virtual ~Unit() = default;
	bool criticalHit = false;
	bool usingCounter = false;
	int currentSpeed = 0;

	EffectMap effects;
	EffectMap effectsNextTurn;

	int getEffectCount(EffectId id) const;
	int getEffectPotency(EffectId id) const;

	void resetEffects();
	void triggerEffectsOnHit(Unit* source);
	void triggerEffectsOnAttack(Unit* target);

	void handleEffectTurnStart();
	void handleEffectTurnEnd();

	template <class T, class... Args>
	void inflictEffect(Args&&... args)
	{
		inflictEffectFrom<T>(nullptr, std::forward<Args>(args)...);
	}

	template <class T, class... Args>
	void inflictEffectFrom(Identity* owner, Args&&... args)
	{
		auto effect = std::make_unique<T>(std::forward<Args>(args)...);
		auto id = effect->getId();

		EffectMap& targetMap = effect->isNextTurn() ? effectsNextTurn : effects;

		int potency = effect->getPotency();
		int count = effect->getCount();

		if (targetMap.contains(id))
		{
			targetMap[id]->combine(effect.get());
		}
		else
		{
			effect->onFirstApplication();
			targetMap[id] = std::move(effect);
		}

		onEffectApplied(id, potency, count, owner);
	}
};
