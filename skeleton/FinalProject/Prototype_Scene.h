#pragma once
#include <memory>
#include "../Scenes/Scene.h"
#include "../Practica5/SistemaSolidoRigido.h"
#include "imgui.h"

// Definidos en main.cpp
extern physx::PxPhysics* gPhysics;
extern physx::PxScene* gScene;

class Prototype_Scene : public Scene {
public:
	explicit Prototype_Scene(std::string name) : Scene(std::move(name)) {}

	void init() override {
		_sistema = std::make_unique<SistemaSolidoRigido>(gPhysics, gScene);
		_sistema->activarGravedad(true);   // ANTES de agregar solidos: se registran al agregarlos

		_suelo = SistemaSolidoRigido::crearCajaEstatica(gPhysics, gScene,
			physx::PxTransform(Vector3(0.f, 0.f, 0.f)),
			Vector3(50.f, 0.5f, 50.f), Vector4(0.6f, 0.8f, 0.4f, 1.f));
	}

	void update(double dt) override {
		_sistema->update(static_cast<float>(dt));   // fuerzas, vida y borrado de flechas
	}

	void drawDebugUI() override {
		ImGui::Text("F: lanzar una flecha");
	}

	void keyPress(unsigned char key, const physx::PxTransform& /*camera*/) override {
		if (key == 'f') lanzarFlecha();
	}

	void cleanup() override {
		_sistema.reset();                  // borra las flechas que queden
		delete _suelo;                    
		_suelo = nullptr;
	}

private:
	void lanzarFlecha() {
		// Caja fina y larga: su eje largo es Z. Mitades = semilados.
		SolidoRigido* flecha = SistemaSolidoRigido::crearCajaDinamica(gPhysics, gScene,
			physx::PxTransform(Vector3(GetCamera()->getEye())),
			Vector3(0.05f, 0.05f, 1.0f), 1.0f /*densidad*/,
			Vector4(0.9f, 0.8f, 0.2f, 1.f), 15.f /*vida en s*/);
		Vector3 c = GetCamera()->getDir();
		flecha->comprobarDinamico()->setLinearVelocity(Vector3(c.x+(50*c.x), 8.f, c.z+(50 * c.z)));
		_sistema->agregar(flecha);
	}

	std::unique_ptr<SistemaSolidoRigido> _sistema;
	SolidoRigido* _suelo = nullptr;
};

/* Requerimientos
- Dos generadores de partículas distintos usando distribuciones probabilísticas.
R=El del viento y las explosiones

- Gestión de creación y destrucción de instancias (las partículas no pueden estar
indefinidamente en escena, teniendo límites espaciotemporales de existencia).
R=Al estar cierto tiempo en escena

- Partículas con distinta masa.
R=

- Un sistema de sólidos rígidos.
R= Las flechas

- Sólidos rígidos con distinto tamaño, forma, masa y tensor de inercia.
R= Tipos de flechas

- Implementación de una rotación usando un cuaternion definido a mano, el cálculo del
cuaternion debe aparecer en el apartado d) de la memoria.
R= Giro de la flecha sobre su propio eje

- Dos generadores de fuerzas diferentes (sin contar muelles), cada uno con su fórmula y
sus restricciones de aplicación. Pueden ser diferentes a los vistos en clase.
R=Viento, Gravedad y explosiones

- Un ejemplo de muelle o de flotación.
R= El arco

- Destrucción de todos los elementos al salir de la escena.

- Interacción con el usuario a través del teclado y/o ratón.
R=raton y imgui (si procede)
*/