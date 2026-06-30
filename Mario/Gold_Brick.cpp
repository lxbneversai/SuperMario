#include "Gold_Brick.h"

void CGoldBrick::Render()
{
	CAnimations* animations = CAnimations::GetInstance();
	animations->Get(ID_ANI_GOLD_BRICK)->Render(x, y);
	//RenderBoundingBox();
}

void CGoldBrick::GetBoundingBox(float &l, float &t, float &r, float &b)
{
	l = x - GOLD_BRICK_BBOX_WIDTH / 2;
	t = y - GOLD_BRICK_BBOX_HEIGHT / 2;
	r = l + GOLD_BRICK_BBOX_WIDTH;
	b = t + GOLD_BRICK_BBOX_HEIGHT;
}