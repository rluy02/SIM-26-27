#pragma once
#include "VientoSR.h"

// Campo de velocidades que gira en torno al eje Y que pasa por _centro, mas un empuje hacia arriba.
class TorbellinoSR : public VientoSR {
public:
	TorbellinoSR(Vector3 centro = Vector3(0.0f, 0.0f, 0.0f), float intensidad = 50.0f, float yLimit = 20.f, float rInfl = 20.f);

	Vector3 getWindVelocity(const SolidoRigido* p) const override;

	inline void setCentro(Vector3 c) { _centro = c; }
	inline void setIntensidad(float i) { _intensidad = i; }

protected:
	Vector3 _centro;
	float _intensidad;
	float _verticalStop;
	float _radiusInfluence;
};
