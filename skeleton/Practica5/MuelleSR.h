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
protected:
    SolidoRigido* _otherS;
    float _k; //Coef de elasticidad
    float _restingLength;
};

