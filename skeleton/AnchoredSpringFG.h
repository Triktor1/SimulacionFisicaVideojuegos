#pragma once
#include "SpringForceGenerator.h"

class AnchoredSpringFG :
    public SpringForceGenerator
{
public:
    AnchoredSpringFG(float k, float original_length, Vector3D anchorPos);
    ~AnchoredSpringFG();
};

