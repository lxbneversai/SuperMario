#include "Skull.h"
#include "Game.h"

void CSkull::Render()
{
	if (CGame::GetInstance()->GetCurrentSceneId() == 7)
		return;

	CSprites::GetInstance()->Get(920001)->Draw(x, y);
	//RenderBoundingBox();
}

void CSkull::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	l = x - BRICK_BBOX_WIDTH / 2;
	t = y - BRICK_BBOX_HEIGHT / 2;
	r = l + BRICK_BBOX_WIDTH;
	b = t + BRICK_BBOX_HEIGHT;
}