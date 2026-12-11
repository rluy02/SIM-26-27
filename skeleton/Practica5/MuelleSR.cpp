#include "MuelleSR.h"

MuelleSR::MuelleSR(float k, float resting_length, SolidoRigido* s) : _k(k),
_restingLength(resting_length), _otherS(s) {
}

void MuelleSR::updateForce(SolidoRigido* s) {
	//Aplicamos la fuerza a la particula "p"
	PxRigidDynamic* d = s->comprobarDinamico();
	if (!d) return;

	Vector3 dir = _otherS->getPosicion() - s->getPosicion(); //IMP que la particula no este muy cerca del ancla, puede dar error
	if (dir.dot(dir) < 1e-6f) return; //es nulo, extremos coincidentes.

	//Longitud (magnitud) - Longitud en reposo
	const float deltaX = dir.normalize() - _restingLength;
	const Vector3 force = _k * deltaX * dir; //dir se normaliza internamente en la llamada anterior
	d->addForce(force);
}