#pragma once

#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"

#define ID_ANI_ICE_BRICK 6900001
#define ICE_BRICK_WIDTH 16
#define ICE_BRICK_BBOX_WIDTH 16
#define ICE_BRICK_BBOX_HEIGHT 16

class CIceBrick : public CGameObject 
{
public:
	CIceBrick(float x, float y) : CGameObject(x, y) {}
	void Render();
	void Update(DWORD dt) {}
	void GetBoundingBox(float& l, float& t, float& r, float& b);
};
