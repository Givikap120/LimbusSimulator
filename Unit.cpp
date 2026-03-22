#include "Unit.h"

int Unit::getEffectCount(EffectId id) const
{
	if (effects.contains(id))
		return effects.at(id)->getCount();
	return 0;
}

int Unit::getEffectPotency(EffectId id) const
{
	if (effects.contains(id))
		return effects.at(id)->getPotency();
	return 0;
}

void Unit::resetEffects()
{
	effects.clear();
	effectsNextTurn.clear();
}

void Unit::triggerEffectsOnHit(Unit* source)
{
	std::vector<EffectId> toRemove;

	for (auto& effect : effects)
	{
		if (effect.second->triggerOnHit(source, this))
			toRemove.push_back(effect.first);
	}

	for (auto& id : toRemove)
		effects.erase(id);
}

void Unit::triggerEffectsOnAttack(Unit* target)
{
	std::vector<EffectId> toRemove;

	for (auto& effect : effects)
	{
		if (effect.second->triggerOnAttack(this, target))
			toRemove.push_back(effect.first);
	}

	for (auto& id : toRemove)
		effects.erase(id);
}

void Unit::handleEffectTurnStart()
{
	std::vector<EffectId> toRemove;

	for (auto& [id, effect] : effectsNextTurn)
	{
		if (effect->isNextTurn()) continue;
		toRemove.push_back(id);

		if (effects.contains(id))
		{
			effects[id]->combine(effect.get());
		}
		else
		{
			effects[id] = std::move(effect);
		}
	}

	for (auto& id : toRemove)
		effectsNextTurn.erase(id);
}

void Unit::handleEffectTurnEnd()
{
	handleEffectTurnEnd(effects);
	handleEffectTurnEnd(effectsNextTurn);
}

void Unit::handleEffectTurnEnd(std::unordered_map<EffectId, std::unique_ptr<Effect>>& map)
{
	std::vector<EffectId> toRemove;

	for (auto& [id, effect] : map)
	{
		if (effect->triggerOnTurnEnd(this))
			toRemove.push_back(id);
	}
	for (auto& id : toRemove) map.erase(id);
}
