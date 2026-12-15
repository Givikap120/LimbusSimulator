#pragma once

#include "../UnitsBase/Identity.h"

class Heishou;

class LordHongLu : public Identity
{
	std::vector<Heishou*> pack;

	Heishou* selectAlly() const;
	void hit(Dummy* dummy, bool unopposed = false);

protected:
	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	LordHongLu();
	void setupTeam(const std::vector<Identity*>& ids) override;
	void takeTurn(Dummy* dummy) override;
};
