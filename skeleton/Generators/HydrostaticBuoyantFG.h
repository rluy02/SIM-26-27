#pragma once
#include "ForceGenerator.h"
class HydrostaticBuoyantFG : public ForceGenerator
{
public:
	HydrostaticBuoyantFG(float side, float surfaceY, float liquidDensity);
	void updateForce(ParticleWithForces* p, float dt) override;

	void  setSide(float side) { _side = side; }
	float getSide() const { return _side; }
	float getVolume() const { return _side * _side * _side; } //solo porque es un cubo
	float getLiquidDensity() const { return _liquidDensity; }
	float getImmersed() const { return _immersed; }
	float getBuoyancy() const { return _buoyancy; } //E, el empuje
private:
	float _side;          // total
	float _surfaceY;
	float _liquidDensity;
	float _immersed = 0.f;
	float _buoyancy = 0.f;
};

