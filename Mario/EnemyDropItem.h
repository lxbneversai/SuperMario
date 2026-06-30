#pragma once
#include "GameObject.h"

class CEnemyDropItem : public CGameObject
{
public:
	CEnemyDropItem() : CGameObject() {};
	CEnemyDropItem(float x, float y) : CGameObject(x, y) {};
};

