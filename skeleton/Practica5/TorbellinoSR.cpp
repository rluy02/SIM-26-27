#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad,float yLimit,float rInfl)
{
	_centro = centro;
	_intensidad = intensidad;
	_verticalStop = yLimit;
	_radiusInfluence = rInfl;

}

Vector3 TorbellinoSR::getWindVelocity(const SolidoRigido* p) const {
	// TODO Actividad 1/2. (el update lo hace VientoSR)

	const Vector3 pPos = p->getPosicion();

	const float dx = pPos.x - _centro.x;
	const float dy = _verticalStop - (pPos.y - _centro.y);
	const float dz = pPos.z - _centro.z;

	//Para representar mejor el area de efecto del debug
	if (std::abs(dx) > _radiusInfluence || std::abs(dz) > _radiusInfluence || dy < 0.f || dy > _verticalStop) {
		return Vector3(0.f, 0.f, 0.f);
	}

	return _intensidad * Vector3(-dz, dy, dx);
}
