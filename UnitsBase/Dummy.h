#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>
#include "Unit.h"

class Identity;

class Dummy : public Unit
{
	std::unordered_map<Identity*, int64_t> countDelta;
	std::unordered_map<Identity*, int64_t> potencyApplied;
	std::unordered_map<Identity*, int64_t> ruptureProcs;
	std::vector<Identity*> team;
	Identity* attacker = nullptr;
	int beforeCount = 0;
	int ruptureBreaks = 0;

	void notifyEffectReduced(EffectId effect, int amount) override;
	void onEffectApplied(EffectId id, int potency, int count, Identity* owner) override;

public:
	void takeAttack(Identity* source, int extraCountLoss = 0);

	template <class T, class... Args>
	void takeAttackAndInflictEffect(Identity* source, Args&&... args)
	{
		takeAttack(source);
		inflictEffect<T>(std::forward<Args>(args)...);
	}

	void startRun(const std::vector<Identity*>& ids);
	void reset();
	void startAttackRecord(Identity* id);
	void stopAttackRecord(Identity* id);
	int getRuptureBreaks() const { return ruptureBreaks; }
	int64_t getPotencyApplied(Identity* id) const { return potencyApplied.at(id); }
	int64_t getRuptureProcs(Identity* id) const { return ruptureProcs.at(id); }
	int64_t getCountDelta(Identity* id) const { return countDelta.at(id); }
};
