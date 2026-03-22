#pragma once

#include "Identity.h"

class MaoOutis :
    public Identity
{
protected:

	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	MaoOutis();

	void takeTurn(Dummy* dummy) override;
};

