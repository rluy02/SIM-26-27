#pragma once
#include "GeneradorFuerzaSR.h"
class MuelleSR :
    public GeneradorFuerzaSR
{
public:
    MuelleSR(float k, float resting_length, SolidoRigido* other);
    void updateForce(SolidoRigido* s);

    inline void setK(float k) { _k = k; }
    inline float getK()const { return _k; }

public: //Para el muelle que dispara la flecha, no necesitamos un solido (chocaria)
    MuelleSR(float k, float resting_length, Vector3 anchor);
protected:
    SolidoRigido* _otherS;
    Vector3 _anchorPos;
    float _k; //Coef de elasticidad
    float _restingLength;
    bool _withCollision;
};

