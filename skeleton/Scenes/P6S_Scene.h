#pragma once

#include <vector>
#include <algorithm>
#include "Scene.h"
#include "../RenderUtils.hpp"
#include "../Vector3D.h"
#include "../ParticleSystemWithForces.h"
#include "Generators/ParticleGenerator.h"
#include "Generators/GravityGenerator.h"
#include "Generators/WindGenerator.h"
#include "Generators/WhirlwindGenerator.h"
#include "Generators/ExplosionGenerator.h"
#include "Generators/SpringForceGenerator.h"
#include "Generators/AnchoredSpringFG.h"
#include "Generators/ElasticBandFG.h"
#include "Generators/HydrostaticBuoyantFG.h"
#include "imgui.h"

class P6S_Scene : public Scene {
public:
	explicit P6S_Scene(std::string name) : Scene(std::move(name)) {};

	void init() override {

		ejemplo();
		//--------
		actividad1();
		//--------
		actividad2();
		//--------
		actividad3();

		//General a todo lo creado
		auto* explosion1 = addGenerator(new ExplosionGenerator(Vector3D(0.f, 5.f, 0.f), 300.f, 50.f, 0.3f)); // centro, K, radio, tau
		_registry.add(explosion1);
		_explosions.push_back(explosion1);
	}

	void update(double dt) override {
		for (ExplosionGenerator* explosion : _explosions) //primero actualizar la explosions
			explosion->update(dt); // avanza el tiempo de la explosion

		for (ParticleWithForces* p : _particles) {   // fuerzas de todas con las posiciones del mismo instante
			p->clearForces();
			_registry.applyForces(p, static_cast<float>(dt));
		}
		for (ParticleWithForces* p : _particles) {   // después se integra
			if (_useExplicitEuler) p->integrateEE(dt); //EE acumula energia MUCHO mas rapido hasta salir de control
			else                   p->integrateSEE(dt);
		}
	}

	void drawDebugUI() override {
		if (ImGui::Checkbox("Mostrar gizmos", &_showGizmos))
			for (ForceGenerator* g : _forceGenerators)
				g->setGizmoVisible(_showGizmos);
		ImGui::Separator();
		//---
		if (_spring)ImGui::Text("k = %.1f", _spring->getK());
		ImGui::Text("Integrador: %s", _useExplicitEuler ? "Euler explicito" : "Euler semi-implicito");
		//----
		ImGui::Separator();
		if (ImGui::Button("Detonar todas"))
			for (ExplosionGenerator* e : _explosions) e->activate();   // igual que la tecla E
		ImGui::Separator();

		for (size_t i = 0; i < _forceGenerators.size(); ++i) {
			ForceGenerator* g = _forceGenerators[i];
			char label[64];
			snprintf(label, sizeof(label), "%s %zu", g->uiName(), i);

			ImGui::PushID(int(i));
			if (ImGui::CollapsingHeader(label))
				g->drawUI();
			ImGui::PopID();
		}
		//----
	}

	void keyPress(unsigned char key, const physx::PxTransform& camera) override {
		switch (key) {
		case 'e': case 'E': for (ExplosionGenerator* explosion : _explosions) explosion->activate(); break; // fuerza breve
		case '+': if (_spring) _spring->setK(_spring->getK() + _kStep); break;            // sube k
		case '-': if (_spring)   _spring->setK(max(0.f, _spring->getK() - _kStep)); break; // baja k
		case 'm': case 'M': _useExplicitEuler = !_useExplicitEuler; break;             // cambia integrador
		}
	}

	void cleanup() override {
		for (ForceGenerator* g : _forceGenerators) delete g; // el AnchoredSpringFG libera su ancla solo
		for (ParticleWithForces* p : _particles) delete p;
		_forceGenerators.clear();
		_particles.clear();
		_registry.clear();
		_explosions.clear();
	}
private:
	//A mayor k es mas rigido, oscila mas rapido
	void ejemplo() {
		// Pareja unida por un muelle (p2 pesa el doble, como en el demo del profe)
		_p1 = addParticle(new ParticleWithForces(Vector3D(-10.f, 30.f, 0.f), Vector3(0.f), 1.f, 1.f, 1.f, Vector4(1.f, 0.5f, 0.f, 1.f)));
		_p2 = addParticle(new ParticleWithForces(Vector3D(10.f, 30.f, 0.f), Vector3(0.f), 2.f, 1.f, 1.5f, Vector4(1.f, 0.f, 0.5f, 1.f)));

		_f1 = addGenerator(new SpringForceGenerator(20.f, 10.f, _p2)); // actúa sobre p1, el otro extremo es p2
		_f2 = addGenerator(new SpringForceGenerator(20.f, 10.f, _p1)); // actúa sobre p2, el otro extremo es p1

		_registry.add(_f1, _p1);
		_registry.add(_f2, _p2);
	}
	void actividad1() {
		//																								  damping
		_ball = addParticle(new ParticleWithForces(Vector3D(0.f, 10.f, 0.f), Vector3D(0.f, 0.f, 0.f), 1.f, 0.99f, 1.f,
			Vector4(0.f, 1.f, 1.f, 1.f)));

		_gravity = addGenerator(new GravityGenerator());
		_spring = addGenerator(new AnchoredSpringFG(20.f, 10.f, Vector3D(0.f, 25.f, 0.f)));

		_registry.add(_gravity, _ball);      // la gravedad solo afecta a la bola
		_registry.add(_spring, _ball);       // el muelle anclado SOLO a la bola
	}
	void actividad2() {
		//sim. goma elastica
		_g1 = addParticle(new ParticleWithForces(Vector3D(-10.f, 40.f, -20.f), Vector3D(0.f, 0.f, 0.f), 1.f, 0.99f, 1.f,
			Vector4(0.f, 1.f, 0.f, 1.f)));
		_g2 = addParticle(new ParticleWithForces(Vector3D(-10.f, 40.f, 20.f), Vector3D(0.f, 0.f, 0.f), 2.f, 0.99f, 1.5f,
			Vector4(1.f, 1.f, 0.f, 1.f)));

		//empieza estirada y tira hacia dentro (en 40.f se quedarian sin estirar)
		_band1 = addGenerator(new ElasticBandFG(10.f, 30.f, _g2)); // actúa sobre g1, el otro extremo es g2
		_band2 = addGenerator(new ElasticBandFG(10.f, 30.f, _g1)); // actúa sobre g2, el otro extremo es g1
		_slowGravity = addGenerator(new GravityGenerator({ 0.f,-0.2f,0.f }));

		_registry.add(_band1, _g1);
		_registry.add(_band2, _g2);
		_registry.add(_slowGravity, _g1);
		_registry.add(_slowGravity, _g2);
	}

	void actividad3() {
		// --- Cubo ---
		const float halfHeight = 2.5f;  //El geometry es halfExtants, pasarle algo significa darle la mitad
		const float side = halfHeight * 2.f;
		const float volume = side * side * side; 
		const float objDensity = 500.f;  // mitad que el agua
		const float mP = objDensity * volume; 
		const float y = 4.f;

		_floatingP = addParticle(new ParticleWithForces(Vector3(0.f, y, 0.f), Vector3D(0.f, 0.f, 0.f), mP,
			0.99f, halfHeight, Vector4(1.f, 1.f, 0.f, 1.f), ParticleShape::Box));

		// --- Agua ---
		const float waterHalfHeight = 5.f;
		const float waterCenterY = -5.f;
		const float surfaceY = waterCenterY + waterHalfHeight; // 0
		const float waterDensity = 1000.f;

		addParticle(new ParticleWithForces(Vector3(0.f, waterCenterY, 0.f), Vector3D(0.f, 0.f, 0.f), 1e6f, 1.f,
			20.f, waterHalfHeight, 20.f, Vector4(0.1f, 0.1f, 1.f, 1.f)));

		// --- Fuerzas ---
		auto* hb = addGenerator(new HydrostaticBuoyantFG(halfHeight, surfaceY, volume, waterDensity));
		auto* g = addGenerator(new GravityGenerator());
		_registry.add(hb, _floatingP);
		_registry.add(g, _floatingP);
	}

	template <typename T>
	T* addGenerator(T* generator) {
		_forceGenerators.push_back(generator);
		return generator;
	}
	ParticleWithForces* addParticle(ParticleWithForces* p) { _particles.push_back(p); return p; }

private:

	ParticleWithForces* _ball = nullptr, * _p1 = nullptr, * _p2 = nullptr, * _g1 = nullptr, * _g2 = nullptr, * _floatingP = nullptr;
	ElasticBandFG* _band1 = nullptr, * _band2 = nullptr;
	ParticleForceRegistry _registry;
	std::vector<ForceGenerator*> _forceGenerators;
	std::vector<ParticleWithForces*> _particles;
	SpringForceGenerator* _f1 = nullptr, * _f2 = nullptr;
	GravityGenerator* _gravity = nullptr, * _slowGravity;
	AnchoredSpringFG* _spring = nullptr;
	std::vector<ExplosionGenerator*> _explosions;

	bool _useExplicitEuler = false;
	float _kStep = 50.f; // lo q cambia k por pulsacion
};
