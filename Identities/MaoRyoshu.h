#pragma once

#include "../UnitsBase/Heishou.h"

class MaoRyoshu : public Heishou
{
protected:

	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	MaoRyoshu();

	void takeTurn(Dummy* dummy) override;
};
