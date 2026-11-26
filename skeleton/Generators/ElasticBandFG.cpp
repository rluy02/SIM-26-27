#include "ElasticBandFG.h"
#include "../ParticleWithForces.h"

ElasticBandFG::ElasticBandFG(float k, float restingLength, ParticleWithForces* other)
	: SpringForceGenerator(k, restingLength, other) {
}

void ElasticBandFG::updateForce(ParticleWithForces* p, float dt) {
	//Aplicamos la fuerza a la particula "p"
	Vector3D dir = _otherP->getPosition() - p->getPosition(); //IMP que la particula no este muy cerca del ancla, puede dar error
	if (dir.dot(dir) < 1e-6f) return; //es nulo, extremos coincidentes.

	Vector3D force;//(0,0,0)
	const float L = dir.normalizeInPlace(); // dir queda unitario, L es la longitud real

	if (L > _restingLength) { //la goma esta estirada

		//Longitud - Longitud en reposo
		const float deltaX = L - _restingLength;
		force = _k * deltaX * dir;
	}

	//Si no entro en el if es que la goma esta floja o en su estado base, en ese caso la fuerza es 0
	p->addForce(force);
}