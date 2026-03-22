#pragma once
#include "Effect.h"

class DeathriteHaste :
    public Effect
{
public:
    DeathriteHaste();

    bool triggerOnHit(Unit* source, Unit* target) override;
    void combine(Effect* other) override;
};

