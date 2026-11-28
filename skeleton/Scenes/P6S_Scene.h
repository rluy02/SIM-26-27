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
		ImGui::Separator();
		const float V = _buoyancy->getVolume();
		const float Fg = _cubeMass * (-simulation::worldGravityY);
		const float E = _buoyancy->getBuoyancy();
		ImGui::Text("Masa: %.1f kg   Lado: %.2f m   Volumen: %.1f m3", _cubeMass, _cubeSide, V);
		ImGui::Text("Densidad objeto: %.1f  (agua: %.0f)", _cubeMass / V, _waterDensity);
		ImGui::Text("Fg = %.1f N   E = %.1f N   Sumergido: %.0f %%", Fg, E, _buoyancy->getImmersed() * 100.f);

		const float eps = 1e-3f * _waterDensity;
		const float rho = _cubeMass / V;
		ImGui::Text("Caso: %s", fabsf(rho - _waterDensity) < eps ? "limite (Fg = E max)"
			: rho < _waterDensity ? "flotacion" : "hundimiento");
	}

	void keyPress(unsigned char key, const physx::PxTransform& camera) override {
		switch (key) {
		case 'e': case 'E': for (ExplosionGenerator* explosion : _explosions) explosion->activate(); break; // fuerza breve
		case '+': if (_spring) _spring->setK(_spring->getK() + _kStep); break;            // sube k
		case '-': if (_spring)   _spring->setK(max(0.f, _spring->getK() - _kStep)); break; // baja k
		case 'm': case 'M': _useExplicitEuler = !_useExplicitEuler; break;             // cambia integrador

		case 'u': case 'U': changeMass(1.1f); break;           // más masa
		case 'j': case 'J': changeMass(1.f / 1.1f); break;     // menos masa
		case 'i': case 'I': changeSide(1.1f); break;           // más volumen
		case 'k': case 'K': changeSide(1.f / 1.1f); break;     // menos volumen
		case 'l': case 'L':                                    // caso límite: m = rho * V
			_cubeMass = _waterDensity * _buoyancy->getVolume();
			_floatingP->setMass(_cubeMass);
			break;
		case 'r': case 'R': _floatingP->reset(Vector3D(0.f, _startY, 0.f)); break;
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
		// Cubo: arranca con densidad 500 (mitad que el agua) -> flota al 50 %
		_cubeMass = 0.5f * _waterDensity * _cubeSide * _cubeSide * _cubeSide;
		_floatingP = addParticle(new ParticleWithForces(Vector3D(0.f, _startY, 0.f), Vector3D(0.f, 0.f, 0.f),
			_cubeMass, 0.5f, _cubeSide * 0.5f, Vector4(1.f, 1.f, 0.f, 1.f), ParticleShape::Box));

		// Agua: lamina casi sin grosor, su centro es la superficie
		addParticle(new ParticleWithForces(Vector3D(0.f, _surfaceY, 0.f), Vector3D(0.f, 0.f, 0.f), 1e6f, 1.f,
			20.f, 0.05f, 20.f, Vector4(0.1f, 0.1f, 1.f, 1.f)));

		_buoyancy = addGenerator(new HydrostaticBuoyantFG(_cubeSide, _surfaceY, _waterDensity));
		auto* g = addGenerator(new GravityGenerator());
		_registry.add(_buoyancy, _floatingP);
		_registry.add(g, _floatingP);

	}

	void changeMass(float factor) {
		_cubeMass = _cubeMass * factor;
		if (_cubeMass <= 1.f) _cubeMass = 1.f;
		else if (_cubeMass >= 1e7f)_cubeMass = 1e7f;
		_floatingP->setMass(_cubeMass);
	}

	void changeSide(float factor) {
		_cubeSide = _cubeSide * factor;
		if (_cubeSide <= 1.f) _cubeSide = 1.f;
		else if (_cubeSide >= 15.f)_cubeSide = 15.f;

		_floatingP->setHalfExtent(_cubeSide * 0.5f);
		_buoyancy->setSide(_cubeSide);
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

	HydrostaticBuoyantFG* _buoyancy = nullptr;
	float _cubeSide = 5.f;
	float _cubeMass = 0.f;
	const float _surfaceY = 0.f;
	const float _startY = 4.f;
	const float _waterDensity = 1000.f;
};
