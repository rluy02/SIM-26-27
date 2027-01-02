#pragma once
#include <memory>
#include "../Scenes/Scene.h"
#include "../Practica5/SistemaSolidoRigido.h"
#include "../Practica5/MuelleSR.h"
#include "../ParticleSystemWithForces.h"
#include "../Generators/WindGenerator.h"
#include "imgui.h"

using namespace std;
// Definidos en main.cpp
extern physx::PxPhysics* gPhysics;
extern physx::PxScene* gScene;

struct TipoFlecha {
	const char* nombre;
	Vector3 mitades;   // semilados: forma y tamaño
	float masa;
	Vector4 color;
	float vida;
};

std::vector<TipoFlecha> _tiposFlecha = {
	{ "Ligera", Vector3(0.08f, 0.08f, 1.6f), 0.6f, Vector4(0.6f, 0.9f, 0.4f, 1.f), 6.f },
	{ "Normal", Vector3(0.10f, 0.10f, 2.0f), 1.0f, Vector4(0.9f, 0.8f, 0.2f, 1.f), 6.f },
	{ "Pesada", Vector3(0.14f, 0.14f, 2.4f), 1.6f, Vector4(0.8f, 0.4f, 0.2f, 1.f), 6.f },
};
size_t _tipoActual = 1; // empieza en Normal

class Prototype_Scene : public Scene {
public:
	explicit Prototype_Scene(std::string name) : Scene(std::move(name)) {}

	void init() override {
		_sistema = std::make_unique<SistemaSolidoRigido>(gPhysics, gScene);
		_sistema->activarGravedad(true);   // ANTES de agregar solidos: se registran al agregarlos

		_muelle = new MuelleSR(600.0f, 0.0f, Vector3(_ancla));

		_suelo = SistemaSolidoRigido::crearCajaEstatica(gPhysics, gScene,
			physx::PxTransform(Vector3(0.f, 0.f, 0.f)),
			Vector3(100.f, 0.5f, 100.f), Vector4(0.2f, 0.f, 1.f, 1.f));

		_diana = SistemaSolidoRigido::crearCajaDinamica(gPhysics, gScene,
			PxTransform(Vector3(3.f, 10.f, -_distanciaDiana)), //algo desplazado para que se vea como reacciona con la flecha
			Vector3(5.f, 5.f, 1.f), 0.02f, Vector4(1.f, 0.f, 0.f, 1.f));
		//La diana es afectada unicamente por el impacto de la flecha

		crearFlechaEnArco();
		_crear = false;

		//Emisor A. Colision-flecha
		EmitterConfig cfgImpacto;
		cfgImpacto.pos = Vector3D(0.f); // el burst lo posicioanra en la flecha
		cfgImpacto.posSigma = Vector3D(0.2f, 0.2f, 0.2f); //un poco dispersas
		cfgImpacto.vel = Vector3D(0.f, 1.f, 0.f);
		cfgImpacto.velSigma = Vector3D(4.f, 4.f, 4.f); //algo rapidas hacia todos lados
		cfgImpacto.mass = 0.2f;
		cfgImpacto.lifeMin = 0.2f; cfgImpacto.lifeMax = 0.6f;    // vida corta
		cfgImpacto.meanPerFrame = 3.f; cfgImpacto.varPerFrame = 1.f;
		cfgImpacto.size = 0.2f;
		cfgImpacto.color = Vector4(1.f, 0.8f, 0.2f, 1.f);

		_emisorImpacto = std::make_unique<ParticleSystemWithForces>(cfgImpacto, "Prueba");
		_emisorImpacto->toggleEmission(); //apagado inicialmente, se activa al colisionar

		// Viento real sobre las flechas
		_sistema->activarViento(true, _windVel); //antes de disparar

		// Emisor B: viento visible y continuo
		EmitterConfig cfgViento;
		cfgViento.pos = Vector3D(0.f, 12.f, -40.f);// en la trayectoria, entre arco y diana
		cfgViento.posSigma = Vector3D(8.f, 6.f, 20.f); //nube ancha que llena la zona de vuelo
		cfgViento.vel = Vector3D(0.f, 0.f, 0.f); //quietas, las mueve el viento
		cfgViento.velSigma = Vector3D(0.5f, 0.5f, 0.5f);
		cfgViento.mass = 1.0f;	// masa DISTINTA del emisorA
		cfgViento.lifeMin = 2.0f; cfgViento.lifeMax = 4.0f;
		cfgViento.meanPerFrame = 2.f; cfgViento.varPerFrame = 1.f;
		cfgViento.size = 0.25f;
		cfgViento.color = Vector4(0.6f, 0.8f, 1.f, 1.f);

		_emisorViento = std::make_unique<ParticleSystemWithForces>(cfgViento, "Viento");
		_viento = std::make_unique<WindGenerator>(Vector3D(_windVel), cfgViento.size); // radio = tamaño de partícula
		_emisorViento->addForceGenerator(_viento.get());
	}

	void update(double t) override {

		if (_camaraBloqueada) { // de momento se sobreescribe
			Camera* cam = GetCamera();
			cam->setEye(_ancla + Vector3(0.f, 0.f, 8.f));
			cam->setDir(Vector3(0.f, -0.05f, -1.f));
		}

		const float dt = static_cast<float>(t);
		_sistema->update(dt);   // fuerzas, vida y borrado de flechas

		for (const Vector3& p : _impactosPendientes)
			_emisorImpacto->burst(AMOUNT_PARTICLES_ON_TARGET, Vector3D(p));   // estallido en cada impacto
		_impactosPendientes.clear();

		_emisorImpacto->update(t);
		_emisorViento->update(t);

		if (_crear) {
			_delayParaCrear += dt;
			if (_delayParaCrear >= 2.f) {
				crearFlechaEnArco();
				_delayParaCrear = 0.f;
				_crear = false;
			}

		}
		//logica del disparo con el muelle
		if (_flechaDisparada != nullptr) {
			const Vector3 direccionDisparo(0.f, 0.f, -1.f);

			Vector3 desplazamiento =
				_flechaDisparada->getPosicion() - _ancla;
			//Para ver si cruzo la posicion de reposo
			if (desplazamiento.dot(direccionDisparo) >= 0.f) {
				//--Testeo
				//PxRigidDynamic* d = _flechaDisparada->comprobarDinamico();
				//const float vReal = d->getLinearVelocity().magnitude();
				//const float masa = d->getMass();
				//cout << "v real salida = " << vReal << " | v teorica (tensionMax) = " << velocidadLanzamiento(_tensionMax, masa) << endl;

				// El muelle deja de actuar. Se mueve por physx a partir de esto
				_flechaDisparada = nullptr;
				_crear = true;
			}
			else {
				_crear = false;
				// Aplicar fuerza a la flecha tensada
				_muelle->updateForce(_flechaDisparada);
			}
		}

		// Para tensar con el click izquierdo mantenido
		if (_flechaArco != nullptr) {
			const ImGuiIO& io = ImGui::GetIO();
			const bool pulsado = io.MouseDown[0] && !io.WantCaptureMouse;

			if (pulsado) {
				_tensando = true;
				_tension += _velocidadTension * dt;

				if (_tension > _tensionMax)
					_tension = _tensionMax;

				// Desplazar la flecha hacia (+Z).
				PxTransform pose(_ancla + Vector3(0.f, 0.f, _tension), PxQuat(PxIdentity));

				_flechaArco->comprobarDinamico()->setGlobalPose(pose);
			}
			else if (_tensando) {//en el frame q se suelta el click
				dispararFlecha();
			}
		}

		rodarFlechas(dt);
		//falta que se calcule tambien la orientacion mientras sube o va cayendo.
		//uso de sistema para el req. pero en un nivel solo se podra disparar en un momento dedicado para el tiro. En el aire no se deberia de instanciar otro

	}

	void onCollision(physx::PxActor* actor1, physx::PxActor* actor2) override {
		SolidoRigido* s1 = static_cast<SolidoRigido*>(actor1->userData); //En el constructor de los SolidosRigidos ya me aseguro que son eso tal cual
		SolidoRigido* s2 = static_cast<SolidoRigido*>(actor2->userData);

		assert(s1);
		assert(s2);

		SolidoRigido* flecha = nullptr;
		if (s1 == _diana) flecha = s2;
		else if (s2 == _diana) flecha = s1;
		else {}//choco con otra cosa

		if (flecha == _suelo) return; //significa que la diana sea cae al suelo. Evitamos ese error (luego tendre que modificar esto si la diana esta con joints)

		if (!flecha) return; // no es la diana, lo ignoramos
		if (flecha->impactado()) return;  // ya contamos este impacto (corta el PERSISTS de los filtros)

		flecha->marcarImpacto();
		_impactosPendientes.push_back(flecha->getPosicion()); //IMP. aqui solo se marcan, en update es donde se spawnea por seguridad
		_puntuacion++;

		cout << "Flecha en la diana. Puntuacion: " << _puntuacion << endl;
	}


	void drawDebugUI() override {
		if (ImGui::Checkbox("Mostrar gizmos", &_showGizmos))
			_viento->setGizmoVisible(_showGizmos);
		ImGui::Separator();

		ImGui::Text("F: lanzar una flecha");
		ImGui::Text("Mantener clic izquierdo para tensar");
		ImGui::Text("Soltar para disparar");
		ImGui::Text("Moverse por el mundo manteniendo click derecho");

		ImGui::ProgressBar(_tension / _tensionMax, ImVec2(-1.f, 0.f), "Tension");

		if (_flechaDisparada != nullptr)
			ImGui::Text("Estado: disparando");
		else if (_tensando)
			ImGui::Text("Estado: tensando");
		else
			ImGui::Text("Estado: preparado");

		ImGui::Text("Constante elastica: %.1f", _muelle->getK());

		ImGui::Text("Tipo de flecha: %s (C para cambiar)", _tiposFlecha[_tipoActual].nombre);

		ImGui::Checkbox("Camara bloqueada (vista de disparo)", &_camaraBloqueada);
		ImGui::Text("Distancia diana: %.0f m", _distanciaDiana);
		if (ImGui::Button("-5 m")) setDistanciaDiana(_distanciaDiana - 5.f);
		ImGui::SameLine();
		if (ImGui::Button("+5 m")) setDistanciaDiana(_distanciaDiana + 5.f);
	}


	void keyPress(unsigned char key, const physx::PxTransform& camera) override {
		//cambiar la flecha
		if (key == 'c' && _flechaArco != nullptr && !_tensando) {
			_tipoActual = (_tipoActual + 1) % _tiposFlecha.size();
			delete _flechaArco; _flechaArco = nullptr;
			crearFlechaEnArco();
		}
	}

	void cleanup() override {
		_sistema.reset();_emisorImpacto.reset();_emisorViento.reset();_viento.reset();
		delete _flechaArco;_flechaArco = nullptr;
		_flechaDisparada = nullptr;
		delete _suelo;_suelo = nullptr;
		delete _diana; _diana = nullptr;
		delete _muelle;_muelle = nullptr;
	}

private:

	void crearFlechaEnArco() {
		const TipoFlecha& t = _tiposFlecha[_tipoActual];
		const Vector3 inercia = SolidoRigido::calcularInerciaCaja(t.masa, t.mitades); // tensor calculado

		_flechaArco = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(
			gPhysics, gScene,
			PxTransform(_ancla, PxQuat(PxIdentity)),
			t.mitades, t.masa, inercia, t.color, t.vida);//vida

		PxRigidDynamic* actor = _flechaArco->comprobarDinamico();

		// Mientras esta en el arco, controlamos manualmente su posi.
		actor->setRigidBodyFlag(PxRigidBodyFlag::eKINEMATIC, true);
		actor->setLinearVelocity(PxVec3(0.f));
		actor->setAngularVelocity(PxVec3(0.f));

		_tension = 0.f;
		_tensando = false;
	}

	void rodarFlechas(float dt) {
		if (_sistema->getSolidos().empty()) return;

		const float theta = _omegaRoll * dt;
		const PxQuat qRoll(0.f, 0.f, PxSin(theta / 2.f), PxCos(theta / 2.f)); //Cuaternion a mano
		for (SolidoRigido* s : _sistema->getSolidos()) {
			PxRigidDynamic* d = s->comprobarDinamico();
			if (!d || d->getLinearVelocity().magnitude() < 5.f) continue;   // solo en vuelo
			PxTransform t = d->getGlobalPose();
			t.q = (t.q * qRoll).getNormalized();
			d->setGlobalPose(t);
		}
	}

	void dispararFlecha() {
		if (_flechaArco == nullptr || _tension < _tensionMinima)
			return;

		PxRigidDynamic* actor = _flechaArco->comprobarDinamico();

		// Deja de ser kinematico: physx controla su movimiento.
		actor->setRigidBodyFlag(PxRigidBodyFlag::eKINEMATIC, false);

		// A partir de ahora el sistema gestiona su vida y generadores.
		_sistema->agregar(_flechaArco);

		_flechaDisparada = _flechaArco;
		_flechaArco = nullptr;

		_tension = 0.f;
		_tensando = false;
	}

	void setDistanciaDiana(float d) {
		if (d < 10.f) d = 10.f;
		if (d > 150.f) d = 150.f;
		_distanciaDiana = d;
		PxRigidDynamic* dia = _diana->comprobarDinamico();
		dia->setGlobalPose(PxTransform(Vector3(3.f, 10.f, -_distanciaDiana)));
		dia->setLinearVelocity(PxVec3(0.f));
		dia->setAngularVelocity(PxVec3(0.f));
		// resetea la diana tambien por si recibio antes un impacto
	}

	// Helpers para testear fisicas 
	/* A tener en cuenta:
	* Cuando se tensa al maximo solo hay Energia potencial, que en muelles => 0.5*k*Elong^2
	* Cuando llega al umbral, el muelle no tira y se convierte en Energia cinetica. => 0.5*m*v^2
	* Igualando ambas formulas y despejando V tenemos la velocidadLanzamiento. Con la inversa la tensionNecesaria
	*/
	// Velocidad de salida aprox.
	float velocidadLanzamiento(float tension, float masa) const {
		return tension * std::sqrt(_muelle->getK() / masa);
	}
	// Tension necesaria (util para cuando tenga los tipos de proyectiles)
	float tensionNecesaria(float velocidadDeseada, float masa) const {
		return velocidadDeseada * std::sqrt(masa / _muelle->getK());
	}

private:

	std::unique_ptr<SistemaSolidoRigido> _sistema;
	SolidoRigido* _suelo = nullptr;
	SolidoRigido* _diana = nullptr;

	const float _omegaRoll = 180.f * (PxPi / 180.0f);; //Los grados que quiero que gire por sec -> rad/s

	bool _crear;
	float _delayParaCrear = 0.f;//asi no chocan entre ellas
	SolidoRigido* _flechaArco = nullptr;

	// Flecha acelerada
	SolidoRigido* _flechaDisparada = nullptr;

	static constexpr float _ANCHOR_Y = 20.f;
	const Vector3 _ancla = Vector3(0.f, _ANCHOR_Y, 0.f);

	MuelleSR* _muelle;

	float _tension = 0.f;
	const float _tensionMax = 3.f;
	const float _tensionMinima = 0.15f;
	const float _velocidadTension = 3.f;

	bool _tensando = false;
	int _puntuacion = 0; //En verdad depende de donde colisione, de momento solo pa depurar

	std::unique_ptr<ParticleSystemWithForces> _emisorImpacto;
	std::vector<Vector3> _impactosPendientes; //diferido para procesar mejor
	static constexpr int AMOUNT_PARTICLES_ON_TARGET = 40;

	std::unique_ptr<ParticleSystemWithForces> _emisorViento;
	std::unique_ptr<WindGenerator> _viento;
	const Vector3 _windVel = Vector3(12.f, 0.f, 0.f);

	bool  _camaraBloqueada = true;
	float _distanciaDiana = 80.f;
};

/* Requerimientos
- Dos generadores de partículas distintos usando distribuciones probabilísticas.
R=El del viento y la explosion al chocar el proyectil con la diana

- Gestión de creación y destrucción de instancias (las partículas no pueden estar
indefinidamente en escena, teniendo límites espaciotemporales de existencia).
R=Al estar cierto tiempo en escena

- Partículas con distinta masa.
R= Las del viento y las del choque del proyectil

- Un sistema de sólidos rígidos.
R= Las flechas

- Sólidos rígidos con distinto tamaño, forma, masa y tensor de inercia.
R= Tipos de flechas, Proyectiles de 3 tipos= Ligera/Normal/Pesada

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