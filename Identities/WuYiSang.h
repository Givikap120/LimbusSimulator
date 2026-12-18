#pragma once

#include "../UnitsBase/Heishou.h"

class XiChunIshmael;
class Linebreaker;

class WuYiSang : public Heishou
{
	XiChunIshmael* ishmael = nullptr;
	Linebreaker* linebreaker = nullptr;
	int passiveFromTurn;
	int startingCharge;

	void startAttack(Dummy* dummy);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	explicit WuYiSang(int passiveFromTurn = 4, int startingCharge = 0);
	void setupTeam(const std::vector<Identity*>& ids) override;
	void reset() override;
	bool planEgo() override;
	void takeTurn(Dummy* dummy) override;
};
