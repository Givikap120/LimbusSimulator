#pragma once

#include <unordered_map>
#include <memory>
#include "Effect.h"

class Unit
{
	void handleEffectTurnEnd(std::unordered_map<EffectId, std::unique_ptr<Effect>>& map);

public:
	int currentSpeed = 0;

	std::unordered_map<EffectId, std::unique_ptr<Effect>> effects;
	std::unordered_map<EffectId, std::unique_ptr<Effect>> effectsNextTurn;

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
		auto effect = std::make_unique<T>(std::forward<Args>(args)...);
		auto id = effect->getId();

		std::unordered_map<EffectId, std::unique_ptr<Effect>>& targetMap = effect->isNextTurn() ? effectsNextTurn : effects;

		if (targetMap.contains(id))
		{
			targetMap[id]->combine(effect.get());
		}
		else
		{
			targetMap[id] = std::move(effect);
		}
	}
};