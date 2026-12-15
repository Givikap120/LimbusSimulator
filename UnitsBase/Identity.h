#pragma once

#include "Unit.h"
#include "Dummy.h"
#include "../RandomUtils.h"
#include "../SkillRotation.h"

class Identity : public Unit
{
	int skill1used = 0;
	int skill2used = 0;
	int skill3used = 0;
	int counterUsed = 0;
	int sp = 0;
	int remainingClashes = 0;

protected:
	const char* name = "Identity";
	int minSpeedBase = 0;
	int maxSpeedBase = 0;

	void initSpeed();
	bool unopposed = false;
	void resolveClash();
	bool rollHeads() const;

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
