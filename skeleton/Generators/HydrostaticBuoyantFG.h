#pragma once
#include "ForceGenerator.h"
class HydrostaticBuoyantFG : public ForceGenerator
{
public:
	HydrostaticBuoyantFG(float halfHeight, float surfaceY, float volume,float liquidDensity);
	void updateForce(ParticleWithForces* p, float dt) override;
private:
	float _height;          // total
	float _surfaceY;
	float _volume;
	float _liquidDensity;
	float _drag;
};

