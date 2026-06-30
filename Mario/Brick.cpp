#include "Brick.h"
#include "Game.h"

void CBrick::Render()
{
	if (CGame::GetInstance()->GetCurrentSceneId() == 7 || CGame::GetInstance()->GetCurrentSceneId() == 9)
		return;

	CAnimations* animations = CAnimations::GetInstance();
	animations->Get(ID_ANI_BRICK)->Render(x, y);
}

void CBrick::GetBoundingBox(float &l, float &t, float &r, float &b)
{
	l = x - BRICK_BBOX_WIDTH/2;
	t = y - BRICK_BBOX_HEIGHT/2;
	r = l + BRICK_BBOX_WIDTH;
	b = t + BRICK_BBOX_HEIGHT;
}