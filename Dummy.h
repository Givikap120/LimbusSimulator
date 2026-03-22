#pragma once

#include "Unit.h"

class Identity;

class Dummy : public Unit
{
	int64_t turnRuptureCount = 0;
	std::unordered_map<Identity*, int64_t> turnRuptureCountById;

	int beforeAttackRuptureCount = 0;

public:
	void takeAttack(Identity* source);

	template <class T, class... Args>
	void takeAttackAndInflictEffect(Identity* source, Args&&... args)
	{
		takeAttack(source);
		inflictEffect<T>(std::forward<Args>(args)...);
	}

	void reset();

	void startAttackRecord(Identity* id);
	void stopAttackRecord(Identity* id);

	int64_t getTurnRuptureCount() const { return turnRuptureCount; }
};

