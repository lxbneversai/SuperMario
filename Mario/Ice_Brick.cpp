#include "Ice_Brick.h"

void CIceBrick::Render()
{
	CAnimations* animations = CAnimations::GetInstance();
	animations->Get(ID_ANI_ICE_BRICK)->Render(x, y);
	//RenderBoundingBox();
}

void CIceBrick::GetBoundingBox(float &l, float &t, float &r, float &b)
{
	l = x - ICE_BRICK_BBOX_WIDTH / 2;
	t = y - ICE_BRICK_BBOX_HEIGHT / 2;
	r = l + ICE_BRICK_BBOX_WIDTH;
	b = t + ICE_BRICK_BBOX_HEIGHT;
}