#pragma once
#include "ForceGenerator.h"

class SpringForceGenerator :
    public ForceGenerator
{
public:
    SpringForceGenerator(float k, float original_length, Particle* other);

    void setK(float newK) { k = newK; }
    float getK() const { return k; }

    virtual void updateForce(Particle* particle, double dt) override;

protected:
    float k, original_length;
    Particle* other;
};

