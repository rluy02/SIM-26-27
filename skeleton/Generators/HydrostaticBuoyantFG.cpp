#include "HydrostaticBuoyantFG.h"
#include "../ParticleWithForces.h"
#include "../SimulationConfig.h"

HydrostaticBuoyantFG::HydrostaticBuoyantFG(float halfHeight, float surfaceY, float volume, float liquidDensity)
	: _height(halfHeight * 2.f), _surfaceY(surfaceY), _volume(volume), _liquidDensity(liquidDensity) {
}

void HydrostaticBuoyantFG::updateForce(ParticleWithForces* p, float dt) {
	const float h = p->getPosition().y;
	const float h0 = _surfaceY; //es redundante pillarla como variable temporal, pero lo dejo por si llegase a desplazarse en runtime (gravedad a todo el mundo?)
	float immersed;

	if (h - h0 > _height * 0.5f)      immersed = 0.f;   // fuera del agua
	else if (h0 - h > _height * 0.5f) immersed = 1.f;   // totalmente sumergido
	else                              immersed = (h0 - h) / _height + 0.5f;


	const float fy = _liquidDensity * _volume * immersed * simulation::worldGravityY;
	p->addForce(Vector3D(0.f, -fy, 0.f)); //se lo paso negativo porque la gravedad esta en negativo
}