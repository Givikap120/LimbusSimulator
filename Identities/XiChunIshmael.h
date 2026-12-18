#pragma once

#include "../UnitsBase/Identity.h"

class XiChunIshmael : public Identity
{
	bool hasTearsOfTheTarnishedBloodEgo;
	double probabilityOfHigherOffenceLevel;
	bool hasHigherOffenceLevel = false;
	int resolveUses = 0;
	bool hasWuYiSang = false;
	bool assisting = false;
	bool assisted = false;
	int loyaltyUses = 0;

	void inflictRupture(Dummy* dummy, int potency, int count);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	explicit XiChunIshmael(bool hasTearsOfTheTarnishedBloodEgo = true, double probabilityOfHigherOffenceLevel = 0.0);
	void onEncounterStart(const std::vector<Identity*>& ids) override;
	void setupTeam(const std::vector<Identity*>& ids) override;
	void handleTurnStart() override;
	void assistWithCrimsonSpring(Dummy* dummy, Identity* caller);
	void takeTurn(Dummy* dummy) override;
};
