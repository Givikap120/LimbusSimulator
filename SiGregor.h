#pragma once

#include "Identity.h"

class SiGregor :
    public Identity
{
protected:

	void useSkill1(Dummy* dummy) override;
	void useSkill2(Dummy* dummy) override;
	void useSkill3(Dummy* dummy) override;
	void useCounter(Dummy* dummy) override;

public:
	SiGregor();

	void takeTurn(Dummy* dummy) override;
};
