#pragma once
#include "SpringForceGenerator.h"
class ElasticBandFG :public SpringForceGenerator
{
public:
	ElasticBandFG(float k, float restingLength, ParticleWithForces* other);
	void updateForce(ParticleWithForces* p, float dt) override;
};

