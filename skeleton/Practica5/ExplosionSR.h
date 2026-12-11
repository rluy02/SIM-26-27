#pragma once
#include "GeneradorFuerzaSR.h"
class ExplosionSR : public GeneradorFuerzaSR
{
public:
	ExplosionSR(Vector3 centro = Vector3(0.0f, 0.0f, 0.0f), float intensidad = 50.0f, float _constTiempo = 1.f, float rInfl = 50.f);

	void updateForce(SolidoRigido* solido) override;

	void update(float t);
	void activate();

	inline void setCentro(Vector3 c) { _centro = c; }
	inline void setIntensidad(float i) { _intensidad = i; }
protected:
	Vector3 _centro;
	float _intensidad; //k
	float _constTiempo; //tau
	float _radiusInfluence;
	float _elapsedTime = 0.f;
	bool _active = false;
};

