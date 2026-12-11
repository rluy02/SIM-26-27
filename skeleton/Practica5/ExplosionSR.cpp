#include "ExplosionSR.h"
#include <cmath>

ExplosionSR::ExplosionSR(Vector3 c, float i, float constTiempo, float rInfl) :
	_centro(c), _intensidad(i), _constTiempo(constTiempo), _radiusInfluence(rInfl), _elapsedTime(0.f), _active(false) {
}

void ExplosionSR::updateForce(SolidoRigido* p) {
	PxRigidDynamic* d = p->comprobarDinamico();
	if (!d) return;

	const Vector3 pPos = p->getPosicion();
	const float dx = pPos.x - _centro.x;
	const float dy = pPos.y - _centro.y;
	const float dz = pPos.z - _centro.z;
	const float distSq = dx * dx + dy * dy + dz * dz;

	if (distSq >= _radiusInfluence * _radiusInfluence || distSq < 1e-4f) //tambien evitamos radios de efecto sobre particual<->explosion
		return;

	const float factorDistancia = _intensidad / distSq;
	const float factorTiempo = std::exp(-_elapsedTime / _constTiempo);
	const Vector3 force = factorDistancia * Vector3(dx, dy, dz) * factorTiempo;
	d->addForce(force);
}

void ExplosionSR::update(float dt) {
	if (_active) {
		_elapsedTime += dt;

		if (_elapsedTime >= 4.f * _constTiempo) //de la diapo, es casi impercitible asi que lo apagamos para poder generar mas explosiones
			_active = false;
	}
}

void ExplosionSR::activate() {
	_elapsedTime = 0.f;
	_active = true;
};