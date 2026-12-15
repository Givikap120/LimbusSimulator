#pragma once

#include "Identity.h"

class Heishou : public Identity
{
protected:
	bool unopposed = false;

public:
	void assistWithSkill3(Dummy* dummy, Identity* caller)
	{
		dummy->stopAttackRecord(caller);
		dummy->startAttackRecord(this);

		unopposed = true;
		useSkill3(dummy);
		unopposed = false;

		dummy->stopAttackRecord(this);
		dummy->startAttackRecord(caller);
	}
};
