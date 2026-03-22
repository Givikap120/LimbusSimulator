#pragma once
#include "Identity.h"


class MaoFaust :
    public Identity
{
	int turns = 0;

protected:

	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	MaoFaust();

	void takeTurn(Dummy* dummy) override;
	void reset() override;
};

