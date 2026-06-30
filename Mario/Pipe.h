#pragma once

#include "GameObject.h"

#define PIPE_BBOX_WIDTH 16
#define PIPE_BBOX_HEIGHT 16
#define PIPE_HEIGHT 16
#define PIPE_WIDTH 16

class CPipe : public CGameObject
{
protected :
	int height;

public:
	CPipe(float x, float y, int height) : CGameObject(x, y)
	{
		this->height = height;
	}
	void Render();
	void Update(DWORD dt) {}
	void GetBoundingBox(float& l, float& t, float& r, float& b);
};