#pragma once

#include <array>
#include "Unit.h"
#include "Dummy.h"
#include "../RandomUtils.h"
#include "../SkillRotation.h"

enum class Sin { Wrath, Lust, Sloth, Gluttony, Gloom, Pride, Envy };
using Resources = std::unordered_map<Sin, int>;

class Identity : public Unit
{
	int skill1used = 0;
	int skill2used = 0;
	int skill3used = 0;
	int counterUsed = 0;
	int sp = 0;
	int turn = 0;
	Resources* resources = nullptr;
	int remainingClashes = 0;

protected:
	const char* name = "Identity";
	int minSpeedBase = 0;
	int maxSpeedBase = 0;

	std::array<Sin, 3> affinities{};
	Sin counterAffinity = Sin::Gluttony;
	bool castingEgo = false;

	bool spendResources(const Resources& cost);
	void useEgo(int spCost);
	virtual bool planEgo() { return false; }
	void initSpeed();
	bool unopposed = false;
	void resolveClash();

	virtual void useSkill1(Dummy* dummy) = 0;
	virtual void useSkill2(Dummy* dummy) = 0;
	virtual void useSkill3(Dummy* dummy) = 0;
	virtual void useCounter(Dummy* dummy) = 0;

	void useSkill(SkillId skillId, Dummy* dummy);

	void useTopSkill(Dummy* dummy);
	void useBottomSkill(Dummy* dummy);
	void useBottomSkillAsCounter(Dummy* dummy, int reservedClashes = 0);

public:
	SkillRotation skills;
	const char* getName() const { return name; }
	int getActions() const { return skill1used + skill2used + skill3used + counterUsed; }

	void beginTurn(int number, Resources& pool);
	int getTurn() const { return turn; }
	bool rollHeads() const;
	int getSP() const { return sp; }
	void changeSP(int amount);
	virtual int plannedClashes() const { return 1; }
	bool hasClash() const { return remainingClashes > 0; }
	void assignClashes(int amount) { remainingClashes = amount; }

	virtual void onEncounterStart(const std::vector<Identity*>& ids) {}
	virtual void setupTeam(const std::vector<Identity*>& ids) {}
	virtual void reset();

	virtual void handleTurnStart();
	virtual void handleTurnEnd();

	virtual void takeTurn(Dummy* dummy) = 0;

	virtual ~Identity() = default;
};
