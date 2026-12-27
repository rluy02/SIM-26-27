#include "SolidoRigido.h"

SolidoRigido::SolidoRigido(PxRigidActor* actor, RenderItem* renderItem, const std::string& nombre, float vidaMax)
{
	_actor = actor;
	_renderItem = renderItem;
	_nombre = nombre;
	_vida = 0.0f;
	_vidaMax = vidaMax;
	_actor->userData = this; //para diferenciar cual solido es en las colisiones (quizas es redundante con _actor=actor ? no se)
}

SolidoRigido::~SolidoRigido()
{
	_renderItem->release();
	_actor->release();
}

void SolidoRigido::aplicarParPuro(Vector3 par)
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->addTorque(par);
}

void SolidoRigido::bloquearTraslacion()
{
	PxRigidDynamic* d = comprobarDinamico();
	if (d) d->setRigidDynamicLockFlags(PxRigidDynamicLockFlag::eLOCK_LINEAR_X | PxRigidDynamicLockFlag::eLOCK_LINEAR_Y | PxRigidDynamicLockFlag::eLOCK_LINEAR_Z);
}

Vector3 SolidoRigido::calcularInerciaCaja(float masa, Vector3 mitades)
{
	//Sist de ref. utilizado(z izq; x arriba; y der)
	//Tensores de inercia para un cuboide
	const Vector3 lado = mitades * 2.f;
	float Ix = masa * (lado.y * lado.y + lado.z * lado.z) / 12.0f;
	float Iy = masa * (lado.x * lado.x + lado.z * lado.z) / 12.0f;
	float Iz = masa * (lado.y * lado.y + lado.x * lado.x) / 12.0f;
	return Vector3(Ix, Iy, Iz);

	//Expl. --Girar sobre Y es mas lento que X o Z ya que la masa esta mas lejos del eje.
	//Iy=24 y Ix=2.6  -> al dividir 300/Iy da aprox 12.5 rad/s². y 300/Ix 115 rad/s².
}
