#pragma once
#include "SolidoRigido.h"

// Base de los generadores de fuerza para solidos rigidos (equivalente a ForceGenerator para particulas).
class GeneradorFuerzaSR {
public:
	virtual void updateForce(SolidoRigido* solido) = 0;
	virtual ~GeneradorFuerzaSR() {}
public: //ImGui
	virtual void drawUI() {};
	virtual const char* uiName() const { return "Generador"; }
public: //visual helper
	virtual void setGizmoVisible(bool) {};
};
