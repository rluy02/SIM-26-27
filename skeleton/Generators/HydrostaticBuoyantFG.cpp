#include "HydrostaticBuoyantFG.h"
#include "../ParticleWithForces.h"
#include "../SimulationConfig.h"

HydrostaticBuoyantFG::HydrostaticBuoyantFG(float side, float surfaceY, float liquidDensity)
	: _side(side), _surfaceY(surfaceY), _liquidDensity(liquidDensity) {
}

void HydrostaticBuoyantFG::updateForce(ParticleWithForces* p, float dt) {
	const float h = p->getPosition().y;
	const float h0 = _surfaceY; //es redundante pillarla como variable temporal, pero lo dejo por si llegase a desplazarse en runtime (gravedad a todo el mundo?)

	if (h - h0 > _side * 0.5f)      _immersed = 0.f;   // fuera del agua
	else if (h0 - h > _side * 0.5f) _immersed = 1.f;   // totalmente sumergido
	else                              _immersed = (h0 - h) / _side + 0.5f;

	_buoyancy = _liquidDensity * getVolume() * _immersed * (-simulation::worldGravityY);
	p->addForce(Vector3D(0.f, _buoyancy, 0.f));
}