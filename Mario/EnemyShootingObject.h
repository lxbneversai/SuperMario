#pragma once
#include "GameObject.h"	


class CEnemyShootingObject : public CGameObject
{
protected:
    float HuongDiX;

public:
    CEnemyShootingObject() : CGameObject() {};
    CEnemyShootingObject(float x, float y, float HuongDiX) : CGameObject(x, y), HuongDiX(HuongDiX) {}; // Constructor now matches the member variable
};
