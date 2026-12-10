#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel)
{
	_vel = vel;
	_k1 = 0.5f; //Entre 0.5 y 0.1 para los proyectiles deberia de ser suficiente. Se descarta ahcer uso de Stokes
	_k2 = 0.f;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	// TODO Actividad 1/2.
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	const Vector3 windVelocity = getWindVelocity(solido); //para el torbellino se necesita la posi de la particula
	const Vector3 vRel = windVelocity - d->getLinearVelocity(); //imp este orden
	const Vector3 fLineal = _k1 * vRel;

	//Calculo de newton
	const Vector3 fCuadratica = (_k2 * vRel.magnitude()) * vRel; //De momento a 0 hasta que necesitemos turbulencia

	const Vector3 force = fLineal + fCuadratica;
	d->addForce(force); //aplicar el calculado

}
