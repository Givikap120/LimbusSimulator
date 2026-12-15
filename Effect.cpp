#include "Effect.h"

bool Effect::consumeCount()
{
	--count;

	if (count <= 0)
	{
		potency = 0;
		count = 0;
		return true;
	}

	return false;
}
