#include "Unit.h"
#include <vector>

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
	// Snapshot active effects so a new application cannot invalidate iteration.
	std::vector<Effect*> active;
	active.reserve(effects.size());
	for (auto& [id, effect] : effects)
		active.push_back(effect.get());

	for (auto& effect : active)
	{
		if (effect->triggerBeforeHit(source, this))
		{
			effects.erase(effect->getId());
			effect = nullptr;
		}
	}

	for (auto* effect : active)
	{
		if (effect && effect->triggerOnHit(source, this))
			effects.erase(effect->getId());
	}
}

void Unit::triggerEffectsOnAttack(Unit* target)
{
	criticalHit = false;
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
		effect->activate();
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
	std::vector<EffectId> toRemove;

	for (auto& [id, effect] : effects)
	{
		if (effect->triggerOnTurnEnd(this))
			toRemove.push_back(id);
	}

	for (auto id : toRemove) effects.erase(id);
}
