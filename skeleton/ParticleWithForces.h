#pragma once
#include "Vector3D.h"
#include "RenderUtils.hpp"

enum class ParticleShape { Sphere, Box };
//Impl. en una clase aparte para mantener versionado lo hecho hasta ahora
class ParticleWithForces
{
public:
	explicit ParticleWithForces(const Vector3D& pos, const Vector3D& vel, const float mass, const float damping = 1.00f,
		const float pSize = 10.f, const Vector4& color = Vector4(0.f, 1.f, 1.f, 1.f), ParticleShape shapeType = ParticleShape::Sphere);
	//Solo para cubos, cuadrados,... (prismas cuadrangulares y eso)
	explicit ParticleWithForces(const Vector3D& pos, const Vector3D& vel, const float mass, const float damping = 1.00f,
		const float width=5.f, const float height = 5.f, const float depth = 5.f, const Vector4& color = Vector4(0.f, 1.f, 1.f, 1.f));
	virtual ~ParticleWithForces();
	//Diferente metodo de integracion según para que.
	virtual void integrateVerlet(double t);
	virtual void integrateSEE(double t); //Más conveniente para el sistema
	virtual void integrateEE(double t);
	void showParamsDebug();
	void clearForces();
	void addForce(const Vector3D& force);
	inline float getMass() const { return _mass; };
	inline const Vector3D getVel() const { return _vel; };
	inline const Vector3D getPosition() const { return _pos.p; }
	inline const float getSize() const { return _radius; } //radius

public: //Agreagados para la escena6
	void setMass(float mass);
	void setHalfExtent(float h);                 // solo para Box cubico
	void reset(const Vector3D& pos);             // reposiciona y para la partícula

private:
	void explicitEuler(float t);
	void semiExplicitEuler(float t);
	void verlet(float t);
protected:
	Vector3D _vel;
	Vector3D _f;
	float _mass;
	float _invMass;//w
	float _damping; //damping
	float _radius;
	float _dampingFactor;
	Vector3D _prevPos; //para verlet
	physx::PxTransform _pos;
	RenderItem* _renderItem;
	Vector4 _color;
};


//Nota aclaratoria:
/*
En la particula sin fuerzas trataba la aceleracion como fuerzas, por eso elimino la variable de aqui para mejor entendimiento.
A efectos practicos cuando se hable de aceleracion sera una variable local y siempre se genera a partir de las fuerzas actualizadas
Quizas vendria bien guardarla como miembro si en un futuro necesito saber la acc de un frame previo o algo asi
*/