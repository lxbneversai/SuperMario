#pragma once

#include "GameObject.h"

#define CLOUD_BBOX_WIDTH   16
#define CLOUD_BBOX_HEIGHT  16
#define CLOUD_SPRITE_WIDTH 15
#define CLOUD_SPEED	0.02f

class CCloud : public CGameObject
{
protected:
	int length;

public:
	CCloud(float x, float y, int length) : CGameObject(x, y)
	{
		this->length = length;
		this->vx = -CLOUD_SPEED;
		this->vy = 0;
	}

	void Render();
	void Update(DWORD dt);
	void GetBoundingBox(float& l, float& t, float& r, float& b);
	int IsBlocking() { return 0; }
};