#pragma once

#include "Identity.h"

class SiRodion :
    public Identity
{
protected:

	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	SiRodion();

	void takeTurn(Dummy* dummy) override;
};
